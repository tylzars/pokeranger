#pragma once

#include "types.h"
#include "main/code_02002760.h"

class UnkStruct_02007bc4;

struct Unk020147b4A {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
};

s32 func_020147b0();
Unk020147b4A *func_020147b4(Unk020147b4A *a);

class PlayerPad : public Control {
public:
    PlayerPad()
        : mUnk_08(0), mUnk_0c(0), mUnk_10(0), mUnk_14(0), mUnk_18(0), mUnk_19(0), mUnk_1b(0), mUnk_1c(0), mUnk_20(0),
          mUnk_24(0), mUnk_26(0), mUnk_28(1), mUnk_29(0), mUnk_2a(0), mUnk_2b(0), mUnk_40(0) {}
    inline virtual ~PlayerPad();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ u8 mUnk_28;
    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

void func_0201417c(PlayerPad *a, UnkStruct_02007bc4 *b, s32 c, s32 d);
