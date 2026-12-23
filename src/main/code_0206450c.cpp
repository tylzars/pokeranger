#include "main/code_0206450c.h"

#pragma thumb on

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
