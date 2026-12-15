#include "main/code_0203a99c.h"

void func_0203a99c(UnkStruct_020346f0 *a, Vec3 *b) {
    if (a->vfunc_76()->y > 0) {
        b->y += a->mUnk_6c8;
        if (b->y + a->vfunc_76()->y < 0) {
            b->y = -a->vfunc_76()->y;
            a->mUnk_6c8 = 0;
        } else {
            a->mUnk_6c8 += a->mUnk_6cc;
        }
    }
}
