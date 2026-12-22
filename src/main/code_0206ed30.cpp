#include "main/code_0206ed30.h"

#pragma thumb off

void func_0206eda0(Unk0206a318C *a, Vec3 *b) {
    Unk0206a318B *p;
    int c;
    int d;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (!c) {
        p = 0;
    }
    if (p) {
        p->mUnk_34 = b->x;
        p->mUnk_36 = b->y;
        p->mUnk_38 = b->z;
    }
}

void func_0206ed30(Unk0206a318C *a, s32 b) {
    Unk0206a318B *p;
    int c;
    int d;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (!c) {
        p = 0;
    }
    if (p) {
        p->mUnk_3e_0 = (u8) b;
    }
}
