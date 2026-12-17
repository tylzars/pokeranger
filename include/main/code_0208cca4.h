#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020295fc.h"
#include "main/code_0208fc40.h"
#include "main/code_02063534.h"
#include "main/code_020b2760.h"
#include "main/code_020b2624.h"

struct Unk0208ccecB {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d;
    /* 1e */ u8 mUnk_1e;
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
};

class Unk0208cca4C : public UnkStruct_020b2760 {
public:
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
};

extern void *data_020e8c74[];
extern void *data_020e9008[];
extern void *data_020e917c[];
extern void *data_020eb828[];
extern u8 data_020eb778[];
extern u8 data_020eb760[];

// Declared here until the code that defines them is added.
void func_02090068(Unk0208fc40 *a, s32 b);
void func_0208fec8(Unk0208fc40 *a, Unk0208fc40 *b);
void func_0208db1c(Unk0208fc40 *a, s32 b);
void func_0208daf4(Unk0208fc40 *a, s32 b, s32 c, s32 d);
s32 func_0208db44(UnkStruct_0208d59c *a, u32 b, s32 c, s32 d);

void func_0208ccec(Unk0208ccecB *a);
void func_0208cd18(UnkStruct_0208d038 *a);
void func_0208cd44(UnkStruct_0208d038 *a);
void func_0208cd80(UnkStruct_0208d038 *a, s32 b);
void func_0208ce24(UnkStruct_0208d038 *a);
void func_0208cf98(UnkStruct_0208d038 *a, s32 b);
UnkStruct_0208d038 *func_0208d0f8(UnkStruct_0208d038 *a);
UnkStruct_0208d59c *func_0208d59c(UnkStruct_0208d59c *a);
UnkStruct_0208d59c *func_0208d5e4(UnkStruct_0208d59c *a, s32 b);
s32 func_0208d630(UnkStruct_0208d59c *a, u32 b, u32 c);
