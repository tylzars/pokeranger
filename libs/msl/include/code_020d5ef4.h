#pragma once

#include "types.h"

typedef struct Unk020d5ef4 {
    /* 00 */ u8 mUnk_00[2];
    /* 02 */ s16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05[0x20];
} Unk020d5ef4;

typedef struct Unk020d5ef4B {
    /* 00 */ u8 mUnk_00[2];
    /* 02 */ s16 mUnk_02;
} Unk020d5ef4B;

#ifdef __cplusplus
extern "C" {
#endif

void func_020d5ef4(Unk020d5ef4B *a, s32 b, s32 c, Unk020d5ef4 *d);

#ifdef __cplusplus
}
#endif
