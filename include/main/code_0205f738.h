#pragma once

#include "types.h"
#include "main/code_02061324.h"

struct Unk0205f738 {
    /* 000 */ u8 pad_000[0x45];
    /* 045 */ u8 mUnk_45;
    /* 046 */ u8 pad_046[0xd2];
    /* 118 */ Unk02061324 mUnk_118;
};

void func_0205f738(Unk0205f738 *a, int b, int c);
