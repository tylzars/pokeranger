#include "main/code_0206450c.h"

#pragma thumb on

void ReleaseCachedDataFile(UnkStruct_02064648 *cache, Unk0206450c *node) {
    Unk0206450c *entry;
    u32 deleteBit = DATA_FILE_DELETE_ON_RELEASE;
    for (entry = cache->mUnk_00; entry != NULL; entry = entry->mUnk_04) {
        if (entry == node) {
            u16 count = entry->mUnk_50 - 1;
            entry->mUnk_50 = count;
            if (entry->mUnk_50 == 0) {
                u16 flags = entry->mUnk_52;
                if ((flags & deleteBit) != 0) {
                    if ((flags & DATA_FILE_KEEP_BITS) == 0) {
                        if (entry->mUnk_00 != NULL) {
                            entry->mUnk_00->mUnk_04 = entry->mUnk_04;
                        } else {
                            cache->mUnk_00 = entry->mUnk_04;
                        }
                        if (entry->mUnk_04 != NULL) {
                            entry->mUnk_04->mUnk_00 = entry->mUnk_00;
                        }
                        if (entry != NULL) {
                            DestroyDataFile((Unk020646a0 *) entry);
                            ::operator delete(entry);
                        }
                    }
                    break;
                }
            }
        }
    }
}
