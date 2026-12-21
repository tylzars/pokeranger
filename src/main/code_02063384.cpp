#include "main/code_02063384.h"
#include "main/code_02029ee4.h"

// non-matching: size, frame: sub sp #12 vs #36; the sums y + 17, y + 31, y + 10, y + 28 and x + 20 in registers vs str
// to sp+24, sp+20, sp+16, sp+12, sp+8, sp+4, sp+0 at +0x32; 40 bytes smaller
void func_02063384(Unk02063384 *a) {
    s32 x = a->mUnk_11c + a->mUnk_120;
    s32 y = a->mUnk_11e + a->mUnk_124;
    u32 i;
    if (a->mUnk_058 == 0) {
        return;
    }
    func_02029f10(a->mUnk_058, x + 26, y + 19);
    s32 y2 = y + 21;
    s32 x2 = x;
    x2 += 20;
    func_02029f10(a->mUnk_05c, x2, y2);
    func_02029f10(a->mUnk_070, x2, y2);
    if (func_0202a140(a->mUnk_060[0]) != 1) {
        s32 y3 = y;
        y3 += 17;
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 10 + 15), y3);
        }
    } else {
        s32 y3 = y;
        y3 += 17;
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], x + (i * 36 - 16), y3);
        }
    }
    if (func_0202a140(a->mUnk_068[0]) != 11) {
        s32 y4 = y;
        y4 += 31;
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 6 + 20), y4);
        }
    } else {
        s32 y4 = y;
        y4 += 31;
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], x + (i * 40 - 16), y4);
        }
    }
    s32 y5 = y;
    y5 += 10;
    for (i = 0; i < 15; i++) {
        s32 x5 = x + (i * 12 + 50);
        func_02029f10(a->mUnk_074[i], x5, y5);
        func_02029f10(a->mUnk_0b0[i], x5, y5);
    }
    s32 y6 = y;
    y6 += 28;
    for (i = 0; i < 5; i++) {
        if (a->mUnk_109 & (1 << i)) {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y6 + a->mUnk_12c);
        } else {
            func_02029f10(a->mUnk_0ec[i], x + (i * 36 + 57), y6);
        }
    }
}
