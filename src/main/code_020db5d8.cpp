#include "main/code_020db5d8.h"

static inline Unk020f44d8 __sinit_020db5d8_inline(u32 x, u32 y) {
    Unk020f44d8 point;

    point.mUnk_04 = x;
    point.mUnk_08 = y;
    point.mUnk_00 = 0x800;
    return point;
}

Unk020f44d8 gScrollPathPoints[14] = {
    __sinit_020db5d8_inline(0x40000, 0xb5400), __sinit_020db5d8_inline(0x40000, 0xaf000),
    __sinit_020db5d8_inline(0x3c800, 0x7aa00), __sinit_020db5d8_inline(0x44a00, 0x72400),
    __sinit_020db5d8_inline(0x45400, 0x65600), __sinit_020db5d8_inline(0x3b000, 0x59e00),
    __sinit_020db5d8_inline(0x20c00, 0x5ca00), __sinit_020db5d8_inline(0x1b200, 0x56e00),
    __sinit_020db5d8_inline(0x23200, 0x4a200), __sinit_020db5d8_inline(0x32000, 0x3dc00),
    __sinit_020db5d8_inline(0x2f600, 0xee00),  __sinit_020db5d8_inline(0x2f600, 0xdc00),
    __sinit_020db5d8_inline(0x2f600, 0xc800),
};
