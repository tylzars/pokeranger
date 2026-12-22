#pragma once

#include "types.h"
#include "matrix_2x2_identity.h"

struct Unk02096248F;
class MapBg;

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

void func_02054070(MapBg *a, Unk02096248F *b);
void func_0205407c(MapBg *a, Unk02096248F *b);
s32 func_020540ec(MapBg *a, s32 b);
s32 func_02054120(MapBg *a, Unk02096248F *b);
void func_02054190(MapBg *a, u8 b);
void func_020541b8(MapBg *a, u16 b);
void func_020541e0(MapBg *a);
void func_020542f8(MapBg *a, s32 b, s32 c);
void func_02054598(MapBg *a);
s32 func_0205459c(MapBg *a, s32 b, s32 c);
void func_020545e0(MapBg *a, s32 b, s32 c);
void func_020546b4(s32 a, s32 b, s32 c);
void func_020546e4(s32 a, s32 b, s32 c);
void func_02054714(MapBg *a, s32 b, s32 c);
void func_02054be0(MapBg *a, s32 b, s32 c);
void func_02054d74(MapBg *a);
void func_02054d80(MapBg *a);
u8 func_02054d8c(MapBg *a);
u8 func_02054d94(MapBg *a);

struct Unk020f458c;

extern Unk020f44cc *data_020f44cc;

#include "main/code_02096248.h"

s32 func_02054d9c(MapBg *a);
void func_02054ddc(MapBg *a);
void func_02054e6c(MapBg *a);
void func_02054efc(MapBg *a);
s32 func_02054f8c(MapBg *a);
s32 func_02054fd0(MapBg *a);
void func_02055020(s32 a, s32 b, s32 c);
void func_02055050(s32 a, s32 b, s32 c);
s32 func_02055080(MapBg *a, s32 b);
s32 func_020552dc(MapBg *a);
void func_0205539c(MapBg *a, s32 b, s32 c, s32 d, s32 e);

#include "main/code_02055b20.h"

extern "C" void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

extern u8 data_020e6fe4[];

// Declared here until the code that defines them is added.
