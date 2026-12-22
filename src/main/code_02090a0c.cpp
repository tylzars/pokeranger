#include "main/code_02090a0c.h"
#include "main/code_020b62ac.h"
#include "main/code_020f4730.h"
#include "code_020c1734.h"

#pragma thumb off

static const s32 data_020de4a0[4] = {
    0x1800,
    0x2000,
    0x3000,
    0x8000,
};

Unk02090a0c *func_02090c04(Unk02090a0c *a, s32 b) {
    a->mUnk_31 = 16;
    a->mUnk_33 = 0;
    func_02090a4c(a, b);
    return a;
}
#pragma thumb on

#pragma thumb off

s32 func_02090bfc(void *a) {
    return 16;
}
#pragma thumb on

#pragma thumb off

void func_02090bd4(Unk02090bd4 *a, s32 b) {
    u32 c;
    c = func_02090bfc(a);
    a->mUnk_31 = (u32) (c * b) >> 5;
}
#pragma thumb on

#pragma thumb off

enum Unk02090a4cA { Unk02090a4cA_0 };

void func_02090a4c(Unk02090a0c *a, s32 b) {
    u32 c;
    b = b << 1;
    c = b >> 9;
    if (c < 14) {
        a->mUnk_32 = 0;
    } else if (c < 20) {
        a->mUnk_32 = 1;
    } else if (c < 32) {
        a->mUnk_32 = 2;
    } else {
        a->mUnk_32 = 3;
    }
    func_02090a0c(a, b);
    Unk02090a4cA g = (Unk02090a4cA) a->mUnk_32;
    a->mUnk_20 = func_020b63b8(&data_020f4730->mUnk_04[g]);
    g = (Unk02090a4cA) a->mUnk_32;
    a->mUnk_22 = func_020b63a0(&data_020f4730->mUnk_04[g]);
    g = (Unk02090a4cA) a->mUnk_32;
    s32 x = data_020f4730->mUnk_34[g].mUnk_00 << 5;
    a->mUnk_24 = ((s64) x * a->mUnk_10 + 0x800) >> 12;
    g = (Unk02090a4cA) a->mUnk_32;
    s32 y = data_020f4730->mUnk_34[g].mUnk_01 << 5;
    a->mUnk_28 = ((s64) y * a->mUnk_14 + 0x800) >> 12;
    g = (Unk02090a4cA) a->mUnk_32;
    a->mUnk_30_0 = data_020f4730->mUnk_34[g].mUnk_02;
    g = (Unk02090a4cA) a->mUnk_32;
    a->mUnk_30_4 = data_020f4730->mUnk_34[g].mUnk_03;
    a->mUnk_2c = (0x1000 << a->mUnk_30_0) >> 4;
    a->mUnk_2e = -(0x1000 << a->mUnk_30_4) >> 4;
}
#pragma thumb on

#pragma thumb off

void func_02090a0c(Unk02090a0c *a, s32 b) {
    a->mUnk_00 = b;
    a->mUnk_18 = func_020c1734(a->mUnk_00, data_020de4a0[a->mUnk_32]) << 4;
    a->mUnk_14 = a->mUnk_18;
    a->mUnk_10 = a->mUnk_14;
}
#pragma thumb on
