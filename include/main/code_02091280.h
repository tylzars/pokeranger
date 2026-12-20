#pragma once

#include "types.h"

struct Unk02092d04;
struct Unk02092d04L;

// Declared here until the code that defines them is added.
void func_01ffef2c(void *a);

s32 func_02091280(Unk02092d04 *a);
s32 func_0209149c(Unk02092d04 *a);
void func_020914e4(Unk02092d04 *a, s32 b);
s32 func_020914f8(Unk02092d04 *a, s32 b, s32 c);
s32 func_02091548(Unk02092d04 *a, s32 b, s32 c);
void func_02091574(Unk02092d04 *a, s32 b);
void func_020918e4(Unk02092d04 *a, s32 b);
s32 func_02091910(Unk02092d04 *a);
void func_0209193c(Unk02092d04 *a, s32 b);
s32 func_02091a38(Unk02092d04 *a, s32 b);
void func_02091a84(Unk02092d04 *a, s32 b, s32 c);
void func_02091abc(Unk02092d04 *a, Unk02092d04L *b, s32 c);
void func_02091b6c(Unk02092d04 *a);
Vec3 func_02091d78(Unk02092d04 *a);
Unk02092d04L *func_0209202c(Unk02092d04 *a, s32 b, s32 c);

typedef struct Unk020f4734D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
} Unk020f4734D;

typedef struct Unk020f4734C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734D mUnk_04[4];
} Unk020f4734C;
