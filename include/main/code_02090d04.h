#pragma once

#include "types.h"
#include "main/code_02092d04.h"
#include "main/code_02090a0c.h"
#include "main/code_0200405c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_020921a4.h"

struct Unk02090d04B {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ u32 mUnk_48;
};

extern char *data_020eba74[];

// Declared here until the code that defines it is added.

void func_02090d78(Unk020519ccF *a);
void func_02090d9c(Unk020519ccF *a);
void func_02090dc8(Unk020519ccF *a);
void func_02090df4(Unk020519ccF *a);
void func_02090e88(Yakumono *a);
void func_02090eb8(Yakumono *a, Character *b);
s32 func_02090f2c(Yakumono *a);
void func_02090f38(Yakumono *a, Character *b);
Vec3 func_02090f98(Yakumono *a, UnkStruct_020346f0 *b);
s32 func_02091160(Yakumono *a);
