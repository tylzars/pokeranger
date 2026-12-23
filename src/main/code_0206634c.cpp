#include "main/code_0206634c.h"
#include "main/code_02065b34.h"
#include "main/code_020a2fb4.h"
#include "matrix_2x2_identity.h"
#include "registers.h"
#include "main/code_02053f70.h"
#include "main/code_0206672c.h"
#include "itcm/code_01ffece4.h"

#pragma thumb off

void func_02066714(s32 a, s32 b) {
    gLineScrollLayers[a].mKind = b;
}

s32 func_020666fc(s32 a) {
    return gLineScrollLayers[a].mAffine;
}

void func_020666e4(s32 a, s32 b) {
    gLineScrollLayers[a].mAffine = b;
}

void func_020666b8(s32 a, s32 b) {
    reg_G2S_DB_BG3OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_0206668c(s32 a, s32 b) {
    reg_G2S_DB_BG2OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066660(s32 a, s32 b) {
    reg_G2S_DB_BG1OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066634(s32 a, s32 b) {
    reg_G2S_DB_BG0OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066608(s32 a, s32 b) {
    reg_G2_BG3OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020665dc(s32 a, s32 b) {
    reg_G2_BG2OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_020665b0(s32 a, s32 b) {
    reg_G2_BG1OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066584(s32 a, s32 b) {
    reg_G2_BG0OFS = (a & 0x1ff) | ((b << 16) & 0x1ff0000);
}

void func_02066540(s32 a) {
    void (*t[8])(s32, s32) = {func_02066584, func_020665b0, func_020665dc, func_02066608,
                              func_02066634, func_02066660, func_0206668c, func_020666b8};
    t[a](0, 4);
}

void func_02066480(s32 a, s32 b) {
    vu32 *r = &reg_G2_BG3X;
    Unk020c1404 v;
    s32 x;
    switch (a) {
        case 0:
        case 1:
            return;
        case 2:
            r = &reg_G2_BG2X;
            break;
        case 3:
            r = &reg_G2_BG3X;
            break;
        case 4:
        case 5:
            return;
        case 6:
            r = &reg_G2S_DB_BG2X;
            break;
        case 7:
            r = &reg_G2S_DB_BG3X;
            break;
    }
    v = ((Unk020c1404 *) data_020f44cc)[a];
    x = v.mUnk_00[0] * -128 + v.mUnk_00[1] * -96 + (((s32 *) data_020f44cc->mUnk_40.mUnk_00)[a] << 12);
    *r = (x >> 4) + (b << 7);
}

void func_0206634c(s32 a, s32 b) {
    s32 *p = &gLineScrollLayers[b].mOffset;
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
        WriteShiftedBgOffset(b, m >> 12, 0);
    } else {
        func_02066480(b, m >> 12);
    }
}
