#include "ov002/code_0210b130.h"

void Unk0210b130A::func_ov002_0210b130(s32 b) {
    s32 i = 0;
    s32 j;
    s32 k;
    u16 n;
    mUnk_14e0 = 0;
    mUnk_150c = 0;
    mUnk_1644 = 0;
    mUnk_1e48 = 0;
    if (mUnk_0ec4 != 0) {
        n = mUnk_0ec6;
        for (; n > i; i++) {
            if (mUnk_0ee0[i].mUnk_00 != 0) {
                if (mUnk_0ee0[i].mUnk_04.mUnk_00[1] == 1) {
                    continue;
                }
            }
            if (mUnk_0ee0[i].mUnk_3a == 0xff00) {
                continue;
            }
            if (mUnk_0ee0[i].mUnk_00 == 0) {
                continue;
            }
            j = i;
            k = n - 1;
            for (; j < k; j++) {
                mUnk_0ee0[j].mUnk_00 = mUnk_0ee0[j + 1].mUnk_00;
                mUnk_0ee0[j].mUnk_01 = mUnk_0ee0[j + 1].mUnk_01;
                mUnk_0ee0[j].mUnk_04 = mUnk_0ee0[j + 1].mUnk_04;
                mUnk_0ee0[j].mUnk_38 = mUnk_0ee0[j + 1].mUnk_38;
                mUnk_0ee0[j].mUnk_3a = mUnk_0ee0[j + 1].mUnk_3a;
                mUnk_0ee0[j].mUnk_3c = mUnk_0ee0[j + 1].mUnk_3c;
            }
            n--;
            i--;
        }
        mUnk_0ec6 = n;
    }
    mUnk_151c = 1;
    mUnk_1520 = b;
    mUnk_1524 = 0;
    mUnk_152c = 0;
    mUnk_152d = 0;
    mUnk_1528 = 0;
    mUnk_1530 = 0;
    mUnk_1534 = 0;
    mUnk_1538 = 0;
    mUnk_153c = 0;
    mUnk_1540 = 0;
    for (i = 0; i < 32; i++) {
        mUnk_1544[i] = 0;
    }
    for (j = 0; j < 32; j++) {
        mUnk_15c4[j] = 0;
    }
}
