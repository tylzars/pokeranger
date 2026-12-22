#include "main/code_020644a0.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"

#pragma thumb on

void func_020644b8(UnkStruct_02064648 *cache) {
    Unk0206450c *node;
    u32 keepMask = DATA_FILE_KEEP_BITS;
    for (node = cache->mUnk_00; node != NULL; node = node->mUnk_04) {
        if (node->mUnk_50 == 0 && (node->mUnk_52 & keepMask) == 0) {
            if (node->mUnk_00 != NULL) {
                node->mUnk_00->mUnk_04 = node->mUnk_04;
            } else {
                cache->mUnk_00 = node->mUnk_04;
            }
            if (node->mUnk_04 != NULL) {
                node->mUnk_04->mUnk_00 = node->mUnk_00;
            }
            if (node != NULL) {
                DestroyDataFile((Unk020646a0 *) node);
                ::operator delete(node);
            }
        }
    }
}

void func_020644a0(UnkStruct_02064648 *cache, s32 enable) {
    if (enable != 0) {
        cache->mUnk_04 |= DATA_FILE_DELETE_ON_RELEASE;
    } else {
        cache->mUnk_04 &= ~DATA_FILE_DELETE_ON_RELEASE;
    }
}

#pragma thumb off
