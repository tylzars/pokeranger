#pragma once

#include "types.h"
#include "swi_runtime_support_4.h"

typedef struct Unk020d9560 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u8 *mUnk_0c;
} Unk020d9560;

typedef struct Unk020d97a4 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
} Unk020d97a4;

extern "C" s32 func_020da798(u32 a, u32 b, u32 *c);
extern "C" void func_020da9a4();
extern "C" void func_020da5a4(u32 a, Unk020da588B *b);
extern "C" void func_020d90b0(Unk020da588D *a, Unk020da588B *b);
extern "C" u8 func_020da1f4(Unk020da588E *a);
extern "C" void func_020d9978(Unk020da588D *a, Unk020da588B *b, u8 *c);
extern "C" void RestoreSavedRegistersAndJump(Unk020da588D *a, Unk020da588B *b, u32 c);

void func_020d9418(Unk020da588D *a);
void func_020d94f8(Unk020da588D *a, s32 b, u32 c);
u8 *func_020d9560(Unk020da588D *a, Unk020da588B *b, u32 *c);
void func_020d973c(Unk020da588D *a, Unk020da588B *b, Unk020d9560 *c, u8 *d);
s32 func_020d97a4(u32 a, Unk020d9560 *b);
u8 *func_020d9828(Unk020da588D *a, Unk020da588B *b);
