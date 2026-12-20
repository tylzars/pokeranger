#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020a9b4c.h"

struct Unk020fa8b0A {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
};

struct Unk020fa8b0B {
    Unk020fa8b0B(s32 a, s32 b, u16 c, u8 d) {
        mUnk_00 = a;
        mUnk_04 = b;
        mUnk_08 = 0;
        mUnk_0c = 0;
        mUnk_10 = 0;
        mUnk_14 = 0;
        mUnk_18 = 0;
        mUnk_1c = 0;
        mUnk_20 = c;
        mUnk_22 = d;
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 mUnk_22;
};

struct Unk020fc4f4G {
    /* 00 */ u8 mUnk_00;
};

struct Unk020fc4f4A {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

struct Unk020fc4f4E : Unk020fc4f4A {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fc4f4F : Unk020a9b4cA {
    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

struct Unk020fc4f4B {
    /* 00 */ Unk020fc4f4A mUnk_00;
    /* 0c */ Unk020fc4f4A mUnk_0c;
    /* 18 */ Unk020fc4f4A mUnk_18;
};

class UnkStruct_020fae88 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fae88();
    virtual ~UnkStruct_020fae88();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();

    /* 34 */ Unk020fa8b0B *mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ void *mUnk_44;
    /* 48 */ Unk020a9b4cA mUnk_48;
    /* 54 */ Unk020fa8b0A *mUnk_54;
    /* 58 */ Unk020fa8b0A *mUnk_58;
};
