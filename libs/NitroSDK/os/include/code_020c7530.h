#pragma once

#include "types.h"
#include "os_alloc.h"

typedef Cell Unk020c7530N;

typedef struct Unk020c7530E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020c7530N *mUnk_04;
    /* 08 */ Unk020c7530N *mUnk_08;
} Unk020c7530E;

typedef struct Unk020c7530 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk020c7530N *mUnk_08;
    /* 0c */ Unk020c7530N *mUnk_0c;
    /* 10 */ Unk020c7530E *mUnk_10;
} Unk020c7530;

extern Unk020c7530 *data_020f6be8[9];

#ifdef __cplusplus
extern "C" {
#endif

s32 func_020c7530(s32 a, s32 b);

#ifdef __cplusplus
}
#endif
