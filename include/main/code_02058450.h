#pragma once

#include "types.h"

struct Unk02003260C;
struct Unk0204fc00B;

struct Unk02058450D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02058450M {
    /* 00 */ u16 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk02058450D *mUnk_0c;
};

struct Unk02058450A {
    /* 0000 */ u8 pad_0000[0xc];
    /* 000c */ Unk02058450D mUnk_000c;
    /* 0014 */ u8 pad_0014[0x340];
    /* 0354 */ Unk02058450M *mUnk_0354;
    /* 0358 */ u8 pad_0358[0x1790];
    /* 1ae8 */ Unk0204fc00B *mUnk_1ae8;
};

struct Unk02058450R {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[2];
};

struct Unk02058450E {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x7];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16[2];
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ Unk02003260C *mUnk_44;
    /* 48 */ u8 pad_48[4];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk02058450R mUnk_50[1];
};

s32 func_02058450(Unk02058450E *a, Unk02058450D *b);
