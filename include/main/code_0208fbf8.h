#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_020b20e8.h"

class UnkStruct_0208fffc : public Unk020295fc {
public:
    UnkStruct_0208fffc(u16 a);

    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ u16 mUnk_5c;
    /* 5e */ u16 mUnk_5e;
    /* 60 */ signed char mUnk_60[0xb];
};

struct Unk0208fbf8D {
    /* 0x00 */ void *mUnk_00;
};

struct Unk0208fbf8C {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk0208fbf8B {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ Unk0208fbf8C *mUnk_08;
    /* 0x0c */ Unk0208fbf8D *mUnk_0c;
};

class UnkStruct_0208fbf8 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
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
    void func_0208f8c8(s32 a, s32 b, s32 c, u8 d, u8 e);

    /* 000 */ Unk0208fbf8B *mUnk_0000;
    /* 004 */ u8 mUnk_0004[0xc00];
    /* c04 */ u16 mUnk_0c04[16];
    /* c24 */ UnkStruct_0208fffc mUnk_0c24;
    /* c90 */ Unk020295fc *mUnk_0c90;
    /* c94 */ Unk020295fc *mUnk_0c94;
    /* c98 */ s32 mUnk_0c98;
    /* c9c */ u8 mUnk_0c9c;
    /* ca0 */ s32 mUnk_0ca0;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ u16 mUnk_0ca8;
    /* caa */ u16 mUnk_0caa;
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
