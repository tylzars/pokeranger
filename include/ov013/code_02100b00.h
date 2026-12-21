#pragma once

#include "types.h"

class ModeCommu;

void func_ov013_02100b00(ModeCommu *a, u16 *b);
void func_ov013_02100b00(ModeCommu *a, u16 *b);

struct Unk021033d4D {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u32 **mUnk_20;
};

struct Unk021033d4C {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ Unk021033d4D *mUnk_1c;
};
