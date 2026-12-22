#pragma once

#include "types.h"
#include "main/code_020a2fb4.h"
#include "main/code_02016f20.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_02003260.h"

struct Unk0209cfd4B {
    /* 00 */ u8 pad_00[0x18];
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ Vec3 mUnk_34;
};

struct Unk0209cfd4C {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk02003260E mUnk_0c;
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s32 mUnk_2c;
};

s32 func_0209cfd4(UnkStruct_020a2fb4 *a, s32 b);
