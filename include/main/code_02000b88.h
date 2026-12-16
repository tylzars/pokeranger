#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk02000b88B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
};

// Declared here until the code that defines them is added.
u32 *func_020b0ef0(s32 a, s32 b);
extern "C" s32 func_020c7510(s32 a, u32 *b);

void main();
