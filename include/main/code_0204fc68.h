#pragma once

#include "types.h"
#include "main/code_02040018.h"
#include "main/code_020519cc.h"
#include "main/code_0200db4c.h"

struct Unk0204fc68A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08[4];
};

s32 func_0204fc68(Unk02040018E *a, s32 b);
u16 func_0204fca8(void *a, u32 b);
Unk0200db4cA func_0204fcc8(Unk02040018E *a, s32 b);
s32 func_0204fd08(UnkStruct_020519cc *a, s32 b);
Unk0204fc68A *func_0204fd28(void *a, u32 b);
Vec3 func_0204fd64(Unk02040018E *a);
