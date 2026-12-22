#pragma once

#include "types.h"

struct Unk020b5214B;
struct Unk020b5504B;

struct Unk020b6494 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk020b5504B *mUnk_04;
    /* 0x08 */ Unk020b5504B *mUnk_08;
};

void func_020b6494(Unk020b6494 *a);
u32 func_020b64b4(Unk020b5504B *a);
u32 func_020b64cc(Unk020b5504B *a);
void func_020b64ec(Unk020b5504B *a, Unk020b5214B *b);
