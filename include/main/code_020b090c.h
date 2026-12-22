#pragma once

#include "types.h"

class UnkStruct_020b0a74;

struct Unk020af688A {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u16 mUnk_004[400];
};

typedef struct Unk020df260 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
} Unk020df260;

u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c);
