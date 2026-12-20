#pragma once

#include "types.h"

struct Unk020f18b4;
class UnkStruct_020f18c8;

struct Unk02004000 {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ UnkStruct_020f18c8 *mUnk_64;
};

s32 func_02004000(Unk02004000 *a, s32 b, s32 c, void *d);
s32 func_02004014();
void func_02004018(Unk02004000 *a, s32 b, s32 c, void *d, u8 e);
void func_02004038();

extern Unk020f18b4 *data_020f18b4;
