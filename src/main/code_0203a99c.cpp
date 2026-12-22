#include "main/code_0203a99c.h"

void UnkStruct_020346f0::func_0203a99c(Vec3 *b) {
    if (vfunc_76()->y > 0) {
        b->y += mUnk_6c8;
        if (b->y + vfunc_76()->y < 0) {
            b->y = -vfunc_76()->y;
            mUnk_6c8 = 0;
        } else {
            mUnk_6c8 += mUnk_6cc;
        }
    }
}
