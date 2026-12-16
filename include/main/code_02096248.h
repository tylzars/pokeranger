#pragma once

#include "types.h"

struct Unk02096248B {
    /* 0x00 */ u8 *mUnk_00;
    /* 0x04 */ u8 *mUnk_04;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
};

struct Unk02096248 {
    Unk02096248();
    ~Unk02096248();
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ u32 *mUnk_04;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mUnk_0f;
    /* 0x10 */ u8 mUnk_10;
    /* 0x11 */ u8 mUnk_11;
    /* 0x12 */ u8 mUnk_12;
    /* 0x13 */ u8 mUnk_13;
    /* 0x14 */ u8 mUnk_14;
    /* 0x15 */ u8 mUnk_15;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u8 mUnk_1a;
    /* 0x1b */ u8 mUnk_1b;
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d[0x3];
    /* 0x20 */ Unk02096248B *mUnk_20;
};

u8 func_02096248(Unk02096248 *a, s32 b);
u8 *func_02096264(Unk02096248 *a, s32 b);
void func_02096278(Unk02096248 *a);
void func_02096468(Unk02096248 *a, Unk02096248B *b);
void func_020965e8(Unk02096248 *a, u8 b, u8 c);
void func_020965f8(Unk02096248 *a, u8 b, u8 c);
void func_02096608(Unk02096248 *a, u8 b, u8 c, u8 d);
