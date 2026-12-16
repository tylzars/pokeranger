#pragma once

#include "types.h"

typedef struct Unk02095ff4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02095ff4B;

typedef struct Unk02095ff4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x1c];
} Unk02095ff4C;

typedef struct Unk02095ff4 {
    /* 0000 */ u8 pad_0000[0xa3c];
    /* 0a3c */ Unk02095ff4C mUnk_0a3c[128];
    /* 1a3c */ Unk02095ff4B mUnk_1a3c[128];
} Unk02095ff4;

Unk02095ff4B *func_02095ff4(Unk02095ff4 *p);
Unk02095ff4C *func_0209602c(Unk02095ff4 *p);
