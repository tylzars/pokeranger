#pragma once

#include "types.h"
#include "main/code_02049e1c.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02053f70.h"

struct Unk02050244A {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s8 mUnk_08;
    /* 09 */ s8 mUnk_09;
};

struct Unk0204fef8A {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u8 mUnk_0a;
};

void func_0204fef8(UnkStruct_02049e1c *a, u8 b);
u16 func_0204ff1c(UnkStruct_02049e1c *a);
void func_0204ff28(UnkStruct_02049e1c *a, u32 b, u32 c);
u16 func_0204ff50(UnkStruct_02049e1c *a);
u32 func_0204ff5c(Unk02003260C *a, u32 b);
s32 func_0204ff84(void *a, u32 b);
s32 func_02050008(void *a, u32 b);
s32 func_0205008c(void *a, u32 b);
s32 func_02050110(void *a, u32 b);
s32 func_0205017c(void *a, u32 b);
s32 func_020501e4(void *a, s32 b);
Vec3 func_02050244(void *a, s32 b);
s32 func_020502bc(Unk02040018E *a, s32 b);
void func_02050318(Unk02040018E *a, s32 b, s32 c);
Vec3 func_0205032c(Unk02040018E *a, s32 b);
void func_020503b4(UnkStruct_020519cc *a, s32 b);

// Declared here until the code that defines them is added.
void func_0205e2bc(void *a, s32 b);
