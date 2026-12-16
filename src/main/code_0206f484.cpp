#include "main/code_0206f484.h"

#pragma thumb on

void func_0206f484(Unk0206f484 *p, Unk0206f484B *q) {
    if (p->mUnk_04 != 0) {
        p->mUnk_04->mUnk_08 = p->mUnk_08;
    }
    if (p->mUnk_08 != 0) {
        p->mUnk_08->mUnk_04 = p->mUnk_04;
    } else if (q->mUnk_00 == p) {
        q->mUnk_00 = p->mUnk_04;
    }
    p->mUnk_08 = 0;
    p->mUnk_04 = p->mUnk_08;
}

void func_0206f4b0(Unk0206f484 *p, Unk0206f484B *q) {
    if (q->mUnk_00 != 0) {
        q->mUnk_00->mUnk_08 = p;
        p->mUnk_04 = q->mUnk_00;
    } else {
        p->mUnk_04 = 0;
    }
    p->mUnk_08 = 0;
    q->mUnk_00 = p;
}
