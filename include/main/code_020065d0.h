#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_020027b8.h"
#include "main/code_02002760.h"
#include "main/code_02002970.h"

struct Unk02003260A;
struct Unk020067acC;
class UnkStruct_0200568c;

struct Unk020065d0C {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
};

struct Unk020065d0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
};

struct Unk020065d0A {
    /* 00 */ Unk020065d0C *mUnk_00;
    /* 04 */ Unk020065d0B *mUnk_04;
};

void func_02006c08(UnkStruct_0200568c *a);

class UnkStruct_020067ac : public UnkStruct_02002760 {
public:
    UnkStruct_020067ac();
    virtual ~UnkStruct_020067ac();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b, s32 c);
    virtual s32 func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);
    void func_0200673c(Unk02003260A *a);
    UnkStruct_020067ac(s32 a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mUnk_00 = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }
    UnkStruct_020067ac(Unk020067acB *a, s32 b)
        : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_18(*a), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mUnk_00 = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk020067acB mUnk_18;
    /* 24 */ UnkStruct_02002970 mUnk_24;
    /* 44 */ s32 mUnk_44;
    /* 48 */ Unk02003260G mUnk_48;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 mUnk_53;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};
