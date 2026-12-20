#pragma once

#include "types.h"
#include "main/code_02091280.h"

struct Unk020f4724;
struct Unk020f4734;

extern u8 data_020ead08[];
extern u8 data_020ead1c[];
extern u8 data_020ead2c[];
extern u8 data_020ead48[];
extern u8 data_020ead60[];

void func_020701e4(Unk020f4724 *a);
void func_02070208(Unk020f4724 *a, s32 b, s32 c);
void func_02070318(Unk020f4724 *a, s32 b);
void func_02070418(Unk020f4724 *a, s32 b, const u8 *c, s32 d);
void func_02070578(Unk020f4724 *a, s32 b, s32 c);
void func_020706f4(Unk020f4724 *a);
void func_02070700(Unk020f4724 *a, s32 b, s32 c);
void func_02070750(Unk020f4724 *a);
void func_02070788(Unk020f4724 *a);
void func_02070798(Unk020f4724 *a, s32 b);
void func_020707c8(Unk020f4724 *a);

typedef struct Unk020f4734B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void **mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ void *mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk020f4734C mUnk_20[4];
} Unk020f4734B;

extern Unk020f4734 *data_020f4734;
