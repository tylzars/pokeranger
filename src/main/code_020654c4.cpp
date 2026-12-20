#include "main/code_020654c4.h"
#include "main/code_0206572c.h"
#include "main/code_02064a28.h"
#include "main/code_02065328.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

Unk020519ccD::Unk020519ccD() {
    s32 i;
    Unk0206549c *p;
    mUnk_0000.mUnk_00 = 0;
    mUnk_0004.mUnk_00 = 0;
    p = &mUnk_0008[0];
    do {
        func_0206572c(p);
        p++;
    } while (p != &mUnk_0008[56]);
    data_020f4588 = 0;
    for (i = 0; i < 56; i++) {
        func_02065700(&mUnk_0008[i], &mUnk_0004);
    }
}

void func_02065538(Unk0206549c *a, Unk020519ccD *b) {
    Unk0206549c *p;
    if ((a->mUnk_45 & 0x40) == 0) {
        return;
    }
    if (a->mUnk_40 == 0) {
        return;
    }
    for (p = a->mUnk_3c; p != 0; p = p->mUnk_3c) {
        if ((p->mUnk_44 & 1) == 0) {
            continue;
        }
        if ((p->mUnk_45 & 0x40) == 0) {
            continue;
        }
        if (func_01ffea60(p, a) == 0) {
            continue;
        }
        if (p->mUnk_40 != 0) {
            p->mUnk_40(p, a);
        }
        if ((a->mUnk_44 & 1) != 0) {
            a->mUnk_40(a, p);
        }
    }
}

Unk0206549c *func_020655d8(Unk0206549c *a) {
    return a->mUnk_3c;
}
