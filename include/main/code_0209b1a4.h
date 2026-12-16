#pragma once

#include "types.h"
#include "main/code_0209b118.h"

struct Unk0209b1a4B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct Unk0209b1a4 : public Unk0209b118B {
    /* 0x0c */ Unk0209b118B mUnk_0c;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1c */ Unk0209b1a4B **mUnk_1c;
};

void func_0209b1a4(void *a, Unk0209b118 *b, Unk0209b118 *c);
u32 func_0209b1b4(Unk0209b1a4 *a, s32 b);
u32 *func_0209b1c8(Unk0209b1a4 *a, s32 b);
