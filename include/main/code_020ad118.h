#pragma once

#include "types.h"
#include "main/code_020621c0.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

struct Unk020a9b4cA;

struct Unk020ad118B {
    Unk020ad118B() {}
    Unk020ad118B(u8 v) : mUnk_00(v) {}
    /* 00 */ mutable u8 mUnk_00;
};

class UnkStruct_020ad118 {
public:
    UnkStruct_020ad118(const Unk020ad118B &a = 0, const Unk020ad118B &b = Unk020ad118B()) {
        UnkStruct_020b2690 *p = data_020f1864->mUnk_00;
        mUnk_00 = p;
        b.mUnk_00 = 4;
        mUnk_04 = ExchangeFirstByte(&p->mUnk_20, &b.mUnk_00);
        mUnk_05 = ExchangeSecondByte(&p->mUnk_22, &a.mUnk_00);
    }
    ~UnkStruct_020ad118() {
        mUnk_00->mUnk_22 = mUnk_05;
        mUnk_00->mUnk_20 = mUnk_04;
    }

    /* 00 */ UnkStruct_020b2690 *mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
};

struct Com;

class Unk020ad118A : public UnkStruct_020ad118 {
public:
    /* 08 */ Com *mUnk_08[54];
};

void func_020ad118(void *param_1, Unk020a9b4cA *b);
