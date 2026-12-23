#include "main/code_02064648.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"
#include "main/code_02064494.h"

#pragma thumb on

DataFileCache *gDataFileCache;

u8 *GetDataEntryByIndex(Unk02064694 *file, u32 index) {
    return GetDataFileEntry(&file->mFile, index);
}

DataFileCache::DataFileCache() {
    mHead = NULL;
    mFlags = 0;
    gDataFileCache = this;
}

DataFileCache::~DataFileCache() {
    CachedDataFile *p = mHead;
    while (p != NULL) {
        CachedDataFile *q = p->mNext;
        if (p != NULL) {
            DestroyDataFile((Unk020646a0 *) p);
            ::operator delete(p);
        }
        p = q;
    }
    gDataFileCache = NULL;
}

#pragma thumb off
