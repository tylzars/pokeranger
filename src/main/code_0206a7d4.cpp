#include "main/code_0206a7d4.h"
#include "main/code_02007818.h"

#pragma thumb off

void func_0206a7d4(s32 a, u16 b, Unk02003260A *c, u16 d, u16 e, Unk0206a7d4 *f, Unk0206a7d4B *g) {
    f->mUnk_00 = b;
    func_02007830(&f->mUnk_50, c);
    f->mUnk_2e = d;
    f->mUnk_58 = a;
    f->mUnk_02 = 0;
    f->mUnk_3e_5 = 0;
    f->mUnk_3e_6 = 0;
    f->mUnk_3d_7 = 0;
    f->mUnk_34 = 0x1000;
    f->mUnk_36 = 0x1000;
    f->mUnk_38 = 0x1000;
    f->mUnk_3e_7 = 0;
    f->mUnk_3e_0 = 30;
    f->mUnk_42 = 0x1000;
    f->mUnk_5c = 0;
    if (g != 0) {
        if (e == 0) {
            f->mUnk_3a = g->mUnk_2c;
        } else {
            f->mUnk_3a = e;
        }
        f->mUnk_3d_0 = g->mUnk_2f;
        f->mUnk_44 = g->mUnk_3e;
        f->mUnk_41_0 = g->mUnk_38_22;
        f->mUnk_41_7 = g->mUnk_38_29;
        f->mUnk_40 = g->mUnk_00_19;
    } else {
        f->mUnk_3a = e;
        f->mUnk_3d_0 = 0;
        f->mUnk_44 = 0xffff;
        f->mUnk_41_0 = 0;
        f->mUnk_41_7 = 0;
        f->mUnk_40 = 0;
    }
}
