#pragma once

#include "types.h"
#include "main/code_0209b1a4.h"
#include "main/code_020588cc.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"

class UnkStruct_020e71a0 : public UnkStruct_020b7ac8 {
public:
    UnkStruct_020e71a0() {
        mUnk_10 = 0;
        mUnk_14 = 0;
        mUnk_18 = 0;
        mUnk_1c = 127;
    }
    virtual ~UnkStruct_020e71a0() {
        func_020588cc((Unk02058848B *) this);
    }

    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk0209b244C : public Unk02003260G {
    Unk0209b244C() {
        mUnk_00 = 0;
    }
};

struct Unk0209b244B {
    Unk0209b244B(Unk0209b1a4 *a, s32 b)
        : mUnk_00(0), mUnk_04(0), mUnk_08(a), mUnk_15c(b), mUnk_160(0), mUnk_164(0), mUnk_168(0), mUnk_16c(0) {
        mUnk_198 = 0;
        mUnk_19c = 0;
        mUnk_190 = 0;
        mUnk_194 = 0xff;
    }

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 000 */ Unk0209b244B *mUnk_00;
    /* 004 */ Unk0209b244B *mUnk_04;
    /* 008 */ Unk0209b1a4 *mUnk_08;
    /* 00c */ u32 mUnk_0c;
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ u32 *mUnk_14;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u32 *mUnk_1c;
    /* 020 */ u32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ u8 pad_034[0x108];
    /* 13c */ s32 mUnk_13c;
    /* 140 */ u8 pad_140[0x10];
    /* 150 */ s32 mUnk_150;
    /* 154 */ Unk0209b244C mUnk_154;
    /* 15c */ s32 mUnk_15c;
    /* 160 */ s32 mUnk_160;
    /* 164 */ s32 mUnk_164;
    /* 168 */ s32 mUnk_168;
    /* 16c */ s32 mUnk_16c;
    /* 170 */ UnkStruct_020e71a0 mUnk_170;
    /* 190 */ s32 mUnk_190;
    /* 194 */ u8 mUnk_194;
    /* 195 */ u8 pad_195[0x3];
    /* 198 */ s32 mUnk_198;
    /* 19c */ s32 mUnk_19c;
};

void func_0209b244(Unk0209b1a4 *a, Unk0209b244B *b, s32 c);
