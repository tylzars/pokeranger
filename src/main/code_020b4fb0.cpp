#include "main/code_020b4fb0.h"
#include "main/code_020d580c.h"

#pragma thumb on
#pragma optimization_level 0

u8 *func_020b4fb0(Unk020b4f84 *dataFile, const char *name, ...) {
    u32 index;
    if (dataFile->mUnk_20 == NULL) {
        return NULL;
    }
    for (index = 0; index < dataFile->mUnk_0c; index++) {
        if (func_020d580c((const char *) dataFile->mUnk_28 + dataFile->mUnk_34[index].mNameOffset, name) == 0) {
            return dataFile->mUnk_24 + dataFile->mUnk_34[index].mOffset;
        }
    }
    return NULL;
}
