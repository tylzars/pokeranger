#include "main/code_020db5d8.h"

#pragma optimize_for_size off

static inline Unk020f44d8 __sinit_020db5d8_inline(u32 a, u32 b) {
    Unk020f44d8 r;

    r.mUnk_04 = a;
    r.mUnk_08 = b;
    r.mUnk_00 = 0x800;
    return r;
}

// non-matching: frame, order: the push list lacks lr and ends with pop {r4, r5} and bx lr, not pop {r4, r5, pc}; the
// frame is 160 bytes, not 156
Unk020f44d8 data_020f44d8 = __sinit_020db5d8_inline(0x40000, 0xb5400);
Unk020f44d8 data_020f44e4 = __sinit_020db5d8_inline(0x40000, 0xaf000);
Unk020f44d8 data_020f44f0 = __sinit_020db5d8_inline(0x3c800, 0x7aa00);
Unk020f44d8 data_020f44fc = __sinit_020db5d8_inline(0x44a00, 0x72400);
Unk020f44d8 data_020f4508 = __sinit_020db5d8_inline(0x45400, 0x65600);
Unk020f44d8 data_020f4514 = __sinit_020db5d8_inline(0x3b000, 0x59e00);
Unk020f44d8 data_020f4520 = __sinit_020db5d8_inline(0x20c00, 0x5ca00);
Unk020f44d8 data_020f452c = __sinit_020db5d8_inline(0x1b200, 0x56e00);
Unk020f44d8 data_020f4538 = __sinit_020db5d8_inline(0x23200, 0x4a200);
Unk020f44d8 data_020f4544 = __sinit_020db5d8_inline(0x32000, 0x3dc00);
Unk020f44d8 data_020f4550 = __sinit_020db5d8_inline(0x2f600, 0xee00);
Unk020f44d8 data_020f455c = __sinit_020db5d8_inline(0x2f600, 0xdc00);
Unk020f44d8 data_020f4568 = __sinit_020db5d8_inline(0x2f600, 0xc800);
