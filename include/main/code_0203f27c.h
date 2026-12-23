#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct Unk0203f27cC {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u8 pad_0a;
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mUnk_0f;
    /* 0x10 */ u8 mUnk_10;
    /* 0x11 */ u8 mUnk_11;
};

struct Unk0203f27cD {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 pad_03;
    /* 0x04 */ signed char mUnk_04;
    /* 0x05 */ signed char mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ signed char mUnk_07;
    /* 0x08 */ u8 pad_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u16 mUnk_0a;
};

struct Unk0203f27cI {
    /* 0x0 */ signed char mUnk_00;
    /* 0x1 */ signed char mUnk_01;
    /* 0x2 */ signed char mUnk_02;
};

struct Unk0203f27cE {
    /* 0x00 */ u16 mEffectId;
    /* 0x02 */ u16 mEffectDelayFrameCount;
    /* 0x04 */ u8 mEffectCountBase;
    /* 0x05 */ u8 mEffectCountRange;
    /* 0x06 */ u8 mSoundMode;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 mShakeLevel;
    /* 0x09 */ u8 mRepeatCount;
    /* 0x0a */ u16 mEffectSpeed;
    /* 0x0c */ Unk0203f27cI mUnk_0c[2];
};

struct Unk02042c50A {
    /* 0x00 */ u16 mSightAction;
    /* 0x02 */ s16 mSightActionTime;
    /* 0x04 */ u8 mIdleAction;
    /* 0x05 */ u8 mIdleActionChance;
    /* 0x06 */ s16 mIdleActionValue;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
    /* 0x0a */ u16 mWalkSpeed;
    /* 0x0c */ u16 mRunSpeed;
    /* 0x0e */ u16 mRestTimeBase;
    /* 0x10 */ u16 mRestTimeRange;
    /* 0x12 */ u16 mMoveDistanceMin;
    /* 0x14 */ u16 mMoveDistanceMax;
    /* 0x16 */ u16 mHomeAreaExtent;
    /* 0x18 */ u8 mUnk_18;
    /* 0x19 */ u8 mUnk_19;
    /* 0x1a */ u8 mSightDegrees;
    /* 0x1b */ u8 mHeightBase;
    /* 0x1c */ u8 mHeightRange;
    /* 0x1d */ u8 mHeightChangeChance;
    /* 0x1e */ u8 mRandomTargetChance;
    /* 0x1f */ u8 mUnk_1f;
};

struct Unk02042c50B {
    /* 0x00 */ u16 mSightAction;
    /* 0x02 */ s16 mSightActionTime;
    /* 0x04 */ u8 mIdleAction;
    /* 0x05 */ u8 mIdleActionChance;
    /* 0x06 */ s16 mIdleActionValue;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ u8 pad_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mUnk_0f;
    /* 0x10 */ u8 mFgmKind;
    /* 0x11 */ u8 mTimeLimit;
    /* 0x12 */ u16 mWalkSpeed;
    /* 0x14 */ u16 mRunSpeed;
    /* 0x16 */ u16 mRestTimeBase;
    /* 0x18 */ u16 mRestTimeRange;
    /* 0x1a */ u16 mMoveDistanceMin;
    /* 0x1c */ u16 mMoveDistanceMax;
    /* 0x1e */ u8 mUnk_1e;
    /* 0x1f */ u8 mSightDegrees;
    /* 0x20 */ u8 mHeightBase;
    /* 0x21 */ u8 mHeightRange;
    /* 0x22 */ u8 mHeightChangeChance;
    /* 0x23 */ u8 mRandomTargetChance[0x2];
    /* 0x25 */ u8 mUnk_25;
    /* 0x26 */ u8 mUnk_26;
    /* 0x27 */ u8 mUnk_27;
};

struct Unk02042c50C {
    /* 0x00 */ u16 mWalkSpeed;
    /* 0x02 */ u16 mRunSpeed;
    /* 0x04 */ u16 mRestTimeBase;
    /* 0x06 */ u16 mRestTimeRange;
    /* 0x08 */ u16 mMoveDistanceMin;
    /* 0x0a */ u16 mMoveDistanceMax;
    /* 0x0c */ u16 mHomeAreaExtent;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mHeightBase;
    /* 0x10 */ u8 mHeightRange;
    /* 0x11 */ u8 mHeightChangeChance;
};

struct Unk0203f27cB {
    /* 0x00 */ u8 pad_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mGroupSpacing;
    /* 0x04 */ u8 mBodyRadius;
    /* 0x05 */ signed char mUnk_05;
    /* 0x06 */ signed char mUnk_06;
    /* 0x07 */ signed char mUnk_07;
    /* 0x08 */ u8 mSize;
    /* 0x09 */ s8 mUnk_09;
    /* 0x0a */ s8 mUnk_0a;
    /* 0x0b */ s8 mUnk_0b;
    /* 0x0c */ s16 mJumpVelocity;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ u16 mTurnSpeed;
    /* 0x12 */ u8 mTurnsFirst;
    /* 0x13 */ u8 mUnk_13;
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u16 mUnk_16;
    /* 0x18 */ u16 mNoActionTime;
    /* 0x1a */ u16 mBaseExperience;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u8 mUnk_1e;
    /* 0x1f */ u8 mUnk_1f;
    /* 0x20 */ u8 pad_20[0x2];
    /* 0x22 */ u16 mUnk_22;
    /* 0x24 */ Unk0203f27cD *mUnk_24;
    /* 0x28 */ Unk0203f27cE *mUnk_28;
    /* 0x2c */ Unk02042c50A *mUnk_2c;
    /* 0x30 */ Unk02042c50B *mUnk_30;
    /* 0x34 */ Unk02042c50C *mUnk_34;
    /* 0x38 */ Unk0203f27cC *mUnk_38;
};
