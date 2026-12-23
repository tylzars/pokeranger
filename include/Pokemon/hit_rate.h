#pragma once

#include "types.h"

// mStartStateKind: the state a Pokemon of kind 2 starts in.
#define POKEMON_START_MOVE 1
#define POKEMON_START_REST 2
#define POKEMON_START_SPECIES 3
// mFgmKind: which flying ball sound plays.
#define FLYING_SOUND_NORMAL 0
#define FLYING_SOUND_HEAVY 1
#define FLYING_SOUND_LIGHT 2
// mStreamSoundMode: from 1 the attack plays a stream sound, at 2 on every repeat too.
#define ATTACK_SOUND_STREAM 1
#define ATTACK_SOUND_STREAM_EVERY_REPEAT 2
struct PokemonHitRates {
    /* 0x00 */ u8 mHitType2Rate;
    /* 0x01 */ u8 mHitType4Rate;
    /* 0x02 */ u8 mHitType7Rate;
    /* 0x03 */ u8 mHitType9Rate;
    /* 0x04 */ u8 mHitType10Rate;
    /* 0x05 */ u8 mHitType11Rate;
    /* 0x06 */ u8 mHitType12Rate;
    /* 0x07 */ u8 mHitType13Rate;
    /* 0x08 */ u8 mCondition2TimeRate;
    /* 0x09 */ u8 mCondition4TimeRate;
    /* 0x0a */ u8 pad_0a;
    /* 0x0b */ u8 mHitType5Rate;
    /* 0x0c */ u8 mHitType3Rate;
    /* 0x0d */ u8 mHitType6Rate;
    /* 0x0e */ u8 mHitType1Rate;
    /* 0x0f */ u8 mHitType14Rate;
    /* 0x10 */ u8 mHitType17Rate;
    /* 0x11 */ u8 mHitType18Rate;
};

struct PokemonDrawParams {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ u8 mShadowSize;
    /* 0x03 */ u8 pad_03;
    /* 0x04 */ signed char mShadowOffsetX;
    /* 0x05 */ signed char mShadowOffsetZ;
    /* 0x06 */ u8 mRingRadius;
    /* 0x07 */ signed char mRingHeight;
    /* 0x08 */ u8 pad_08;
    /* 0x09 */ u8 mAfterimageSpacing;
    /* 0x0a */ u16 mWobbleAngle;
};

struct FacingPointOffset {
    /* 0x0 */ signed char mX;
    /* 0x1 */ signed char mY;
    /* 0x2 */ signed char mZ;
};

struct PokemonAttackParams {
    /* 0x00 */ u16 mEffectId;
    /* 0x02 */ u16 mEffectDelayFrameCount;
    /* 0x04 */ u8 mEffectCountBase;
    /* 0x05 */ u8 mEffectCountRange;
    /* 0x06 */ u8 mStreamSoundMode;
    /* 0x07 */ u8 mAttackStrength;
    /* 0x08 */ u8 mShakePatternId;
    /* 0x09 */ u8 mRepeatCount;
    /* 0x0a */ u16 mEffectSpeed;
    /* 0x0c */ FacingPointOffset mFacingPointOffsets[2];
};

struct PokemonFieldParams {
    /* 0x00 */ u16 mSightAction;
    /* 0x02 */ s16 mSightActionTime;
    /* 0x04 */ u8 mIdleAction;
    /* 0x05 */ u8 mIdleActionChance;
    /* 0x06 */ s16 mIdleActionValue;
    /* 0x08 */ u8 mWazaKind;
    /* 0x09 */ u8 mWazaLevel;
    /* 0x0a */ u16 mWalkSpeed;
    /* 0x0c */ u16 mRunSpeed;
    /* 0x0e */ u16 mRestTimeBase;
    /* 0x10 */ u16 mRestTimeRange;
    /* 0x12 */ u16 mMoveDistanceMin;
    /* 0x14 */ u16 mMoveDistanceMax;
    /* 0x16 */ u16 mHomeAreaExtent;
    /* 0x18 */ u8 mNearDistance;
    /* 0x19 */ u8 mFarDistance;
    /* 0x1a */ u8 mSightDegrees;
    /* 0x1b */ u8 mHeightBase;
    /* 0x1c */ u8 mHeightRange;
    /* 0x1d */ u8 mHeightChangeChance;
    /* 0x1e */ u8 mRandomTargetChance;
    /* 0x1f */ u8 mAttackClearsHitKind;
};

