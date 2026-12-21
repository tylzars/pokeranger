#pragma once

#include "types.h"

struct Unk02092d04E;
struct Unk020fb90c;

struct Unk020ff9c8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020ffd24A {
    /* 00 */ s32 mUnk_00[3];
};

void func_ov002_020ff9c8(Unk020fb90c *a);
void func_ov002_020ffb50(Unk020fb90c *a, s32 b);
s32 func_ov002_020ffbe8(Unk020fb90c *a);
void func_ov002_020ffd24(Unk020fb90c *a, Unk02092d04E *b, u8 c);
void func_ov002_020ffe4c(Unk020fb90c *a, Vec3 *b, void *c, u8 d);
s32 func_ov002_020fff98(Unk020fb90c *a);
s32 func_ov002_020fffac(Unk020fb90c *a);
s32 func_ov002_0210004c(Unk020fb90c *a);
s32 func_ov002_02100084(Unk020fb90c *a);
s32 func_ov002_0210009c(Unk020fb90c *a);
void func_ov002_021000ac(Unk020fb90c *a);
void func_ov002_021000f0(Unk020fb90c *a);
void func_ov002_02100110(Unk020fb90c *a);
