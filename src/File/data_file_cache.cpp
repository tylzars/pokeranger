#include "File/data_file_cache.h"
#include "File/data_file_entries.h"
#include "Save/save_file_mgr.h"
#include "Menu/menu_screens.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "file_open_read_and_seek.h"
#include "Runtime/string_functions.h"
#include "Message/text_printer.h"
#include "Sprite/telop.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard.h"
#include "Memory/heap_setting_exchange.h"
#include "Menu/hp_gauge.h"
#include "Math/vector_math.h"
#include "types.h"
#include "Graphics/texture_vram.h"
#include "Graphics/palette_blend.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/billboard_draw.h"
#include "registers.h"
#include "Camera/camera.h"
#include "Sound/sound_mgr.h"

// Loads the file into a new block with one reference; mData stays NULL when it fails to open.
CachedDataFile::CachedDataFile(const char *path) {
    CompressibleFile file;
    mPrev = NULL;
    mNext = NULL;
    ClearDataFile(&mFile);
    mData = NULL;
    mPath = path;
    mSize = 0;
    mRefCount = 1;
    mFlags = 0;
    InitFile(&file);
    if (OpenCompressibleFile(&file, path) != FALSE) {
        mData = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
        mSize = ((GetFileDataSize(&file) >> 2) + 1) << 2;
        ReadFileData(&file, mData, 0);
        DC_FlushRange(mData, GetFileDataSize(&file));
        LoadDataFileData(&mFile, mData, GetFileDataSize(&file));
    }
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

CachedDataFile::CachedDataFile(u32 size, s32 flags) {
    u32 words;
    mPrev = NULL;
    mNext = NULL;
    ClearDataFile(&mFile);
    mData = NULL;
    mPath = NULL;
    mSize = 0;
    mRefCount = 1;
    mFlags = flags;
    words = (size >> 2) + 1;
    mData = AllocBlock(words * 4);
    mSize = words << 2;
}

void ReloadDataFile(CachedDataFile *node, const char *path) {
    CompressibleFile file;
    if (node->mData != NULL) {
        InitFile(&file);
        if (OpenCompressibleFile(&file, path) != FALSE) {
            ReadFileData(&file, node->mData, 0);
            DC_FlushRange(node->mData, GetFileDataSize(&file));
            LoadDataFileData(&node->mFile, node->mData, GetFileDataSize(&file));
            node->mPath = path;
            if (IsFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        } else if (IsFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

CachedDataFile::~CachedDataFile() {
    if (mData != NULL) {
        FreeBlock(mData);
    }
}

u8 *FindDataEntryByName(CachedDataFile *file, const char *name) {
    return FindDataFileEntry(&file->mFile, name);
}

DataFileCache *gDataFileCache;

u8 *GetDataEntryByIndex(CachedDataFile *file, u32 index) {
    return GetDataFileEntry(&file->mFile, index);
}

DataFileCache::DataFileCache() {
    mHead = NULL;
    mFlags = 0;
    gDataFileCache = this;
}

DataFileCache::~DataFileCache() {
    CachedDataFile *file = mHead;
    while (file != NULL) {
        CachedDataFile *next = file->mNext;
        delete file;
        file = next;
    }
    gDataFileCache = NULL;
}

void AddCachedDataFile(DataFileCache *cache, CachedDataFile *node) {
    if (node != NULL) {
        node->mNext = cache->mHead;
        if (cache->mHead != NULL) {
            cache->mHead->mPrev = node;
        }
        cache->mHead = node;
    }
}

CachedDataFile *FindOrLoadDataFile(DataFileCache *cache, const char *path) {
    CachedDataFile *node;
    for (node = cache->mHead; node != NULL; node = node->mNext) {
        if (node->mPath != NULL && strcmp(node->mPath, path) == 0) {
            node->mRefCount = node->mRefCount + 1;
            return node;
        }
    }
    node = new CachedDataFile(path);
    if ((cache->mFlags & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mFlags = node->mFlags | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

CachedDataFile *CreateEmptyDataFile(DataFileCache *cache, u32 size, s32 flags) {
    CachedDataFile *node = new CachedDataFile(size, flags);
    if ((cache->mFlags & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mFlags = node->mFlags | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

// Drops a reference; frees the file at zero only if set to delete on release and not to keep.
void ReleaseCachedDataFile(DataFileCache *cache, CachedDataFile *node) {
    CachedDataFile *entry;
    u32 deleteBit = DATA_FILE_DELETE_ON_RELEASE;
    for (entry = cache->mHead; entry != NULL; entry = entry->mNext) {
        if (entry == node) {
            u16 count = entry->mRefCount - 1;
            entry->mRefCount = count;
            if (entry->mRefCount == 0) {
                u16 flags = entry->mFlags;
                if ((flags & deleteBit) != 0) {
                    if ((flags & DATA_FILE_KEEP_BITS) == 0) {
                        if (entry->mPrev != NULL) {
                            entry->mPrev->mNext = entry->mNext;
                        } else {
                            cache->mHead = entry->mNext;
                        }
                        if (entry->mNext != NULL) {
                            entry->mNext->mPrev = entry->mPrev;
                        }
                        delete entry;
                    }
                    break;
                }
            }
        }
    }
}

void RemoveUnusedDataFiles(DataFileCache *cache) {
    CachedDataFile *node;
    u32 keepMask = DATA_FILE_KEEP_BITS;
    for (node = cache->mHead; node != NULL; node = node->mNext) {
        if (node->mRefCount == 0 && (node->mFlags & keepMask) == 0) {
            if (node->mPrev != NULL) {
                node->mPrev->mNext = node->mNext;
            } else {
                cache->mHead = node->mNext;
            }
            if (node->mNext != NULL) {
                node->mNext->mPrev = node->mPrev;
            }
            delete node;
        }
    }
}

void SetDeleteOnRelease(DataFileCache *cache, BOOL enable) {
    if (enable != 0) {
        cache->mFlags |= DATA_FILE_DELETE_ON_RELEASE;
    } else {
        cache->mFlags &= ~DATA_FILE_DELETE_ON_RELEASE;
    }
}

DataFileCache *GetDataFileCache() {
    return gDataFileCache;
}

CachedDataFileRef::CachedDataFileRef(const char *path) {
    mFile = FindOrLoadDataFile(GetDataFileCache(), path);
}

CachedDataFileRef::CachedDataFileRef(u32 size, s32 flags) {
    mFile = CreateEmptyDataFile(GetDataFileCache(), size, flags);
}

CachedDataFileRef *ReleaseDataFileRef(CachedDataFileRef *ref) {
    CachedDataFile *node = ref->mFile;
    if (node != NULL) {
        ReleaseCachedDataFile(GetDataFileCache(), node);
    }
    return ref;
}

u8 *FindDataFileRefEntry(CachedDataFileRef *ref, const char *name) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return FindDataEntryByName(file, name);
    }
    return NULL;
}

u8 *GetDataFileRefEntryByIndex(CachedDataFileRef *ref, u32 index) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return GetDataEntryByIndex(file, index);
    }
    return NULL;
}