// PokemonCaptureParams::mRecordAnimKind values; any other gives the stand animation
#define POKEMON_RECORD_ANIM_WALK 1
#define POKEMON_RECORD_ANIM_ATTACK1 2
#define POKEMON_RECORD_ANIM_ABILITY 3
#define POKEMON_RECORD_ANIM_HOVER 4
#define POKEMON_RECORD_ANIM_FLY 5
struct PokemonCaptureParams {
    /* 0x00 */ u16 mSightAction;
    /* 0x02 */ s16 mSightActionTime;
    /* 0x04 */ u8 mIdleAction;
    /* 0x05 */ u8 mIdleActionChance;
    /* 0x06 */ s16 mIdleActionValue;
    /* 0x08 */ u16 mCaptureAction;
    /* 0x0a */ s16 mCaptureActionTime;
    /* 0x0c */ u8 mLineType;
    /* 0x0d */ u8 mLineTypeValue;
    /* 0x0e */ u8 mLineTypeExtraValue;
    /* 0x0f */ u8 mWanderAreaKind;
    /* 0x10 */ u8 mFgmKind;
    /* 0x11 */ u8 mTimeLimitSeconds;
    /* 0x12 */ u16 mWalkSpeed;
    /* 0x14 */ u16 mRunSpeed;
    /* 0x16 */ u16 mRestTimeBase;
    /* 0x18 */ u16 mRestTimeRange;
    /* 0x1a */ u16 mMoveDistanceMin;
    /* 0x1c */ u16 mMoveDistanceMax;
    /* 0x1e */ u8 mFarDistance;
    /* 0x1f */ u8 mSightDegrees;
    /* 0x20 */ u8 mHeightBase;
    /* 0x21 */ u8 mHeightRange;
    /* 0x22 */ u8 mHeightChangeChance;
    /* 0x23 */ u8 mRandomTargetChance[0x2];
    /* 0x25 */ u8 mRecordAnimKind;
    /* 0x26 */ u8 mStartStateKind;
    /* 0x27 */ u8 mPreferredLineEnd;
};

struct PokemonFollowerParams {
    /* 0x00 */ u16 mWalkSpeed;
    /* 0x02 */ u16 mRunSpeed;
    /* 0x04 */ u16 mRestTimeBase;
    /* 0x06 */ u16 mRestTimeRange;
    /* 0x08 */ u16 mMoveDistanceMin;
    /* 0x0a */ u16 mMoveDistanceMax;
    /* 0x0c */ u16 mHomeAreaExtent;
    /* 0x0e */ u8 mFarDistance;
    /* 0x0f */ u8 mHeightBase;
    /* 0x10 */ u8 mHeightRange;
    /* 0x11 */ u8 mHeightChangeChance;
};

struct PokemonRecord {
    /* 0x00 */ u8 pad_00;
    /* 0x01 */ u8 mMoveKind;
    /* 0x02 */ u8 mTypeIndex;
    /* 0x03 */ u8 mGroupSpacing;
    /* 0x04 */ u8 mBodyRadius;
    /* 0x05 */ signed char mBodyOffsetX;
    /* 0x06 */ signed char mBodyOffsetY;
    /* 0x07 */ signed char mBodyOffsetZ;
    /* 0x08 */ u8 mSize;
    /* 0x09 */ s8 mTouchOffsetX;
    /* 0x0a */ s8 mTouchOffsetY;
    /* 0x0b */ s8 mTouchOffsetZ;
    /* 0x0c */ s16 mJumpVelocity;
    /* 0x0e */ s16 mFallAccelFactor;
    /* 0x10 */ u16 mTurnSpeed;
    /* 0x12 */ u8 mTurnsFirst;
    /* 0x13 */ u8 mClipsAtTerrainHeight;
    /* 0x14 */ u16 mYakumonoId;
    /* 0x16 */ u16 mLandingRetargetTime;
    /* 0x18 */ u16 mNoActionTime;
    /* 0x1a */ u16 mBaseExperience;
    /* 0x1c */ u16 mSurplusExperience;
    /* 0x1e */ u8 mSurplusExperienceRow;
    /* 0x1f */ u8 mCaptureCountNeeded;
    /* 0x20 */ u8 pad_20[0x2];
    /* 0x22 */ u16 mSpeciesNo;
    /* 0x24 */ PokemonDrawParams *mDrawParams;
    /* 0x28 */ PokemonAttackParams *mAttackParams;
    /* 0x2c */ PokemonFieldParams *mFieldParams;
    /* 0x30 */ PokemonCaptureParams *mCaptureParams;
    /* 0x34 */ PokemonFollowerParams *mFollowerParams;
    /* 0x38 */ PokemonHitRates *mHitRates;
};
