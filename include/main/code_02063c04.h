#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02007048.h"
#include "main/code_02063384.h"
#include "main/code_02063924.h"
#include "main/code_020b4f84.h"
#include "main/code_02064420.h"

struct Unk02063c04B {
    /* 00 */ const u8 *mUnk_00;
    /* 04 */ const u8 *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s8 mUnk_10;
    /* 11 */ s8 mUnk_11;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u8 mUnk_14;
    /* 15 */ s8 mUnk_15;
    /* 16 */ s8 mUnk_16;
    /* 17 */ u8 pad_17[1];
    /* 18 */ s32 mUnk_18;
};

extern Unk02063c04B data_020dde0c[];
extern Vec4 data_020dddfc;
extern u8 data_020e81fc[];
extern u8 data_020e7e10[];

class UnkStruct_02063c04 {
public:
    UnkStruct_02063c04(s32 a);
    ~UnkStruct_02063c04();
    void func_02063c64(s32 a);
    void func_02063c70(s32 a, s32 b);
    void func_02063f3c();
    void func_02063fbc();
    s32 func_02064164();
    void func_02064184();
    void func_020641a4();

    /* 000 */ Unk020b4f84 *mUnk_000;
    /* 004 */ void *mUnk_004;
    /* 008 */ u32 mUnk_008;
    /* 00c */ Unk02007048 mUnk_00c;
    /* 2bc */ Unk02007048 mUnk_2bc;
    /* 56c */ UnkStruct_020b4d5c mUnk_56c;
    /* 5b0 */ s32 mUnk_5b0;
    /* 5b4 */ s32 mUnk_5b4;
    /* 5b8 */ s32 mUnk_5b8;
    /* 5bc */ s32 mUnk_5bc;
    /* 5c0 */ Vec3 mUnk_5c0;
    /* 5cc */ u16 mUnk_5cc;
    /* 5ce */ u8 mUnk_5ce;
    /* 5cf */ u8 mUnk_5cf;
    /* 5d0 */ u8 mUnk_5d0;
    /* 5d1 */ u8 mUnk_5d1;
    /* 5d2 */ u8 pad_5d2[2];
    /* 5d4 */ s32 mUnk_5d4;
    /* 5d8 */ UnkStruct_020b7ac8 mUnk_5d8;
};

Unk02063384 *func_02063c04(Unk02063384 *a);
u8 *func_02064400(Unk02064420 *a, u32 b);
