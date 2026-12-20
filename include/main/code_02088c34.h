#pragma once

#include "types.h"
#include "main/code_02097f4c.h"

struct Unk020b5214B;
class UnkStruct_0209a610;

typedef struct Unk020f4754 : Unk02097f4c {
    /* 2c */ u16 *mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ UnkStruct_0209a610 *mUnk_34[8];
    /* 54 */ Unk020b5214B **mUnk_54;
    /* 58 */ Unk020b5214B **mUnk_58;
    /* 5c */ Unk020b5214B **mUnk_5c;
    /* 60 */ Unk020b5214B **mUnk_60;
    /* 64 */ void *mUnk_64;
    /* 68 */ void *mUnk_68;
} Unk020f4754;

// callees without a header yet
s32 func_02098a3c(Unk020f4754 *a, UnkStruct_0209a610 *b);
