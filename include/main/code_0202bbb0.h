#pragma once

#include "types.h"

struct Unk0202bbb0C {
    /* 0x0 */ u32 mUnk_00;
    /* 0x4 */ u16 mUnk_04;
};

struct Unk0202bbb0B {
    /* 0x0 */ u8 pad_00[8];
    /* 0x8 */ Unk0202bbb0C *mUnk_08;
};

struct Unk0202bbb0 {
    /* 0x0 */ u8 pad_00[4];
    /* 0x4 */ Unk0202bbb0B *mUnk_04;
};

void func_0202bbcc(Unk0202bbb0 *a, void *b, u32 c, u16 d);
void func_0202bbb0(Unk0202bbb0 *a, void *b);
