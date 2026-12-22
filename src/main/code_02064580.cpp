#include "main/code_02064580.h"
#include "main/code_02064634.h"
#include "main/code_020646b4.h"
#include "main/code_020b20e8.h"
#include "main/code_020d580c.h"
#include "main/code_02096248.h"

#pragma thumb on

Unk0206450c *FindOrLoadDataFile(UnkStruct_02064648 *cache, const char *path) {
    Unk0206450c *node;
    for (node = cache->mUnk_00; node != NULL; node = node->mUnk_04) {
        if (node->mUnk_48 != NULL && func_020d580c(node->mUnk_48, path) == 0) {
            node->mUnk_50 = node->mUnk_50 + 1;
            return node;
        }
    }
    node = (Unk0206450c *) ::operator new(0x54);
    if (node != NULL) {
        node = InitLoadedDataFile(node, path);
    }
    if ((cache->mUnk_04 & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mUnk_52 = node->mUnk_52 | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

Unk0206450c *CreateEmptyDataFile(UnkStruct_02064648 *cache, u32 size, s32 flags) {
    Unk0206450c *node = (Unk0206450c *) ::operator new(0x54);
    if (node != NULL) {
        node = InitEmptyDataFile(node, size, flags);
    }
    if ((cache->mUnk_04 & DATA_FILE_DELETE_ON_RELEASE) != 0) {
        node->mUnk_52 = node->mUnk_52 | DATA_FILE_DELETE_ON_RELEASE;
    }
    AddCachedDataFile(cache, node);
    return node;
}

#pragma thumb off
