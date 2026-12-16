#include "main/code_0209b1a4.h"

#pragma thumb on

u32 *func_0209b1c8(Unk0209b1a4 *a, s32 b) {
    u32 *r = 0;
    if (a->mUnk_1c != 0) {
        r = &a->mUnk_1c[b + 1]->mUnk_04;
    }
    return r;
}

u32 func_0209b1b4(Unk0209b1a4 *a, s32 b) {
    u32 r = 0;
    if (a->mUnk_1c != 0) {
        r = a->mUnk_1c[b + 1]->mUnk_00;
    }
    return r;
}

void func_0209b1a4(void *a, Unk0209b118 *b, Unk0209b118 *c) {
    c->mUnk_00 = b;
    c->mUnk_04 = b->mUnk_04;
    b->mUnk_04->mUnk_00 = c;
    b->mUnk_04 = c;
}

#pragma thumb off
