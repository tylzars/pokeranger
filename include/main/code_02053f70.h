#pragma once

#include "types.h"
#include "matrix_2x2_identity.h"
#include "main/code_02096248.h"
#include "main/code_02054d9c.h"
#include "main/code_02055b0c.h"

typedef struct Unk020f44ccA {
    /* 00 */ Unk020c1404 mUnk_00[4];
} Unk020f44ccA;

typedef struct Unk020f44ccB {
    /* 00 */ s32 mUnk_00[4];
} Unk020f44ccB;

typedef struct Unk020f44cc {
    Unk020f44cc();
    ~Unk020f44cc();
    void func_02053f70();

    /* 00 */ Unk020f44ccA mUnk_00;
    /* 40 */ Unk020f44ccB mUnk_40;
    /* 50 */ Unk020f44ccB mUnk_50;
    /* 60 */ Unk020f44ccA mUnk_60;
    /* a0 */ Unk020f44ccB mUnk_a0;
    /* b0 */ Unk020f44ccB mUnk_b0;
} Unk020f44cc;

struct Unk02053f70C {
    /* 00 */ u32 mUnk_00_0 : 3;
    /* 00 */ u32 mUnk_00_3 : 1;
    /* 00 */ u32 mUnk_00_4 : 4;
    /* 00 */ u32 mUnk_00_8 : 5;
    /* 00 */ u32 mUnk_00_13 : 19;
};

union Unk02053f70D {
    /* 00 */ u32 mUnk_00;
    /* 00 */ Unk02053f70C mUnk_00C;
};

void func_02054070(UnkStruct_020555a8 *a, Unk02096248F *b);
void func_0205407c(UnkStruct_020555a8 *a, Unk02096248F *b);
s32 func_020540ec(UnkStruct_020555a8 *a, s32 b);
s32 func_02054120(UnkStruct_020555a8 *a, Unk02096248F *b);
void func_02054190(UnkStruct_020555a8 *a, u8 b);
void func_020541b8(UnkStruct_020555a8 *a, u16 b);
void func_020541e0(UnkStruct_020555a8 *a);
void func_020542f8(UnkStruct_020555a8 *a, s32 b, s32 c);
void func_02054598(UnkStruct_020555a8 *a);
s32 func_0205459c(UnkStruct_020555a8 *a, s32 b, s32 c);
void func_020545e0(UnkStruct_020555a8 *a, s32 b, s32 c);
void func_020546b4(s32 a, s32 b, s32 c);
void func_020546e4(s32 a, s32 b, s32 c);
void func_02054714(UnkStruct_020555a8 *a, s32 b, s32 c);
void func_02054be0(UnkStruct_020555a8 *a, s32 b, s32 c);
void func_02054d74(UnkStruct_020555a8 *a);
void func_02054d80(UnkStruct_020555a8 *a);
u8 func_02054d8c(UnkStruct_020555a8 *a);
u8 func_02054d94(UnkStruct_020555a8 *a);

// Declared here until the code that defines them is added.
struct Unk020f458c;
extern "C" void func_01ffb4f0(UnkStruct_020555a8 *a);
