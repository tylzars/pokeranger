#pragma once

#include "types.h"
#include "matrix_2x2_identity.h"
#include "main/code_02096248.h"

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

void func_02054070(Unk02096248B *a, Unk02096248F *b);
void func_0205407c(Unk02096248B *a, Unk02096248F *b);
s32 func_020540ec(Unk02096248B *a, s32 b);
s32 func_02054120(Unk02096248B *a, Unk02096248F *b);
void func_02054190(Unk02096248B *a, u8 b);
void func_020541b8(Unk02096248B *a, u16 b);
void func_020541e0(Unk02096248B *a);
void func_020542f8(Unk02096248B *a, s32 b, s32 c);
void func_0205430c(Unk02096248B *a);
void func_0205435c(Unk02096248B *a);
void func_02054598(Unk02096248B *a);
s32 func_0205459c(Unk02096248B *a, s32 b, s32 c);
void func_020545e0(Unk02096248B *a, s32 b, s32 c);
void func_020546b4(s32 a, s32 b, s32 c);
void func_020546e4(s32 a, s32 b, s32 c);
void func_02054714(Unk02096248B *a, s32 b, s32 c);
void func_02054be0(Unk02096248B *a, s32 b, s32 c);
void func_02054d74(Unk02096248B *a);
void func_02054d80(Unk02096248B *a);
u8 func_02054d8c(Unk02096248B *a);
u8 func_02054d94(Unk02096248B *a);

// Declared here until the code that defines them is added.
s32 func_02054f8c(Unk02096248B *a);
s32 func_02054d9c(Unk02096248B *a);
s32 func_02055b0c(s32 a);
struct Unk020f458c;
extern "C" void func_01ffb4f0(Unk02096248B *a);
