#include "main/code_020646a0.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"

#pragma thumb on

CachedDataFile *DestroyDataFile(CachedDataFile *node) {
    if (node->mData != NULL) {
        FreeBlock(node->mData);
    }
    return node;
}
