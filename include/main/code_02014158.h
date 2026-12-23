#pragma once

#include "types.h"
#include "main/code_02002708.h"

class UnkStruct_02007bc4;

struct Unk020147b4A {
    /* 0x00 */ void *mUnk_00;
    /* 0x04 */ void *mUnk_04;
};

BOOL IsFastWalkEnabled();
Unk020147b4A *DestructPlayerData(Unk020147b4A *data);

class PlayerPad : public Control {
public:
    PlayerPad()
        : mMoveX(0), mMoveY(0), mUnk_10(0), mPrevHeldKeys(0), mSteeredByTouch(0), mUnk_19(0), mUnk_1b(0), mUnk_1c(0),
          mCountedKeys(0), mKeyChangeTimer(0), mKeyChangeCount(0), mUnk_28(1), mUnk_29(0), mUnk_2a(0), mUnk_2b(0),
          mUnk_40(0) {}
    inline virtual ~PlayerPad();
    virtual void func_v2(Unk02003260A *a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mMoveX;
    /* 0c */ s32 mMoveY;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mPrevHeldKeys;
    /* 18 */ u8 mSteeredByTouch;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ s32 mCountedKeys;
    /* 24 */ u16 mKeyChangeTimer;
    /* 26 */ u16 mKeyChangeCount;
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

void SteerToFollowPosition(PlayerPad *control, UnkStruct_02007bc4 *follower, s32 partyIndex, s32 order);
