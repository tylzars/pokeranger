#include "main/code_02043da4.h"
#include "main/code_02044934.h"
#include "main/code_020b132c.h"

#pragma thumb on

int func_02043e38(UnkStruct_020346f0 *a) {
    if (a->mUnk_5f0 != 0) {
        return 0;
    }
    if (a->mUnk_632 == 0) {
        return 1;
    }
    return 0;
}

void func_02043da4(UnkStruct_020346f0 *a, Vec3 *b, s32 *c) {
    Vec3 d;
    s32 e;
    s32 f;
    if (a->mUnk_6a0 != 0) {
        b->x = a->mUnk_6a4.x;
        b->y = a->mUnk_6a4.y;
        b->z = a->mUnk_6a4.z;
        *c = a->mUnk_6a0;
    } else {
        e = a->vfunc_76()->x - func_02044934()->x;
        f = a->vfunc_76()->z - func_02044934()->z;
        func_020b1468(&d, -e, 0, -f);
        func_020b132c(&d);
        b->x = d.x;
        b->y = d.y;
        b->z = d.z;
        *c = 0x1000;
    }
}
