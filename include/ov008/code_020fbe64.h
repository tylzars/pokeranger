#pragma once

#include "types.h"

struct Unk020fa8b0B;
struct Unk020fc4f4B;

void func_ov008_020fbe64(Unk020fa8b0B *a);
void func_ov008_020fbe94(Unk020fc4f4B *a);
Unk020fc4f4B *func_ov008_020fbf0c(Unk020fc4f4B *a, u32 b);
void func_ov008_020fc1e4(Unk020fa8b0B *a, s32 b, s32 c, u32 d, bool e, s32 f, s32 g, s32 h);

struct Unk020fc4f4A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

#include "main/code_020a9b4c.h"

struct Unk020fc4f4G;

extern u8 data_ov008_020fd288[];

struct Unk020fc4f4D {
    /* 00 */ s8 mUnk_00;
    /* 01 */ s8 mUnk_01;
};

struct Unk020fc4f4C {
    /* 00 */ Unk020fc4f4D mUnk_00[0xfe];
    /* 1fc */ s32 mUnk_1fc;
};

extern Unk020fc4f4C data_ov008_020fcd68;

s32 func_ov008_020fc4f4(s32 a);
u32 func_ov008_020fc4fc(u32 a);
u32 func_ov008_020fc508(u32 a);
void func_ov008_020fc510(Unk020a9b4cA *a, u32 b, Unk020fc4f4G c);
Unk020fc4f4A *func_ov008_020fc560(Unk020fc4f4A *a);
void func_ov008_020fc588(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c);
void func_ov008_020fc5d8(Unk020a9b4cA *a, u32 b);
void func_ov008_020fc6bc(Unk020fc4f4A *a, u32 b);
u32 func_ov008_020fc790(Unk020fc4f4A *a, u32 b);
Unk020fc4f4A *func_ov008_020fc804(Unk020fc4f4A *a);
Unk020fc4f4A *func_ov008_020fc814(Unk020fc4f4A *a);
void func_ov008_020fc83c(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c);
void func_ov008_020fc868(void *a, s32 b);
void func_ov008_020fc8d8(void *a, u32 b);
void func_ov008_020fc994(s32 a, s32 b, s32 c, u32 d);
void func_ov008_020fca00(u32 a);
void func_ov008_020fca90(s32 a, s32 b, s32 c, s32 d, s32 e);

struct Unk020fc4f4E : Unk020fc4f4A {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fc4f4F : Unk020a9b4cA {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

void *func_ov008_020fcb78(void *a);
