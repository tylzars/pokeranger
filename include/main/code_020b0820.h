#pragma once

#include "types.h"

struct Unk020f4fc8;
class UnkStruct_020b0a74;

struct Unk020af688A {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u16 mUnk_004[400];
};

typedef struct Unk020df260 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
} Unk020df260;

typedef struct Unk020f4fc8C {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
} Unk020f4fc8C;

extern UnkStruct_020b0a74 *data_020f4fcc;

Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a);
Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a);
u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c);
