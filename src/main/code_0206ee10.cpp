#include "main/code_0206a318.h"

#pragma thumb off

void func_0206ee10(Unk0206a318C *p, s32 q) {
    s32 c;
    Unk0206a318B *e;
    s32 b = 0;
    s32 a = 0;
    e = p->mUnk_00;
    if (e != 0 && e->mUnk_00 != 0) {
        a = 1;
    }
    if (a) {
        c = p->mUnk_04;
        if (e->mUnk_4c == c) {
            b = 1;
        }
    }
    if (!b) {
        e = 0;
    }
    if (e != 0) {
        e->mUnk_34 = q;
        e->mUnk_36 = q;
        e->mUnk_38 = q;
    }
}
