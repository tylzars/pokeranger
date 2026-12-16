#pragma once

#include "types.h"

struct Unk02062244 {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *mUnk_68;
    /* 0x6c */ void *mUnk_6c;
    /* 0x70 */ u8 pad_70[0x94];
    /* 0x104 */ s16 mUnk_104;
    /* 0x106 */ s16 mUnk_106;
};

void func_02062244(Unk02062244 *a);
