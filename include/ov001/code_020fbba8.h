#pragma once

#include "types.h"
#include "ov001/code_020fa3a0_ov001.h"

struct Unk020fbba8 {
    /* 00 */ u8 mUnk_00[0x7c];
    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
    /* 108 */ Unk020fb59cC mUnk_108;
    /* 11c */ Unk020fb59cC mUnk_11c;
    /* 130 */ Unk020fb59cC mUnk_130;
    /* 144 */ Unk020fb59cC mUnk_144;
    /* 158 */ Unk020fb59cC mUnk_158;
    /* 16c */ u8 mUnk_16c[0x14];
    /* 180 */ Unk020fb59cC mUnk_180;
};

void func_ov001_020fbba8(Unk020fbba8 *a, s32 b);

#include "ov001/code_020fb59c.h"
#include "code_020c1718.h"
#include "code_020c1734.h"

extern s32 data_ov001_020fef08;
extern s32 data_ov001_020fef10;

void func_ov001_020fd128(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e);
void func_ov001_020fcf98(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void func_ov001_020fce5c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h);

struct Unk020fb59cC;
class Unk020fb6ccB;
class UnkStruct_020fb59c;
class UnkStruct_020fb6ccC;

void func_ov001_020fd6c8(s32 a, s16 b, s16 c);
void func_ov001_020fd744(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void func_ov001_020fd84c(UnkStruct_020fb6ccC *a, s32 b, s16 c, s16 d);
void func_ov001_020fda34(UnkStruct_020fb6ccC *a, Unk020fb59cC *b, s32 c, s32 d, s16 e);
void func_ov001_020fdaec(UnkStruct_020fb6ccC *a, u32 b);
void func_ov001_020fdd6c(UnkStruct_020fb59c *a, s32 b);
void func_ov001_020fe050(Unk020fb6ccB *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_ov001_020fe120(Unk020fb6ccB *a, s32 b);
void func_ov001_020fe460(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i);
void func_ov001_020fe5ac(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h);
void func_ov001_020fd240(UnkStruct_020fb6ccC *a, s32 b);

struct Unk020fb59cC;
class Unk020fb6ccB;

extern Unk020fb6ccB *data_ov001_020ff620;

void func_ov001_020fe6b8(Unk020fb59cC *a, s32 b, s32 c, s32 d, s32 e);
void func_ov001_020fe7d4(Unk020fb59cC *a, s32 b, s32 c, s32 d);
Unk020fb59cC *func_ov001_020fe8b8(Unk020fb59cC *a, s32 b, const char *c, s32 d, s32 e, const char *f, s32 g);
Unk020fb59cC *func_ov001_020fea0c(Unk020fb59cC *a, s32 b, const void *c, s32 d, s32 e, const void *f, s32 g);
s16 func_ov001_020feabc(s32 a);
s16 func_ov001_020fead4(s32 a);
