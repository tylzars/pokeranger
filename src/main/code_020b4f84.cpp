#include "main/code_020b4f84.h"

#pragma thumb on

#pragma optimization_level 0
u8 *func_020b4f84(Unk020b4f84 *dataFile, u32 index) {
    if (dataFile->mUnk_20 == NULL) {
        return NULL;
    }
    if (index < dataFile->mUnk_0c) {
        return dataFile->mUnk_24 + dataFile->mUnk_34[index].mOffset;
    }
    return NULL;
}

#pragma thumb off
