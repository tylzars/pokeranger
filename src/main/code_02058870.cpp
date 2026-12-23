#include "main/code_02058870.h"
#include "main/code_02058918.h"
#include "main/code_020027b8.h"

Unk020519ccU *data_020f44d4;

#pragma thumb on

Unk020519ccU::~Unk020519ccU() {
    if (data_020f44d4 == this) {
        data_020f44d4 = 0;
    }
    while (mUnk_00 != 0) {
        func_02058848(this, mUnk_00);
    }
}

void func_02058888(Unk020519ccU *a, s32 b) {
    MapFgmHandle *p;
    if (a->mUnk_04 != b) {
        a->mUnk_04 = b;
        p = a->mUnk_00;
        while (p != 0) {
            func_0205893c(p);
            p = p->mUnk_18;
        }
    }
}

void func_02058870(Unk02058848A *a, MapFgmHandle *b) {
    b->mUnk_14 = 0;
    b->mUnk_18 = a->mUnk_00;
    if (b->mUnk_18 != 0) {
        b->mUnk_18->mUnk_14 = b;
    }
    b->mUnk_10 = a;
    a->mUnk_00 = b;
}
