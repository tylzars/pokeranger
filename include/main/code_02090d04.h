#pragma once

#include "types.h"
#include "main/code_02092d04.h"
#include "main/code_02090a0c.h"
#include "main/code_0200405c.h"
#include "main/code_020519cc.h"
#include "main/code_020346f0.h"
#include "main/code_020925bc.h"

struct Unk02090d04B {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ u32 mUnk_48;
};

extern u8 *data_020eba74[];

// Declared here until the code that defines it is added.

s32 func_02090d04(Unk02092d04 *a);
s32 func_02090d18(Unk02092d04 *a);
Unk02005450B **func_02090d2c(Unk02092d04 *a);
Vec3 func_02090d34();
void func_02090d68(Unk02092d04 *a, s32 b);
u8 func_02090d70(Unk02092d04 *a);
void func_02090d78(Unk020519ccF *a);
void func_02090d9c(Unk020519ccF *a);
void func_02090dc8(Unk020519ccF *a);
void func_02090df4(Unk020519ccF *a);
void func_02090e88(Unk02092d04 *a);
void func_02090eb8(Unk02092d04 *a, UnkStruct_0200568c *b);
s32 func_02090f2c(Unk02092d04 *a);
void func_02090f38(Unk02092d04 *a, UnkStruct_0200568c *b);
Vec3 func_02090f98(Unk02092d04 *a, UnkStruct_020346f0 *b);
void func_0209110c(Unk02092d04 *a, Unk0206549c *b);
void func_0209115c(Unk02092d04 *a, UnkStruct_02064f60 *b);
s32 func_02091160(Unk02092d04 *a);
