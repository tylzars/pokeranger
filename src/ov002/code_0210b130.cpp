#include "ov002/code_0210b130.h"

void func_ov002_0210b130(Unk0210b130A *a, s32 b) {
    s32 i = 0;
    s32 j;
    s32 k;
    u16 n;
    a->mUnk_14e0 = 0;
    a->mUnk_150c = 0;
    a->mUnk_1644 = 0;
    a->mUnk_1e48 = 0;
    if (a->mUnk_0ec4 != 0) {
        n = a->mUnk_0ec6;
        for (; n > i; i++) {
            if (a->mUnk_0ee0[i].mUnk_00 != 0) {
                if (a->mUnk_0ee0[i].mUnk_04.mUnk_00[1] == 1) {
                    continue;
                }
            }
            if (a->mUnk_0ee0[i].mUnk_3a == 0xff00) {
                continue;
            }
            if (a->mUnk_0ee0[i].mUnk_00 == 0) {
                continue;
            }
            j = i;
            k = n - 1;
            for (; j < k; j++) {
                a->mUnk_0ee0[j].mUnk_00 = a->mUnk_0ee0[j + 1].mUnk_00;
                a->mUnk_0ee0[j].mUnk_01 = a->mUnk_0ee0[j + 1].mUnk_01;
                a->mUnk_0ee0[j].mUnk_04 = a->mUnk_0ee0[j + 1].mUnk_04;
                a->mUnk_0ee0[j].mUnk_38 = a->mUnk_0ee0[j + 1].mUnk_38;
                a->mUnk_0ee0[j].mUnk_3a = a->mUnk_0ee0[j + 1].mUnk_3a;
                a->mUnk_0ee0[j].mUnk_3c = a->mUnk_0ee0[j + 1].mUnk_3c;
            }
            n--;
            i--;
        }
        a->mUnk_0ec6 = n;
    }
    a->mUnk_151c = 1;
    a->mUnk_1520 = b;
    a->mUnk_1524 = 0;
    a->mUnk_152c = 0;
    a->mUnk_152d = 0;
    a->mUnk_1528 = 0;
    a->mUnk_1530 = 0;
    a->mUnk_1534 = 0;
    a->mUnk_1538 = 0;
    a->mUnk_153c = 0;
    a->mUnk_1540 = 0;
    for (i = 0; i < 32; i++) {
        a->mUnk_1544[i] = 0;
    }
    for (j = 0; j < 32; j++) {
        a->mUnk_15c4[j] = 0;
    }
}
