#include "main/code_02064648.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"
#include "main/code_02064494.h"

#pragma thumb on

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
        if (file != NULL) {
            DestroyDataFile(file);
            ::operator delete(file);
        }
        file = next;
    }
    gDataFileCache = NULL;
}

#pragma thumb off
