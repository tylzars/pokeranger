#include "main/code_020b46fc.h"
#include "overlay_rom_loader.h"
#include "code_020cbea0.h"
#include "code_020cdee0.h"
#include "code_020c7d94.h"
#include "code_020ce480.h"
#include "main/code_02000f90.h"
#include "main/code_02000b88.h"
#include "main/code_020b0be8.h"
#include "code_020cbe54.h"
#include "code_020cddc0.h"
#include "code_020ce440.h"

#pragma thumb on
#pragma optimization_level 0

void func_020b48f4(s32 a, s8 *b, ...) {
    s8 *c;
    s32 d;
    s32 e;
    data_020f4ff4 += 1;
    c = b;
    d = 0;
    DC_FlushRange(b, 0x100);
    for (e = 0; e < 0x100; e++) {
        if ((c[e] < 0 ? -c[e] : c[e]) > 3) {
            d += c[e];
        }
    }
}

Unk020b4780 *func_020b4878(Unk020b4780 *a) {
    u32 b;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    data_020f4ff0 = a;
    a->mUnk_28 = (u32) func_020b0e98(data_020f1870, 0, 0x102);
    b = 0x40 - (a->mUnk_28 & 0x3f);
    a->mUnk_2c = a->mUnk_28 + b;
    a->mUnk_00 = 2;
    a->mUnk_04 = a->mUnk_2c;
    a->mUnk_08 = 0x100;
    a->mUnk_0c = 0x105d;
    a->mUnk_10 = 1;
    a->mUnk_14 = func_020b48f4;
    a->mUnk_18 = a->mUnk_2c;
    MIC_Init();
    func_020b4828(a, 0);
    return a;
}

void func_020b4828(Unk020b4780 *a, u8 b, ...) {
    u32 c;
    u32 d;
    d = func_020ce440(&c);
    if (b != 0) {
        if (c == 0) {
            d = PM_SetAmp(1);
            a->mUnk_30 = OS_GetTick();
            a->mUnk_20 = 1;
        }
    } else if (c == 1) {
        d = PM_SetAmp(0);
        a->mUnk_20 = 0;
    }
}

u32 func_020b47e0(Unk020b4780 *a) {
    u32 b;
    s32 c;
    if (func_020b4780(a) == 0) {
        return 0;
    }
    if (a->mUnk_1c == 0) {
        b = func_020cddc0(a->mUnk_00, &c);
        if (a->mUnk_24 != 0) {
            a->mUnk_24 -= 1;
            return 0;
        }
    } else {
        return 0;
    }
    if (b != 0) {
        return 0;
    }
    return c;
}

s32 func_020b4780(Unk020b4780 *a) {
    u32 b;
    switch (a->mUnk_20) {
        case 0:
            return 0;
        case 1:
            b = _ll_udiv(func_020d8bb4(OS_GetTick() - a->mUnk_30, 64), 0x82ea);
            if (b > 0x12c) {
                a->mUnk_20 = 2;
                a->mUnk_24 = 2;
                return 1;
            }
            return 0;
        case 2:
            return 1;
        default:
            return 0;
    }
}

u32 func_020b4760(u32 a, u32 b) {
    return (u32) func_020b0e98(data_020f1870, b, a);
}

Unk020b4734 *func_020b4734(Unk020b4734 *a, u32 b, ...) {
    a->mUnk_00 = 0;
    data_020f4fe8 = a;
    if (func_020cbe54() == 0) {
        FS_Init(b);
    }
    return a;
}

u32 func_020b46fc(Unk020b46fc *a) {
    u32 b;
    b = FS_TryLoadTable(0, 0);
    a->mUnk_00 = func_020b4760(_u32_div_f(b, 4) << 2, 0);
    if (FS_TryLoadTable(a->mUnk_00, b) <= b) {
        return 1;
    }
    return 0;
}
