#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020b51f8.h"
#include "main/code_020b5214.h"
#include "main/code_020b54bc.h"
#include "main/code_020b6494.h"

struct Unk020b5504B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk020b5214B *mUnk_04;
    /* 08 */ Unk020b5504B *mUnk_08;
    /* 0c */ Unk020b5504B *mUnk_0c;
};

struct Unk020b5504 {
    /* 0000 */ u8 pad_0000[0x8];
    /* 0008 */ Unk020b5504B *mUnk_0008;
    /* 000c */ Unk020b5504B *mUnk_000c;
    /* 0010 */ Unk020b5504B *mUnk_0010;
    /* 0014 */ u8 pad_0014[0x2800];
    /* 2814 */ Unk020b5214 mUnk_2814;
    /* 2824 */ Unk020b51f8 mUnk_2824;
    /* 2830 */ u8 pad_2830[0x4];
    /* 2834 */ Unk020b51f8 mUnk_2834;
};

void func_020b5504(Unk020b5504 *a);
void func_020b5530(Unk020b5504 *a);
void func_020b55d0(Unk020b5504 *a);
void func_020b5600(Unk020b5504 *a, u32 b, u32 c);
