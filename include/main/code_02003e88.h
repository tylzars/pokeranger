#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

struct Unk02004000 {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ UnkStruct_020f18c8 *mUnk_64;
};

// Declared here until the code that defines them is added.
s32 func_0201aa88(Unk020f18b4 *a, void *b);
s32 func_0201abe4(Unk020f18b4 *a, void *b);
s32 func_02058a80(void *a, void *b);
s32 func_02058ae0(void *a, void *b);
s32 func_0204f5ec(Unk02040018E *a, void *b);

s32 func_02004000(Unk02004000 *a, s32 b, s32 c, void *d);
s32 func_02004014();
void func_02004018(Unk02004000 *a, s32 b, s32 c, void *d, u8 e);
void func_02004038();
