#pragma once

#include "types.h"

class UnkStruct_021033d4;

void func_ov013_02100b00(UnkStruct_021033d4 *a, u16 *b);
void func_ov013_02100b00(UnkStruct_021033d4 *a, u16 *b);

struct Unk021033d4D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u32 **mUnk_20;
};

struct Unk021033d4C {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ Unk021033d4D *mUnk_1c;
};
