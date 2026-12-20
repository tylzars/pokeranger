#include "main/code_0206634c.h"
#include "main/code_02065b34.h"
#include "main/code_020a2fb4.h"
#include "matrix_2x2_identity.h"
#include "registers.h"
#include "main/code_02053f70.h"
#include "main/code_0206672c.h"
#include "itcm/code_01ffece4.h"

#pragma thumb off

void func_0206634c(s32 a, s32 b) {
    s32 *p = &data_020f4590[b].mUnk_0c;
    if (p[1] <= 0) {
        return;
    }
    if (a == 0) {
        p[0] = p[0] + p[2];
    }
    s32 t = (a + p[0]) << p[3];
    while (t > 192) {
        t -= 192;
    }
    s32 r = (t * 0x3244) / 192;
    s32 v = p[1] << 12;
    s32 s;
    if (r >= 0) {
        s = data_020df688[(((r << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        s = -data_020df688[(((-r << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    s32 m = MUL_FIXED12_ROUNDED(v, s);
    if (func_020666fc(b) == 0) {
        func_01ffece4(b, m >> 12, 0);
    } else {
        func_02066480(b, m >> 12);
    }
}

// non-matching: regs, order: the table entry for case 3 jumps to the branch at +0x48, not +0x5c; the negate at +0x84
// writes r2 and the mla at +0x8c uses r2, where r0 is used; the add of the +0x40 member address at +0x88 comes after
// the negate, not after the mla
void func_02066480(s32 a, s32 b) {
    vu32 *r = (vu32 *) 0x04000038;
    Unk020c1404 v;
    s32 x;
    switch (a) {
        case 0:
        case 1:
            return;
        case 2:
            r = (vu32 *) 0x04000028;
            break;
        case 3:
            break;
        case 4:
        case 5:
            return;
        case 6:
            r = (vu32 *) 0x04001028;
            break;
        case 7:
            r = (vu32 *) 0x04001038;
            break;
    }
    v = ((Unk020c1404 *) data_020f44cc)[a];
    x = -(v.mUnk_00[0] << 7);
    x = x + v.mUnk_00[1] * -96;
    x = x + (((s32 *) data_020f44cc->mUnk_40.mUnk_00)[a] << 12);
    *r = (x >> 4) + (b << 7);
}

void func_02066540(s32 a) {
    void (*t[8])(s32, s32) = {func_02066584, func_020665b0, func_020665dc, func_02066608,
                              func_02066634, func_02066660, func_0206668c, func_020666b8};
    t[a](0, 4);
}

void func_02066584(s32 a, s32 b) {
    reg_G2_BG0OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020665b0(s32 a, s32 b) {
    reg_G2_BG1OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020665dc(s32 a, s32 b) {
    reg_G2_BG2OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066608(s32 a, s32 b) {
    reg_G2_BG3OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066634(s32 a, s32 b) {
    reg_G2S_DB_BG0OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066660(s32 a, s32 b) {
    reg_G2S_DB_BG1OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_0206668c(s32 a, s32 b) {
    reg_G2S_DB_BG2OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020666b8(s32 a, s32 b) {
    reg_G2S_DB_BG3OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020666e4(s32 a, s32 b) {
    data_020f4590[a].mUnk_08 = b;
}

s32 func_020666fc(s32 a) {
    return data_020f4590[a].mUnk_08;
}

void func_02066714(s32 a, s32 b) {
    data_020f4590[a].mUnk_00 = b;
}
