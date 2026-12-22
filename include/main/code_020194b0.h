#pragma once

#include "types.h"

struct Unk020194b0B {
    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mUnk_01;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct Unk020194b0 {
    void func_0201931c();
    u32 func_020194b0(u32 b);
    void func_020194d4(u32 b, u32 c);
    /* 0x000 */ u8 mUnk_000;
    /* 0x001 */ u8 pad_001[0x1];
    /* 0x002 */ u16 mUnk_002;
    /* 0x004 */ u16 mUnk_004[0xf];
    /* 0x022 */ u8 pad_022[0x2];
    /* 0x024 */ u32 mUnk_024[0x100];
    /* 0x424 */ u32 mUnk_424[0x7b];
    /* 0x610 */ u8 mUnk_610[0x25];
    /* 0x635 */ u8 mUnk_635[0xd6];
    /* 0x70b */ u8 mUnk_70b[0x31];
    /* 0x73c */ u8 mUnk_73c[0x90];
    /* 0x7cc */ Unk020194b0B mUnk_7cc[0x41];
    /* 0x9d4 */ s32 mUnk_9d4;
    /* 0x9d8 */ u16 mUnk_9d8;
    /* 0x9da */ u16 mUnk_9da;
    /* 0x9dc */ u8 mUnk_9dc;
    /* 0x9dd */ u8 mUnk_9dd;
    /* 0x9de */ u8 mUnk_9de;
    /* 0x9df */ u8 mUnk_9df;
    /* 0x9e0 */ u8 mUnk_9e0;
    /* 0x9e1 */ u8 mUnk_9e1;
    /* 0x9e2 */ u16 mUnk_9e2;
    /* 0x9e4 */ u16 mUnk_9e4;
    /* 0x9e6 */ u16 mUnk_9e6;
    /* 0x9e8 */ u16 mUnk_9e8;
    /* 0x9ea */ u16 mUnk_9ea;
    /* 0x9ec */ u16 mUnk_9ec;
    /* 0x9ee */ u16 mUnk_9ee;
};

u32 func_020194f4(Unk020194b0 *a);
