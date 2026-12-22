#include "main/code_02064634.h"

void AddCachedDataFile(UnkStruct_02064648 *cache, Unk0206450c *node) {
    if (node != NULL) {
        node->mUnk_04 = cache->mUnk_00;
        if (cache->mUnk_00 != NULL) {
            cache->mUnk_00->mUnk_00 = node;
        }
        cache->mUnk_00 = node;
    }
}
