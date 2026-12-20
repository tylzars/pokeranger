#pragma once

#include "types.h"
#include "main/code_0208cca4.h"

class Unk0208fc40;
class UnkStruct_020eb828;

extern void *data_020e91bc[];
extern u8 data_020eb798[];

class UnkStruct_0208da60 : public UnkStruct_020eb828 {
public:
    UnkStruct_0208da60(s32 a);
    ~UnkStruct_0208da60();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ Unk0208fc40 *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

void func_0208daf4(Unk0208fc40 *a, s32 b, s32 c, s32 d);
void func_0208db1c(Unk0208fc40 *a, s32 b);
void func_0208db28(Unk0208fc40 *a);
u8 func_0208db44(UnkStruct_020eb828 *a, u32 b, s32 c, s32 d);
s32 func_0208dba8(UnkStruct_020eb828 *a, s32 b);
s32 func_0208dbd4(UnkStruct_020eb828 *a, s32 b);
void func_0208dc04(UnkStruct_020eb828 *a, u8 b, u8 c);
void func_0208dc20(UnkStruct_020eb828 *a, s32 b, s32 c);
