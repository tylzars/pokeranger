#include "main/code_02063384.h"
#include "main/code_02029ee4.h"

enum Unk02063384A { Unk02063384A_0 };

void func_02063384(Unk02063384 *a) {
    Unk02063384A y6;
    Unk02063384A y5;
    Unk02063384A y4;
    Unk02063384A w4;
    Unk02063384A y3;
    Unk02063384A w3;
    Unk02063384A x2;
    s32 y2;
    Unk02063384A x5;
    s32 x = a->mUnk_11c + a->mUnk_120;
    s32 y = a->mUnk_11e + a->mUnk_124;
    u32 i;
    if (a->mUnk_058 == 0) {
        return;
    }
    func_02029f10(a->mUnk_058, x + 26, y + 19);
    y2 = y + 21;
    x2 = (Unk02063384A) x;
    x2 = (Unk02063384A) (x2 + 20);
    func_02029f10(a->mUnk_05c, x2, y2);
    func_02029f10(a->mUnk_070, x2, y2);
    if (func_0202a140(a->mUnk_060[0]) != 1) {
        i = 0;
        y3 = (Unk02063384A) y;
        y3 = (Unk02063384A) (y3 + 17);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 10 + 15), y3);
        }
    } else {
        i = 0;
        w3 = (Unk02063384A) y;
        w3 = (Unk02063384A) (w3 + 17);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 36 - 16), w3);
        }
    }
    if (func_0202a140(a->mUnk_068[0]) != 11) {
        i = 0;
        y4 = (Unk02063384A) y;
        y4 = (Unk02063384A) (y4 + 31);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 6 + 20), y4);
        }
    } else {
        i = 0;
        w4 = (Unk02063384A) y;
        w4 = (Unk02063384A) (w4 + 31);
        for (; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 40 - 16), w4);
        }
    }
    i = 0;
    y5 = (Unk02063384A) y;
    y5 = (Unk02063384A) (y5 + 10);
    for (; i < 15; i++) {
        x5 = (Unk02063384A) (x + (i * 12 + 50));
        func_02029f10(a->mUnk_074[i], x5, y5);
        func_02029f10(a->mUnk_0b0[i], x5, y5);
    }
    i = 0;
    y6 = (Unk02063384A) y;
    y6 = (Unk02063384A) (y6 + 28);
    for (; i < 5; i++) {
        if (a->mUnk_109 & (1 << i)) {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y + 28 + a->mUnk_12c);
        } else {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y6);
        }
    }
}
