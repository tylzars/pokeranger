#pragma once

#include "types.h"
#include "main/code_020295fc.h"

class UnkStruct_0208fffc : public Unk020295fc {
public:
    UnkStruct_0208fffc(u16 a);

    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ u16 mUnk_5c;
    /* 5e */ u16 mUnk_5e;
    /* 60 */ u8 mUnk_60[0xb];
};

class UnkStruct_0208fbf8 {
public:
    UnkStruct_0208fbf8() : mUnk_0c24(0) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mUnk_0c9c = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = 0;
    }
    UnkStruct_0208fbf8(u16 a) : mUnk_0c24(a) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mUnk_0c9c = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = a;
    }
    ~UnkStruct_0208fbf8();
    void func_0208fb60();

    /* 000 */ u8 mUnk_00[0xc24];
    /* c24 */ UnkStruct_0208fffc mUnk_0c24;
    /* c90 */ Unk020295fc *mUnk_0c90;
    /* c94 */ Unk020295fc *mUnk_0c94;
    /* c98 */ s32 mUnk_0c98;
    /* c9c */ u8 mUnk_0c9c;
    /* ca0 */ s32 mUnk_0ca0;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ s16 mUnk_0ca8;
    /* caa */ s16 mUnk_0caa;
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ s16 mUnk_0cb8;
    /* cba */ s16 mUnk_0cba;
    /* cbc */ s16 mUnk_0cbc;
    /* cbe */ s16 mUnk_0cbe;
    /* cc0 */ u8 mUnk_0cc0;
    /* cc1 */ u8 mUnk_0cc1;
    /* cc4 */ s32 mUnk_0cc4;
};
