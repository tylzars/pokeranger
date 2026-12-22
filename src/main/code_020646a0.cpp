#include "main/code_020646a0.h"
#include "main/code_020b20b0.h"

#pragma thumb on

Unk020646a0 *DestroyDataFile(Unk020646a0 *node) {
    if (node->mData != NULL) {
        func_020b20b0(node->mData);
    }
    return node;
}
