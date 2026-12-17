#pragma once

#include "types.h"
#include "main/code_02096248.h"

struct Unk02055b20A {
    union {
        struct {
            /* 00 */ u16 mUnk_00;
            /* 02 */ u8 mUnk_02;
            /* 03 */ u8 mUnk_03;
            /* 04 */ u8 mUnk_04;
            /* 05 */ u8 mUnk_05;
            /* 06 */ u16 mUnk_06;
        };
        struct {
            /* 00 */ u16 pad_00;
            /* 02 */ u16 mUnk_02h;
            /* 04 */ u16 mUnk_04h;
            /* 06 */ u16 mUnk_06h;
        };
        struct {
            /* 00 */ u16 pad_00w;
            /* 02 */ u16 pad_02w;
            /* 04 */ s32 mUnk_04w;
        };
    };
};

struct Unk02055b20B {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u8 *mUnk_08;
    /* 0c */ u8 pad_0c[0xc];
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ u16 *mUnk_20;
    /* 24 */ u16 *mUnk_24;
    /* 28 */ u8 *mUnk_28;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
    /* 34 */ Unk02055b20A *mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

extern Unk02096248D data_020ddaf4;

Unk02096248D func_02055b20(s32 a, s32 b, u32 c);
s32 func_02055d08(Unk02055b20B *a, s32 b, s32 c);
