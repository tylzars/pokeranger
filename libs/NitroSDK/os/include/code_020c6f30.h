#pragma once

#include "types.h"

typedef struct Unk020c6f30 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[2];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
} Unk020c6f30;

#ifdef __cplusplus
extern "C" {
#endif

void func_020c6f30(Unk020c6f30 *a);

#ifdef __cplusplus
}
#endif
