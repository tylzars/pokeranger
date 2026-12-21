#pragma once

#include "types.h"
#include "main/code_02040018.h"
#include "main/code_020519cc.h"
#include "main/code_02053f70.h"
#include "main/code_0205f778.h"

struct Unk020dd9cc {
    /* 00 */ u16 mUnk_00[21];
};

extern Unk020dd9cc data_020dd9cc[];
extern Unk020dd9cc data_020dd9ce[];
extern Unk020dd9cc data_020dd9e2[];

s32 func_0204f568(s32 a);
void func_0204f5b4(Map *a);
s32 func_0204f5ec(Unk02040018E *a, Unk02003260A *b);
void func_0204f6b0(Map *a, s32 b);
void func_0204f760(Map *a, s32 b);
s32 func_0204f810(Unk02040018E *a, s32 b);
void func_0204f818(Map *a, Unk02003260A *b);
void func_0204f8cc(Unk02040018E *a, s32 b);
void func_0204f90c(Map *a, s32 b);
void func_0204f930(Unk02040018E *a, s32 b, s32 c);
void func_0204f9b8(Map *a, s32 b, s32 c);
void func_0204fa44(Map *a, s32 b, s32 c);
void func_0204fad4(Map *a, s32 b, s32 c, s32 d);
void func_0204fb34(Map *a, s32 b, s32 c, s32 d);
void func_0204fbb4(Map *a, Unk020519ccI *b);

// Declared here until the code that defines them is added.
