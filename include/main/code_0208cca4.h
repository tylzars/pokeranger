#pragma once

#include "types.h"
#include "main/code_020aee8c.h"
#include "main/code_020b2624.h"
#include "main/code_020b7ac8.h"

struct Unk020295fc;
class Unk0208fc40;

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

extern void *data_020e8c74[];
extern void *data_020e9008[];
extern void *data_020e917c[];
extern void *data_020eb828[];
extern u8 data_020eb778[];
extern u8 data_020eb760[];

// Declared here until the code that defines them is added.
void func_02090068(Unk0208fc40 *a, s32 b);

void func_0208fec8(Unk0208fc40 *a, Unk0208fc40 *b);
void func_0208ff78(Unk0208fc40 *a, u8 b, s32 c, s32 d, s32 e, s32 f, u32 g);
void func_0208ccec(Unk0208ccecB *a);

struct Unk0208cca4A {
    /* 00 */ u8 pad_00[0x32];
    /* 32 */ u8 mUnk_32;
    /* 33 */ u8 mUnk_33;
    /* 34 */ u8 pad_34[0x4];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

void func_0208cca4(void *a, int b, int c, int d, int e);

class UnkStruct_0208d038 {
public:
    UnkStruct_0208d038();
    virtual ~UnkStruct_0208d038();
    virtual void func_v2();

    /* 04 */ UnkStruct_020636ac mUnk_04;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 *mUnk_40;
    /* 44 */ Unk020295fc *mUnk_44[7];
    /* 60 */ signed char mUnk_60;
    /* 61 */ u8 mUnk_61;
    /* 62 */ s16 mUnk_62;
    /* 64 */ s16 mUnk_64;
};

void func_0208cd18(UnkStruct_0208d038 *a);
void func_0208cd44(UnkStruct_0208d038 *a);
void func_0208cd80(UnkStruct_0208d038 *a, s32 b);
void func_0208ce24(UnkStruct_0208d038 *a);
void func_0208cf98(UnkStruct_0208d038 *a, s32 b);

class UnkStruct_020eb828 {
public:
    UnkStruct_020eb828(s32 a) : mUnk_04() {
        mUnk_14 = 0;
        mUnk_15 = 0;
        mUnk_16 = a;
        mUnk_17 = 0;
        mUnk_18 = 0;
        mUnk_19 = 0;
        mUnk_1a = 0;
        mUnk_1b = 0;
    }

    virtual void func_v0() = 0;
    virtual void func_v1(s32 a) = 0;
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3() = 0;
    virtual s32 func_v4(s32 a, s32 b) = 0;
    virtual s32 func_v5(u32 a, u32 b) = 0;

    /* 04 */ UnkStruct_020b7ac8 mUnk_04;
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
};

class UnkStruct_0208d59c : public UnkStruct_020eb828 {
public:
    UnkStruct_0208d59c(s32 a);
    ~UnkStruct_0208d59c();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ Unk020295fc *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};
