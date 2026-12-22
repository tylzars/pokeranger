#include "main/code_02044b28.h"
#include "main/code_02007048.h"

#pragma thumb on

Vec3 *func_02044b28(Unk02044bd4 *chain, u32 index) {
    if (chain->mUnk_00 != NULL && index <= chain->mUnk_00->mUnk_00) {
        Billboard *billboard = chain->mUnk_214[index].mUnk_00;
        if (billboard != NULL) {
            return billboard->vfunc_08();
        }
    }
    return NULL;
}
