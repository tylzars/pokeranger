#include "main/code_02044b28.h"
#include "main/code_02007048.h"

#pragma thumb on

Vec3 *func_02044b28(Unk02044bd4 *a, u32 b) {
    if (a->mUnk_00 != 0 && b <= a->mUnk_00->mUnk_00) {
        Unk02007048 *p = a->mUnk_214[b].mUnk_00;
        if (p != 0) {
            return (Vec3 *) p->vfunc_08();
        }
    }
    return 0;
}
