#pragma once

#include "types.h"

struct Yakumono;
struct Unk02092d04L;

// Declared here until the code that defines them is added.
void func_01ffef2c(void *a);

s32 func_02091280(Yakumono *a);
s32 func_0209149c(Yakumono *a);
void func_020914e4(Yakumono *a, s32 b);
s32 func_020914f8(Yakumono *a, s32 b, s32 c);
s32 func_02091548(Yakumono *a, s32 b, s32 c);
void func_02091574(Yakumono *a, s32 b);
void func_020918e4(Yakumono *a, s32 b);
s32 func_02091910(Yakumono *a);
void func_0209193c(Yakumono *a, s32 b);
s32 func_02091a38(Yakumono *a, s32 b);
void func_02091a84(Yakumono *a, s32 b, s32 c);
void func_02091abc(Yakumono *a, Unk02092d04L *b, s32 c);
Vec3 func_02091d78(Yakumono *a);
Unk02092d04L *func_0209202c(Yakumono *a, s32 b, s32 c);

typedef struct Unk020f4734D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
} Unk020f4734D;

typedef struct Unk020f4734C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734D mUnk_04[4];
} Unk020f4734C;
