#pragma once

#include "types.h"

struct Unk02058450D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02058450G {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ Unk02058450D *mUnk_0c;
    /* 10 */ u8 pad_10[4];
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
    /* 1ae8 */ Unk02058450G *mUnk_1ae8;
};

struct Unk02058450E {
    /* 00 */ u8 pad_00[0x44];
    /* 44 */ Unk02058450A *mUnk_44;
};

s32 func_02058450(Unk02058450E *a, Unk02058450D *b);
