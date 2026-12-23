#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"
#include "main/code_020b20b0.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

struct HitAreaView {
    /* 00 */ Vec3 mPos;
    /* 0c */ Vec3 mVelocity;
    /* 18 */ s32 mExtent;
    /* 1c */ s32 mHoleExtent;
    /* 20 */ s32 mScale;
    /* 24 */ s32 mScaledExtent;
    /* 28 */ s32 mScaledHoleExtent;
    /* 2c */ u8 pad_2c[0x8];
    /* 34 */ EffectControl *mEffect;
    /* 38 */ u8 pad_38[0x8];
    /* 40 */ void (*mHitCallback)(struct Unk02024a4c *, struct Unk020655e0 *);
    /* 44 */ u8 pad_44;
    /* 45 */ u8 mTargetMask;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mKindBits;
};

class EffectControl : public EffectBase {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    EffectControl(EffectMgr *a);
    virtual ~EffectControl();

    /* 2b6 */ u16 mEffectId;
    /* 2b8 */ u16 mLifeTimer;
    /* 2ba */ u16 mHalfLifeFrameCount;
    /* 2bc */ s16 mSpinAngle;
    /* 2be */ u8 pad_2be[0x2];
    /* 2c0 */ Vec3 mVelocity;
    /* 2cc */ s32 mSizeX;
    /* 2d0 */ s32 mSizeY;
    /* 2d4 */ s32 mSizeZ;
    /* 2d8 */ Vec3 mOffset;
    /* 2e4 */ s32 mEndSize;
    /* 2e8 */ s16 mEffectScaleX;
    /* 2ea */ s16 mEffectScaleY;
    /* 2ec */ s16 mEffectScaleZ;
    /* 2ee */ s16 mSpinSpeed;
    /* 2f0 */ u16 mFadeAlpha : 5;
    /* 2f0 */ u16 mFadeDelayTimer : 11;
    /* 2f2 */ u16 mEndAlpha : 5;
    /* 2f2 */ u16 mFadeTimer : 11;
    /* 2f4 */ u16 mAlphaMax : 5;
    /* 2f4 */ u16 mResizeTimer : 11;
    /* 2f6 */ u16 mAnimId : 4;
    /* 2f6 */ u16 mColorAnimId : 6;
    /* 2f6 */ u16 mEmitCount : 6;
    /* 2f8 */ s32 mHitKindBits;
    /* 2fc */ u16 mTrailEffectId;
    /* 2fe */ u16 mEndEffectId;
    /* 300 */ u16 mEndHitEffectId;
    /* 302 */ u16 mTargetMask;
    /* 304 */ s32 mHitAreaSerial;
    /* 308 */ s16 mHitOffsetX;
    /* 30a */ s16 mHitOffsetZ;
    /* 30c */ s32 mHitExtentScale;
    /* 310 */ s32 mHitHoleExtentScale;
    /* 314 */ s32 mStartSize;
    /* 318 */ Vec3 mSteerDirection;
    /* 324 */ s32 mTurnPerFrame;
    /* 328 */ s16 mPlayRate;
    /* 32a */ s16 mPlayRateSum;
    /* 32c */ s32 mPlayingSoundSerial;
    /* 330 */ u16 mEndSoundId;
    /* 332 */ u16 mTintColor;
    /* 334 */ u16 mAliveFrames;
    /* 336 */ u8 mDepthLayer;
    /* 337 */ u8 mUnk_337_0 : 4;
    /* 337 */ u8 mMoveKind : 4;
    /* 338 */ u8 mEmitPattern : 4;
    /* 338 */ u8 mStopAnimAtEnd : 4;
    /* 339 */ u8 mState : 3;
    /* 339 */ u8 mFinishRequested : 3;
    /* 339 */ u8 mSteerMode : 2;
    /* 33a */ u8 mResizeKind : 3;
    /* 33a */ u8 mEndKind : 3;
    /* 33a */ u8 mHitAreaFollowsAnim : 1;
    /* 33a */ u8 mUseShadow : 1;
    /* 33b */ u8 mSpinKind : 3;
    /* 33b */ u8 mHitAreaDisabled : 1;
    /* 33b */ u8 mEndEffectsScaled : 1;
    /* 33b */ u8 mCullPending : 1;
    /* 33b */ u8 mCullDisabled : 1;
    /* 33b */ u8 mUseAnimOffset : 1;
    /* 33c */ u8 mVariant;
    /* 33d */ u8 mPriority;
    /* 33e */ u8 mKeptOnHit;
    /* 33f */ u8 mHitBonus : 7;
    /* 33f */ u8 mUseSoundQueue : 1;
    /* 340 */ s32 mUnk_340;
    /* 344 */ s32 mUnk_344;
    /* 348 */ s32 mUnk_348;
    /* 34c */ s32 mOwner;
    /* 350 */ s32 mOwnerSerial;
    /* 354 */ s32 mSerial;
    /* 358 */ EffectColorAnim *mColorAnim;
    /* 35c */ EffectControl *mPrevEffect;
    /* 360 */ EffectControl *mNextEffect;
    /* 364 */ Unk0206a944 *mMgr;
};

void RemoveEffectFromList(EffectControl *effect, EffectControl **head);
void AddEffectToList(EffectControl *effect, EffectControl **head);
HitAreaView *GetEffectHitArea(EffectControl *effect);
void AimEmitterAtPoint(EffectEmitter *emitter, Vec3 *point);
void GetQuadrantDirection(Vec3 *direction, s32 quadrant);
u8 GetHeadingQuadrant(s32 heading);
s16 GetVectorHeading(Vec3 *vector);
