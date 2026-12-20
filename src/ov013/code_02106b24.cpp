#include "ov013/code_02106b24.h"
#include "main/code_02007048.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"

void func_ov013_02106b24(UnkStruct_02106cf0 *a, s32 b, s32 c, s32 d) {
    Vec3 v = *(Vec3 *) a->vfunc_08();
    if (v.x >= b) {
        a->func_ov013_02106b00(0);
    } else {
        a->func_ov013_02106b00(1);
    }
    s32 e = v.x - b;
    if (e < 0) {
        e = -e;
    }
    v.x = e;
    e = v.y - c;
    if (e < 0) {
        e = -e;
    }
    v.y = e;
    a->mUnk_2e9 = 1;
    a->mUnk_2d8 = b;
    a->mUnk_2dc = c;
    a->mUnk_2e0 = d * v.x / (v.x + v.y) + 1;
    a->mUnk_2e4 = d * v.y / (v.x + v.y) + 1;
}
