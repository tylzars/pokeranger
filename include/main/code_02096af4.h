#pragma once

#include "types.h"
#include "main/code_020b0a74.h"
#include "main/code_0207208c.h"
#include "main/code_02029284.h"
#include "main/code_02097160.h"
#include "main/code_020b7ac8.h"

struct Unk020b5214B;

class UnkStruct_02096c74 : public UnkStruct_02029434 {
public:
    UnkStruct_02096c74();
    virtual ~UnkStruct_02096c74();
    virtual void vfunc_08();
    virtual void vfunc_10();

    /* 50 */ s32 mUnk_50;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 pad_55[0x3];
    /* 58 */ Vec3 mUnk_58;
    /* 64 */ Vec3 mUnk_64;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
};

class UnkStruct_02096674 {
public:
    UnkStruct_02096674();
    ~UnkStruct_02096674();

    /* 0000 */ UnkStruct_020979b0 *mUnk_0000;
    /* 0004 */ u8 pad_0004[0x2000];
    /* 2004 */ u16 mUnk_2004[0x1fe];
    /* 2400 */ u8 pad_2400[0x4];
    /* 2404 */ s32 mUnk_2404;
    /* 2408 */ s32 mUnk_2408;
    /* 240c */ u16 mUnk_240c;
    /* 240e */ u16 mUnk_240e;
    /* 2410 */ u16 mUnk_2410;
    /* 2412 */ u8 pad_2412[0xe];
    /* 2420 */ u8 mUnk_2420;
    /* 2421 */ u8 mUnk_2421;
    /* 2422 */ u8 mUnk_2422;
    /* 2423 */ u8 mUnk_2423;
    /* 2424 */ s32 mUnk_2424;
    /* 2428 */ u8 mUnk_2428;
    /* 2429 */ u8 mUnk_2429;
    /* 242a */ u8 pad_242a[0x2];
    /* 242c */ s32 mUnk_242c;
    /* 2430 */ UnkStruct_020b7ac8 mUnk_2430;
    /* 2440 */ UnkStruct_02096c74 mUnk_2440;
};

class UnkStruct_02096d18 : public UnkStruct_020b0a74 {
public:
    UnkStruct_02096d18();
    ~UnkStruct_02096d18();

    /* 074 */ u8 pad_074[0x4b0];
    /* 524 */ Unk020f4fd0 mUnk_524;
    /* 528 */ u8 mUnk_528;
    /* 529 */ u8 pad_529[0x3];
    /* 52c */ UnkStruct_020979b0 mUnk_52c;
    /* f98 */ s32 mUnk_f98;
    /* f9c */ u8 mUnk_f9c[0x120];
    /* 10bc */ Unk020b5214B **mUnk_10bc;
    /* 10c0 */ u8 pad_10c0[0x4];
    /* 10c4 */ s32 mUnk_10c4;
    /* 10c8 */ u8 mUnk_10c8[0x20];
    /* 10e8 */ u8 mUnk_10e8[0x20];
    /* 1108 */ Unk020b5214B **mUnk_1108;
    /* 110c */ u8 pad_110c[0x4];
    /* 1110 */ UnkStruct_020979b0 *mUnk_1110;
    /* 1114 */ s32 mUnk_1114;
    /* 1118 */ UnkStruct_02096674 mUnk_1118;
    /* 35e0 */ UnkStruct_020972e8 *mUnk_35e0;
};

void func_02096ba8(UnkStruct_02096c74 *a);
u8 func_02096c58(UnkStruct_02096c74 *a);
void func_02096c60(UnkStruct_02096c74 *a);
void func_02096d18(UnkStruct_02096d18 *a);
void func_02096d34(UnkStruct_02096d18 *a, s32 b, s32 c);
void func_02096d84(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096dbc(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096df4(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b);
void func_02096e24(UnkStruct_02096d18 *a);
void func_02096e40(UnkStruct_02096d18 *a);
void func_02096ec8(UnkStruct_02096d18 *a);

extern u8 data_020ec05c[];
extern u8 data_020ec074[];
