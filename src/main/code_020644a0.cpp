#include "main/code_020644a0.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"

#pragma thumb on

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
            if (node != NULL) {
                DestroyDataFile((Unk020646a0 *) node);
                ::operator delete(node);
            }
        }
    }
}

void SetDeleteOnRelease(DataFileCache *cache, s32 enable) {
    if (enable != 0) {
        cache->mFlags |= DATA_FILE_DELETE_ON_RELEASE;
    } else {
        cache->mFlags &= ~DATA_FILE_DELETE_ON_RELEASE;
    }
}

#pragma thumb off
