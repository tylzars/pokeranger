#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020878ac.h"
#include "main/code_02019000.h"
#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020901d4.h"
#include "main/code_0209026c.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"

struct Unk020893d8B {
    /* 000 */ u8 pad_000[0x9d4];
    /* 9d4 */ u32 mUnk_9d4;
};

void func_020893d8(UnkStruct_0208a0b4 *a);

// callees without a header yet
s32 func_02018fcc(u8 *a);
u32 func_02019754(u8 *a);
