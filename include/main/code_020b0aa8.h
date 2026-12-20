#pragma once

#include "types.h"

struct Unk020b0aa8A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk020b0aa8B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[0x10];
};

extern u8 data_020df4b8[];

void func_020b7f44(void *(*a)(u32), void (*b)(void *));
s32 func_020b7ff0(u8 *a, s32 b, u8 *c, u8 *d);

s32 func_020b0aa8(u8 *a, s32 b, u8 *c);
void func_020b0af4(void *a);
void *func_020b0b00(u32 a);
s32 func_020b0b0c(Unk020b0aa8A *a);
u16 *func_020b0b28(Unk020b0aa8A *a);
const char *func_020b0b3c(Unk020b0aa8A *a, s32 b);
u8 *func_020b0b58(Unk020b0aa8A *a, s32 b);
s32 func_020b0b78(Unk020b0aa8A *a, s32 b);
s32 func_020b0bb0(Unk020b0aa8A *a);
void func_020b0bdc(Unk020b0aa8A *a, u8 *b, s32 c);
