#pragma once

#include "types.h"

class Unk0208fc40;
class UnkStruct_0208d59c;

extern void *data_020e91bc[];
extern u8 data_020eb798[];

class UnkStruct_0208da60 {
public:
    UnkStruct_0208da60();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(s32 a, s32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ Unk0208fc40 *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

UnkStruct_0208da60 *func_0208da60(UnkStruct_0208da60 *a);
UnkStruct_0208da60 *func_0208daa8(UnkStruct_0208da60 *a, s32 b);
void func_0208daf4(Unk0208fc40 *a, s32 b, s32 c, s32 d);
void func_0208db1c(Unk0208fc40 *a, s32 b);
void func_0208db28(Unk0208fc40 *a);
u8 func_0208db44(UnkStruct_0208d59c *a, u32 b, s32 c, s32 d);
s32 func_0208dba8(UnkStruct_0208d59c *a, s32 b);
s32 func_0208dbd4(UnkStruct_0208d59c *a, s32 b);
void func_0208dc04(UnkStruct_0208d59c *a, u8 b, u8 c);
void func_0208dc20(UnkStruct_0208d59c *a, s32 b, s32 c);
