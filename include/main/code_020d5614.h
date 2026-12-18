#pragma once

#include "types.h"
#include "main/unk_c_types.h"
#include "main/unk_types.h"

typedef struct Unk020f9f74 {
    /* 00 */ u8 pad_00[0x1c];
    /* 1c */ s32 mUnk_1c;
} Unk020f9f74;

typedef void (*Unk020fa370)(s32 a);

extern Unk020f9f74 data_020f9f74;
extern u8 data_020fa040[];
extern Unk020fa370 data_020fa370[];

extern "C" s32 func_020c6d70(void *a);
extern "C" void func_020c6ea4(void *a);
extern "C" void func_020c6e34(void *a);
extern "C" void func_020d2c34(s32 a);

s32 func_020d5614(s32 a);
