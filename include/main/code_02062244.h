#pragma once

#include "types.h"
#include "main/code_02063924.h"

struct Unk02062244C {
    /* 0x00 */ s32 mUnk_00;
};

struct Unk02062244B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk02062244C *mUnk_0c;
};

struct Unk02062244 {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ Unk02062244B *mUnk_40;
    /* 0x44 */ Unk02062244B *mUnk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ Unk020295fc *mUnk_58;
    /* 0x5c */ Unk020295fc *mUnk_5c;
    /* 0x60 */ Unk020295fc *mUnk_60;
    /* 0x64 */ Unk020295fc *mUnk_64;
    /* 0x68 */ Unk020295fc *mUnk_68;
    /* 0x6c */ Unk020295fc *mUnk_6c;
    /* 0x70 */ Unk020295fc *mUnk_70;
    /* 0x74 */ Unk02063924 *mUnk_74[15];
    /* 0xb0 */ Unk020295fc *mUnk_b0[15];
    /* 0xec */ Unk020295fc *mUnk_ec[5];
    /* 0x100 */ u16 mUnk_100;
    /* 0x102 */ u8 pad_102[0x2];
    /* 0x104 */ s16 mUnk_104;
    /* 0x106 */ s16 mUnk_106;
    /* 0x108 */ u8 mUnk_108;
    /* 0x109 */ u8 pad_109[0x1];
    /* 0x10a */ signed char mUnk_10a;
    /* 0x10b */ u8 pad_10b[0x1];
    /* 0x10c */ signed char mUnk_10c;
    /* 0x10d */ u8 pad_10d[0x3];
    /* 0x110 */ s16 mUnk_110;
    /* 0x112 */ u8 pad_112[0x39];
    /* 0x14b */ u8 mUnk_14b;
    /* 0x14c */ u8 pad_14c[0x3];
    /* 0x14f */ u8 mUnk_14f;
};

void func_02062244(Unk02062244 *a);
