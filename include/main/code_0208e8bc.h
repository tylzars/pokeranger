#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct UnkStruct_0208eebc;

struct UnkStruct_0208802cD {
    /* 000 */ u8 pad_000[0x48];
    /* 048 */ u8 pad_048[0xc24 - 0x48];
    /* c24 */ Unk020295fc mUnk_0c24;
    /* ??? */ u8 pad_c24b[0xc88 - 0xc24 - sizeof(Unk020295fc)];
    /* c88 */ signed char mUnk_c88;
    /* c89 */ u8 pad_c89[7];
    /* c90 */ void *mUnk_c90;
    /* c94 */ Unk020295fc *mUnk_c94;
    /* c98 */ u8 pad_c98[4];
    /* c9c */ u8 mUnk_c9c;
    /* c9d */ u8 pad_c9d[3];
    /* ca0 */ s32 mUnk_ca0;
    /* ca4 */ u8 pad_ca4[4];
    /* ca8 */ u16 mUnk_ca8;
    /* caa */ u16 mUnk_caa;
    /* cac */ u8 pad_cac[0xcb8 - 0xcac];
    /* cb8 */ u16 mUnk_cb8;
    /* cba */ u16 mUnk_cba;
    /* cbc */ u16 mUnk_cbc;
    /* cbe */ u16 mUnk_cbe;
    /* cc0 */ u8 pad_cc0;
    /* cc1 */ u8 mUnk_cc1;
};

BOOL func_0208e8bc(UnkStruct_0208eebc *p);
BOOL func_0208e8e8(UnkStruct_0208eebc *p);
