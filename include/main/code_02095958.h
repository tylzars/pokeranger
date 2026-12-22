#pragma once

#include "types.h"

typedef struct Unk02095a88 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ u8 mUnk_04[12];
} Unk02095a88;

u8 *func_02095a88(Unk02095a88 *p, s32 q, s32 r);

struct Unk02095958A {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

struct Unk02095958B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

struct Unk02095958 {
    /* 0000 */ u8 pad_0000[0x1644];
    /* 1644 */ u8 mUnk_1644;
    /* 1645 */ u8 pad_1645[3];
    /* 1648 */ Unk02095958B mUnk_1648[128];
};

void func_02095958(Unk02095958A *a, Unk02095958 *b);
void func_020959b4(Unk02095958A *a);
void func_020959c8(Unk02095958A *a, Unk02095958 *b);
void func_02095a20(Unk02095a88 *a, void *b);
u8 *func_02095a44(Unk02095a88 *a, s32 b, s32 c);

void func_02095ab4(void *a);
u8 *func_02095ab8(u8 *a);
u8 *func_02095ad8(u8 *a);
void func_02095b04(void *a);
