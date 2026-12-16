#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0208fc40.h"

struct Unk0208f878 {
    /* 0x000 */ u8 pad_000[0xc24];
    /* 0xc24 */ Unk020295fc mUnk_c24;
    /* ??? */ u8 pad_c24b[0xc90 - 0xc24 - sizeof(Unk020295fc)];
    /* 0xc90 */ Unk020295fc *mUnk_c90;
    /* 0xc94 */ Unk020295fc *mUnk_c94;
    /* 0xc98 */ u8 pad_c98[0x28];
    /* 0xcc0 */ u8 mUnk_cc0;
};

void func_0208f878(Unk0208f878 *a, s32 b);
