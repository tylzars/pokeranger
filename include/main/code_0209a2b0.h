#pragma once

#include "types.h"
#include "main/code_020b5214.h"
#include "main/unk_types.h"

struct Unk0209a2b0 {
    /* 0x00 */ u8 pad_00[0x4e];
    /* 0x4e */ u8 mUnk_4e;
    /* 0x4f */ u8 pad_4f[0x15];
    /* 0x64 */ Unk020b5214B **mUnk_64;
    /* 0x68 */ Unk020b5214B **mUnk_68;
    /* 0x6c */ u8 pad_6c[0x14];
    /* 0x80 */ Unk020b5214B **mUnk_80;
    /* 0x84 */ Unk020b5214B **mUnk_84;
};

void func_0209a2b0(Unk0209a2b0 *a, s32 b);
