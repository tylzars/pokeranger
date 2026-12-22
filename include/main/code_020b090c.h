#pragma once

#include "types.h"

class UnkStruct_020b0a74 {
public:
    UnkStruct_020b0a74(s32 a);
    ~UnkStruct_020b0a74();

    /* 000 */ u8 pad_000[0x40];
    /* 040 */ u8 *mUnk_040;
    /* 044 */ s32 mUnk_044;
    /* 048 */ u8 pad_048[0x10];
    /* 058 */ s32 mUnk_058;
    /* 05c */ s32 mUnk_05c;
    /* 060 */ s32 mUnk_060;
    /* 064 */ s32 mUnk_064;
    /* 068 */ s32 mUnk_068;
    /* 06c */ s32 mUnk_06c;
    /* 070 */ s32 mUnk_070;
};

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
