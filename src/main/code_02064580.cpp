#include "main/code_02064580.h"
#include "main/code_02064634.h"
#include "main/code_020646b4.h"
#include "main/code_020b20e8.h"
#include "main/code_020d580c.h"
#include "main/code_02096248.h"

#pragma thumb on

CachedDataFile *FindOrLoadDataFile(DataFileCache *cache, const char *path) {
    CachedDataFile *node;
    for (node = cache->mHead; node != NULL; node = node->mNext) {
        if (node->mPath != NULL && func_020d580c(node->mPath, path) == 0) {
            node->mRefCount = node->mRefCount + 1;
            return node;
        }
    }
    node = (CachedDataFile *) ::operator new(0x54);
    if (node != NULL) {
        node = InitLoadedDataFile(node, path);
    }
    if ((cache->mFlags & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mFlags = node->mFlags | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

CachedDataFile *CreateEmptyDataFile(DataFileCache *cache, u32 size, s32 flags) {
    CachedDataFile *node = (CachedDataFile *) ::operator new(0x54);
    if (node != NULL) {
        node = InitEmptyDataFile(node, size, flags);
    }
    if ((cache->mFlags & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mFlags = node->mFlags | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

#pragma thumb off
