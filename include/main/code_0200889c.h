#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_0200e000.h"
#include "main/code_0206549c.h"

struct Unk0200889cB {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
};

struct Unk0200889cA {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ Unk0200889cB *mUnk_10;
};

// Declared here until the code that defines them is added.
Unk0200889cA *func_02058e9c(void *a);
void func_0200ed4c(UnkStruct_02007bc4 *a);
void func_0200eda4(UnkStruct_02007bc4 *a);
void func_0200edec(UnkStruct_02007bc4 *a);
Unk0206549c *func_020655d8(Unk0206549c *a);
void func_02064e58(u32 *a);
s32 func_01ffea60(Unk0206549c *a, u8 *b);
void func_02065610(Unk0206549c *a, UnkStruct_02007bc4 *b);
