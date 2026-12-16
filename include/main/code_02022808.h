#pragma once

#include "types.h"

struct Unk02022808D {
    /* 0x0 */ s32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
    /* 0x8 */ s32 mUnk_08;
    /* 0xc */ s32 mUnk_0c;
};

struct Unk02022808B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ Unk02022808D mUnk_04;
    /* 0x14 */ s32 mUnk_14;
};

struct Unk02022808C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
};

struct Unk02022808 {
    /* 0x0000 */ u8 pad_0000[0x400];
    /* 0x0400 */ Unk02022808B mUnk_0400[128];
    /* 0x1000 */ s32 mUnk_1000;
    /* 0x1004 */ u8 pad_1004[4];
    /* 0x1008 */ s32 mUnk_1008;
    /* 0x100c */ u8 pad_100c[8];
    /* 0x1014 */ Unk02022808B mUnk_1014[5][128];
    /* 0x4c14 */ Unk02022808C mUnk_4c14[5];
    /* 0x4c78 */ s32 mUnk_4c78;
    /* 0x4c7c */ s32 mUnk_4c7c;
};

// Declared here until the code that defines them is added.
extern "C" {
s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j);
void func_01ff9f88(Unk02022808 *a, Unk02022808B *b, s32 c, s32 d);
void func_02026570(Unk02022808 *a);
void func_020232e0(Unk02022808 *a, s32 b, s32 c, s32 d);
s32 func_02021460(Unk02022808 *a, Unk02022808B *b, s32 c);
void func_02020788(Unk02022808 *a);
}

void func_02022808(Unk02022808 *a);
