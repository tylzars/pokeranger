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
    EffectControl(Unk020519ccH *a);
    virtual ~EffectControl();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u16 mUnk_2ba;
    /* 2bc */ s16 mUnk_2bc;
    /* 2be */ u8 pad_2be[0x2];
    /* 2c0 */ Vec3 mUnk_2c0;
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ Vec3 mUnk_2d8;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s16 mUnk_2e8;
    /* 2ea */ s16 mUnk_2ea;
    /* 2ec */ s16 mUnk_2ec;
    /* 2ee */ s16 mUnk_2ee;
    /* 2f0 */ u16 mUnk_2f0_0 : 5;
    /* 2f0 */ u16 mUnk_2f0_5 : 11;
    /* 2f2 */ u16 mUnk_2f2_0 : 5;
    /* 2f2 */ u16 mUnk_2f2_5 : 11;
    /* 2f4 */ u16 mUnk_2f4_0 : 5;
    /* 2f4 */ u16 mUnk_2f4_5 : 11;
    /* 2f6 */ u16 mAnimId : 4;
    /* 2f6 */ u16 mUnk_2f6_4 : 6;
    /* 2f6 */ u16 mEmitCount : 6;
    /* 2f8 */ s32 mHitKindBits;
    /* 2fc */ u16 mUnk_2fc;
    /* 2fe */ u16 mUnk_2fe;
    /* 300 */ u16 mUnk_300;
    /* 302 */ u16 mUnk_302;
    /* 304 */ s32 mUnk_304;
    /* 308 */ s16 mUnk_308;
    /* 30a */ s16 mUnk_30a;
    /* 30c */ s32 mUnk_30c;
    /* 310 */ s32 mUnk_310;
    /* 314 */ s32 mUnk_314;
    /* 318 */ Vec3 mUnk_318;
    /* 324 */ s32 mUnk_324;
    /* 328 */ s16 mUnk_328;
    /* 32a */ s16 mPlayRateSum;
    /* 32c */ s32 mUnk_32c;
    /* 330 */ u16 mUnk_330;
    /* 332 */ u16 mUnk_332;
    /* 334 */ u16 mUnk_334;
    /* 336 */ u8 mUnk_336;
    /* 337 */ u8 mUnk_337_0 : 4;
    /* 337 */ u8 mUnk_337_4 : 4;
    /* 338 */ u8 mEmitPattern : 4;
    /* 338 */ u8 mStopAnimAtEnd : 4;
    /* 339 */ u8 mUnk_339_0 : 3;
    /* 339 */ u8 mUnk_339_3 : 3;
    /* 339 */ u8 mUnk_339_6 : 2;
    /* 33a */ u8 mUnk_33a_0 : 3;
    /* 33a */ u8 mUnk_33a_3 : 3;
    /* 33a */ u8 mUnk_33a_6 : 1;
    /* 33a */ u8 mUnk_33a_7 : 1;
    /* 33b */ u8 mUnk_33b_0 : 3;
    /* 33b */ u8 mUnk_33b_3 : 1;
    /* 33b */ u8 mUnk_33b_4 : 1;
    /* 33b */ u8 mUnk_33b_5 : 1;
    /* 33b */ u8 mUnk_33b_6 : 1;
    /* 33b */ u8 mUnk_33b_7 : 1;
    /* 33c */ u8 mVariant;
    /* 33d */ u8 mPriority;
    /* 33e */ u8 mKeptOnHit;
    /* 33f */ u8 mHitBonus : 7;
    /* 33f */ u8 mUseSoundQueue : 1;
    /* 340 */ s32 mUnk_340;
    /* 344 */ s32 mUnk_344;
    /* 348 */ s32 mUnk_348;
    /* 34c */ s32 mUnk_34c;
    /* 350 */ s32 mUnk_350;
    /* 354 */ s32 mUnk_354;
    /* 358 */ EffectColorAnim *mUnk_358;
    /* 35c */ EffectControl *mUnk_35c;
    /* 360 */ EffectControl *mUnk_360;
    /* 364 */ Unk0206a944 *mUnk_364;
};

void RemoveEffectFromList(EffectControl *effect, EffectControl **head);
void AddEffectToList(EffectControl *effect, EffectControl **head);
HitAreaView *GetEffectHitArea(EffectControl *effect);
void AimEmitterAtPoint(EffectEmitter *emitter, Vec3 *point);
void GetQuadrantDirection(Vec3 *direction, s32 quadrant);
u8 GetHeadingQuadrant(s32 heading);
s16 GetVectorHeading(Vec3 *vector);
