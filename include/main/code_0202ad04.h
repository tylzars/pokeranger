#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk0202ad04C {
    /* 00 */ u16 mUnk_00_0 : 14;
    /* 00 */ u16 mUnk_00_14 : 2;
};

struct Unk0202ad04D {
    /* 00 */ s16 mUnk_00_0 : 14;
    /* 00 */ s16 mUnk_00_14 : 2;
};

union Unk0202ad04B {
    /* 00 */ u16 mUnk_00;
    /* 00 */ Unk0202ad04C mUnk_00C;
    /* 00 */ s16 mUnk_00S;
};

void func_0202ad04();
void func_0202ad08();
void func_0202b380(u32 a, Unk020f3988B *b);
void func_0202b400(u32 a, Unk020f3988B *b);
void func_0202b47c(u32 a, Unk020f3988B *b);
void func_0202b4f8(u32 a, Unk020f3988B *b);
