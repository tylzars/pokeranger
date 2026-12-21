#pragma once

#include "types.h"

struct Unk020b63a0C;
struct Unk020f4fb4;

struct Unk0201fb7c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    ~Unk0201fb7c() {}
};

extern Unk020b63a0C data_020f191c;

void func_0201f8d4(void *a);
void func_0201f934(void *a, s32 b);
void func_0201fb7c(void *a, s32 b);
void func_0201ff08(void *a, s32 b);
void func_0201ff24(void *a, s32 b);
void func_0201ff40(void *a, s32 b, s32 c);
void func_0201ff7c(void *a, s32 b);
void func_0201ff94(void *a, s32 b);
void func_0201ffac(void *a);
void func_0201ffbc(void *a);

extern s32 data_020f1914[];
extern Unk020b63a0C data_020f1934;
extern u8 data_020dd314[];
extern u8 data_020dd2f0[];
extern u8 data_020dd354[];
extern u8 data_020dd2ec[];

typedef struct Unk020f194c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ u8 pad_14[0x4];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0xc];
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
} Unk020f194c;

extern Unk020f194c data_020f194c;
extern Unk020f4fb4 *data_020f4fb4;
extern s16 data_020e61b8;
extern s16 data_020e61bc;
extern u8 data_020f1900;
extern u8 data_020f1904;
extern u8 data_020f1908;
