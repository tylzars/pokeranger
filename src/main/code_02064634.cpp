#include "main/code_02064634.h"

void AddCachedDataFile(DataFileCache *cache, CachedDataFile *node) {
    if (node != NULL) {
        node->mNext = cache->mHead;
        if (cache->mHead != NULL) {
            cache->mHead->mPrev = node;
        }
        cache->mHead = node;
    }
}
