#pragma once

#include "types.h"
#include "main/code_0201c184.h"

struct Unk02003260A;
struct Unk02014c24;
struct Unk02014c24M;
struct Unk0201a5c8;
struct Unk0201b174;
struct Yakumono;
struct Unk020f18b4B;
class Character;

struct Unk0201a654A {
    /* 0x00 */ u8 mUnk_00[32];
    /* 0x20 */ u8 mUnk_20;
    /* 0x21 */ u8 mUnk_21;
    /* 0x22 */ u16 mUnk_22;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u16 mUnk_2a;
    /* 0x2c */ u8 mUnk_2c[32];
    /* 0x4c */ u16 mUnk_4c;
    /* 0x4e */ u16 mUnk_4e;
    /* 0x50 */ u32 mUnk_50;
    /* 0x54 */ u32 mUnk_54;
    /* 0x58 */ u32 mUnk_58;
    /* 0x5c */ u16 mUnk_5c;
    /* 0x5e */ u16 mUnk_5e;
    /* 0x60 */ u32 mUnk_60;
};

struct Unk0201a654B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ Unk0201c184 mUnk_10;
    /* 0x1c */ Unk0201c184 mUnk_1c;
    /* 0x28 */ Unk0201c184 mUnk_28;
    /* 0x34 */ Unk0201c184 mUnk_34;
};

struct Unk0201a654C {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u8 pad_0a[0x2];
    /* 0x0c */ Unk0201c184 mUnk_0c;
    /* 0x18 */ Unk0201c184 mUnk_18;
    /* 0x24 */ Unk0201c184 mUnk_24;
    /* 0x30 */ Unk0201c184 mUnk_30;
};

extern char data_020e5220[];
extern char data_020e5224[];

void func_0201a654(Unk0201a5c8 *a, Unk02014c24 *b);
void func_0201a6cc(Unk0201a5c8 *a, Unk02014c24 *b);
void func_0201a74c(Unk02014c24M *a);
s32 func_0201a764(s64 a);
s32 func_0201a788(s64 a);
s32 func_0201a7b0(s64 a);

typedef struct Unk020f18b4 {
    s32 func_ov002_02106068(s32 b);
    s32 func_ov002_02106090();
    s32 func_ov002_021060d0();
    /* 000 */ s16 mUnk_000;
    /* 002 */ s16 mUnk_002;
    /* 004 */ u32 mUnk_004[1];
    /* 008 */ u8 pad_008[0x7c];
    /* 084 */ u32 mUnk_084[1][32];
    /* 104 */ u8 pad_104[0x30];
    /* 134 */ Unk020f18b4B *mUnk_134;
    /* 138 */ u8 pad_138[0xc];
    /* 144 */ u8 *mUnk_144;
    /* 148 */ u8 pad_148[0x4];
    /* 14c */ void *mUnk_14c;
    /* 150 */ void *mUnk_150;
    /* 154 */ void *mUnk_154;
    /* 158 */ void *mUnk_158;
    /* 15c */ void *mUnk_15c;
} Unk020f18b4;

void func_0201a7d8(Unk020f18b4 *a);
s32 func_0201a8a8(Unk020f18b4 *a, s32 b, s32 c, s32 d);
s32 func_0201a904(Unk020f18b4 *a, s32 b, s32 c, char *d, char *e, char *f);
s32 func_0201a92c(Unk020f18b4 *a, Yakumono *b);
s32 func_0201aa88(Unk020f18b4 *a, Character *b);
s32 func_0201abe4(Unk020f18b4 *a, Character *b);
s32 func_0201ad40(Unk020f18b4 *a, Unk02003260A *b);
s32 func_0201ae9c(Unk020f18b4 *a, s32 b, s32 c, u32 *d, u8 *e);
s32 func_0201af48(Unk020f18b4 *a, s32 b, s32 c, u32 *d);
void func_0201afe4(Unk0201b174 *a, s32 b, s32 c);
s32 func_0201b088(Unk0201b174 *a);
