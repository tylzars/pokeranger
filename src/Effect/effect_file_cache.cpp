#include "Effect/effect_file_cache.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Menu/menu_screens.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Runtime/string_copy_limited.h"
#include "Map/map_bmp_data.h"
#include "file_open_read_and_seek.h"
#include "File/compressible_file.h"

#pragma thumb on

EffectFileCache *InitEffectFileCache(EffectFileCache *cache, EffectFileEntry *buffer, u32 size) {
    cache->mBuffer = buffer;
    cache->mBufferSize = size;
    ResetEffectFileCache(cache);
    return cache;
}

void ResetEffectFileCache(EffectFileCache *cache) {
    cache->mUsedSize = EFFECT_FILE_ENTRY_SIZE;
    ClearEffectFileEntry(cache, cache->mBuffer);
}

ObjDescEntry *FindOrLoadEffectFile(EffectFileCache *cache, const char *name) {
    CompressibleFile file;
    DataFile archive;
    EffectFileEntry *entry = FindEffectFile(cache, name);
    EffectFileEntry *last;
    u32 size;
    u8 *fileData;
    ObjDescEntry *data;
    if (entry != NULL) {
        return entry->mData;
    }
    entry = TakeEffectFileEntry(cache);
    if (entry != NULL) {
        ClearEffectFileEntry(cache, entry);
        last = GetLastEffectFile(cache);
        if (last != entry) {
            last->mNext = entry;
        }
        strncpy((u8 *) entry, (const u8 *) name, EFFECT_FILE_NAME_LENGTH);
        InitAndOpenFile(&file, name);
        size = ((GetFileDataSize(&file) >> 2) + 1) << 2;
        fileData = TakeEffectFileBytes(cache, size);
        if (fileData != NULL && ReadFileData(&file, fileData, 0) != FALSE) {
            DC_FlushRange(fileData, GetFileDataSize(&file));
            size = GetFileDataSize(&file);
            ClearDataFile(&archive);
            LoadDataFileData(&archive, fileData, size);
            entry->mData = (ObjDescEntry *) GetDataFileEntry(&archive, 0);
            data = entry->mData;
            if (IsFileOpen(&file)) {
                FS_CloseFile(&file);
            }
            return data;
        }
        if (IsFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
    return NULL;
}

void ClearEffectFileEntry(EffectFileCache *cache, EffectFileEntry *entry) {
    entry->mName[0] = 0;
    entry->mData = NULL;
    entry->mNext = NULL;
}

u8 *TakeEffectFileBytes(EffectFileCache *cache, u32 byteCount) {
    u32 used = cache->mUsedSize;
    u32 newUsed = used + byteCount;
    if (newUsed >= cache->mBufferSize) {
        return NULL;
    }
    u8 *bytes = (u8 *) cache->mBuffer + used;
    cache->mUsedSize = newUsed;
    return bytes;
}

EffectFileEntry *TakeEffectFileEntry(EffectFileCache *cache) {
    EffectFileEntry *entry = cache->mBuffer;
    s32 first = 0;
    if (entry->mName[first] != 0) {
        u32 used = cache->mUsedSize;
        if (used + EFFECT_FILE_ENTRY_SIZE >= cache->mBufferSize) {
            return NULL;
        }
        entry = (EffectFileEntry *) ((u8 *) entry + used);
        cache->mUsedSize = cache->mUsedSize + EFFECT_FILE_ENTRY_SIZE;
    }
    return entry;
}

EffectFileEntry *FindEffectFile(EffectFileCache *cache, const char *name) {
    EffectFileEntry *entry = cache->mBuffer;
    u32 length = EFFECT_FILE_NAME_LENGTH;
    s32 first = 0;
    while (entry != NULL) {
        if (entry->mName[first] != 0 && strncmp(entry, name, length) == 0) {
            return entry;
        }
        entry = entry->mNext;
    }
    return NULL;
}

EffectFileEntry *GetLastEffectFile(EffectFileCache *cache) {
    EffectFileEntry *entry = cache->mBuffer;
    while (entry != NULL) {
        EffectFileEntry *next = entry->mNext;
        if (next == NULL) {
            return entry;
        }
        entry = next;
    }
    return NULL;
}

#pragma thumb off
