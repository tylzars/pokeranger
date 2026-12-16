#pragma once

#include "types.h"

#include "main/code_0206549c.h"
#include "main/code_0206f484.h"

struct Unk020655e0;

struct Unk020655e0D {
    /* 00 */ Unk0206549cB *mUnk_00;
};

typedef struct Unk020655e0B {
    /* 000 */ u16 mUnk_00;
    /* 002 */ u8 pad_002[0x2];
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ s32 mUnk_0c;
    /* 010 */ u8 pad_010[0x18];
    /* 028 */ u16 mUnk_28;
    /* 02a */ u8 pad_02a[0x22];
    /* 04c */ s32 mUnk_4c;
    /* 050 */ u8 pad_050[0x8];
    /* 058 */ struct Unk020655e0 *mUnk_58;
    /* 05c */ u8 pad_05c[0x14];
    /* 070 */ s32 mUnk_70;
    /* 074 */ s32 mUnk_74;
    /* 078 */ s32 mUnk_78;
    /* 07c */ u8 pad_07c[0x84 - 0x7c];
    /* 084 */ u16 mUnk_84;
    /* 086 */ u8 pad_086[0x2b6 - 0x86];
    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 pad_2ba[0x2cc - 0x2ba];
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ u8 pad_2d8[0x2e8 - 0x2d8];
    /* 2e8 */ s16 mUnk_2e8;
    /* 2ea */ s16 mUnk_2ea;
    /* 2ec */ s16 mUnk_2ec;
    /* 2ee */ u8 pad_2ee[0x14];
    /* 302 */ u16 mUnk_302;
    /* 304 */ s32 mUnk_304;
    /* 308 */ u8 pad_308[0x24];
    /* 32c */ s32 mUnk_32c;
    /* 330 */ u8 pad_330[0x9];
    /* 339 */ u8 mUnk_339_0 : 3;
    /* 339 */ u8 mUnk_339_3 : 3;
    /* 339 */ u8 mUnk_339_6 : 2;
    /* 33a */ u8 pad_33a[0x3];
    /* 33d */ u8 mUnk_33d;
    /* 33e */ u8 mUnk_33e;
    /* 33f */ u8 mUnk_33f_0 : 7;
    /* 33f */ u8 mUnk_33f_7 : 1;
    /* 340 */ u8 pad_340[0x34c - 0x340];
    /* 34c */ s32 mUnk_34c;
    /* 350 */ u8 pad_350[4];
    /* 354 */ s32 mUnk_354;
    /* 358 */ Unk0206f484 *mUnk_358;
    /* 35c */ u8 pad_35c[0x4];
    /* 360 */ struct Unk020655e0B *mUnk_360;
    /* 364 */ Unk020655e0D *mUnk_364;
} Unk020655e0B;

typedef struct Unk020655e0 {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ Unk020655e0B *mUnk_0c;
    /* 10 */ u8 pad_10[0x34 - 0x10];
    /* 34 */ Unk020655e0B *mUnk_34;
    /* 38 */ u8 mUnk_38[0xe];
    /* 46 */ u8 mUnk_46;
} Unk020655e0;

typedef struct Unk020655e0C {
    /* 00 */ struct Unk020655e0B *mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020655e0C;

u8 func_020655e0(Unk020655e0 *p);
u32 func_020655f4(Unk020655e0 *p);
