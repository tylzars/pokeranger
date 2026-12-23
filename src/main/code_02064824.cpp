#include "main/code_02064824.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d5948.h"
#include "main/code_020568dc.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_020648bc_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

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

Unk02007048B *FindOrLoadEffectFile(EffectFileCache *cache, const char *name) {
    CompressibleFile file;
    DataFile archive;
    EffectFileEntry *entry = FindEffectFile(cache, name);
    EffectFileEntry *last;
    u32 size;
    u8 *fileData;
    Unk02007048B *data;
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
        func_020d5948((u8 *) entry, (const u8 *) name, EFFECT_FILE_NAME_LENGTH);
        InitAndOpenFile(&file, name);
        size = ((GetFileDataSize(&file) >> 2) + 1) << 2;
        fileData = (u8 *) TakeEffectFileBytes(cache, size);
        if (fileData != NULL && ReadFileData(&file, fileData, 0) != 0) {
            DC_FlushRange(fileData, GetFileDataSize(&file));
            size = GetFileDataSize(&file);
            ClearDataFile(&archive);
            LoadDataFileData(&archive, fileData, size);
            entry->mData = (Unk02007048B *) GetDataFileEntry(&archive, 0);
            data = entry->mData;
            if (func_020648bc_inline(&file)) {
                FS_CloseFile(&file);
            }
            return data;
        }
        if (func_020648bc_inline(&file)) {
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

void *TakeEffectFileBytes(EffectFileCache *cache, u32 byteCount) {
    u32 used = cache->mUsedSize;
    u32 newUsed = used + byteCount;
    if (newUsed >= cache->mBufferSize) {
        return NULL;
    }
    void *bytes = (u8 *) cache->mBuffer + used;
    cache->mUsedSize = newUsed;
    return bytes;
}

EffectFileEntry *TakeEffectFileEntry(EffectFileCache *cache) {
    EffectFileEntry *entry = cache->mBuffer;
    s32 first = 0;
    if (entry->mName[first] != 0) {
        u32 used = cache->mUsedSize;
        if (used + EFFECT_FILE_ENTRY_SIZE >= cache->mBufferSize) {
            return (EffectFileEntry *) first;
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
        if (entry->mName[first] != 0 && func_020d57d8((const u8 *) entry, name, length) == 0) {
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
