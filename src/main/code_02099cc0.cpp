#include "main/code_02099cc0.h"
#include "main/code_020982c0.h"
#include "main/code_02098ad4.h"
#include "main/code_02097e5c.h"
#include "main/code_02099e88.h"
#include "main/code_02097000.h"
#include "main/code_020295fc.h"
#include "main/code_02096248.h"
#include "main/code_02097f4c.h"
#include "main/code_02099bd8.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02097c4c.h"

#pragma thumb on

void func_02099e68(UnkStruct_0209a610 *a, u16 *b) {
    func_02097e5c(a, a->mUnk_94);
    a->mUnk_88 = b;
    a->mUnk_8c = 0;
}

void func_02099e3c(UnkStruct_0209a610 *a, s32 b) {
    if (a->mUnk_dd == 1) {
        func_02099388(a);
    }
    a->mUnk_4d = 0;
    func_02099e68(a, (u16 *) b);
}

void func_02099e20(UnkStruct_0209a610 *a, s32 b) {
    if (b != 0) {
        func_020982c0(&a->mUnk_1c, b, a->mUnk_48);
        func_02099e68(a, a->mUnk_48);
    }
}

void func_02099df4(UnkStruct_0209a610 *a, s32 b) {
    if (a->mUnk_dd == 1) {
        func_02099388(a);
    }
    a->mUnk_4d = 0;
    func_02099e20(a, b);
}

static inline s32 func_02099d5c_inline(UnkStruct_0209a610 *a, s32 g) {
    s32 h;
    if ((a->mUnk_04 & 2) != 0) {
        Unk02096248B *p = a->mUnk_18;
        if (g < 32) {
            h = 0;
        } else {
            h = *(p->mUnk_04 + g - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        h = a->mUnk_18->mUnk_08;
    }
    return h;
}

void func_02099d5c(UnkStruct_0209a610 *a, s32 b, s32 c) {
    s32 d = a->mUnk_13;
    s32 e = a->mUnk_14;
    s32 f = a->mUnk_08 << 3;
    s32 g = a->mUnk_09 << 3;
    s32 h;
    Unk02096248B *p;
    if ((a->mUnk_04 & 2) != 0) {
        p = a->mUnk_18;
        if (b < 32) {
            h = 0;
        } else {
            h = *(p->mUnk_04 + b - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        p = a->mUnk_18;
        h = p->mUnk_08;
    }
    if (d + h <= f && e + p->mUnk_09 <= g) {
        func_02097d10(a, b);
        if (c == 0) {
            s32 i = func_02099d5c_inline(a, b);
            a->mUnk_13 = a->mUnk_13 + (s8) (a->mUnk_57 + i);
        }
    }
}

void func_02099d14(UnkStruct_0209a610 *a) {
    func_02097e7c(a);
    u8 b = a->mUnk_50;
    a->mUnk_13 = a->mUnk_4f;
    a->mUnk_14 = b;
    func_02099e88(a, (UnkStruct_02099e88 *) a->mUnk_e8);
    a->mUnk_e8 = 0;
    a->mUnk_ec = 0;
    func_02099388(a);
    a->mUnk_4d |= 1;
}

void func_02099cc0(UnkStruct_0209a610 *a) {
    u8 b = a->mUnk_14;
    s32 c = a->mUnk_09 << 3;
    s32 d = a->mUnk_18->mUnk_09;
    s32 e = b + d;
    s32 f = c - e;
    if (f < d) {
        s32 g = a->mUnk_50;
        s32 h = a->mUnk_58 + (g + d);
        s32 i = c - h;
        func_02097c4c(a, g, h, i, c - i);
        a->mUnk_13 = a->mUnk_4f;
        a->mUnk_14 = b;
    } else {
        s32 g = a->mUnk_58 + e;
        a->mUnk_13 = a->mUnk_4f;
        a->mUnk_14 = g;
    }
}

#pragma thumb off
