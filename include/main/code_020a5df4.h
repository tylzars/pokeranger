#pragma once

#include "types.h"
#include "code_020bc990.h"

struct Unk020a5c54;

extern u8 data_020ef1a8[];
extern char data_020ef1b4[];

void func_020a5df4(Unk020a5c54 *a);
Unk020a5c54 *func_020a5e8c(Unk020a5c54 *a);
Unk020a5c54 *func_020a5ec8(Unk020a5c54 *a);

typedef struct Unk020f4fb4 {
    /* 00 */ void *mUnk_00;
    /* 04 */ struct NNSSndHeap *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
} Unk020f4fb4;

void func_020a5f3c(Unk020f4fb4 *a, s32 b);
void func_020a5f58(Unk020f4fb4 *a, s32 b);
s32 func_020a5f7c(Unk020f4fb4 *a);
void func_020a5fa8(Unk020f4fb4 *a, s32 b, s32 c);
