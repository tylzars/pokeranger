#pragma once

#include "types.h"

struct Unk0209b118 {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
};

struct Unk0209b118B {
    /* 0x00 */ Unk0209b118 *mUnk_00;
    /* 0x04 */ Unk0209b118 *mUnk_04;
    /* 0x08 */ s32 mUnk_08;
};

Unk0209b118 *func_0209b118(void *a, Unk0209b118B *b, Unk0209b118 *c);
