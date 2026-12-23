#pragma once

#include "types.h"
#include "Effect/effect_emitter.h"
#include "Collision/hit_area_class.h"
#include "Character/character_handle_struct.h"
#include "Memory/new_and_delete.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/effect_color_anim.h"
#include "Character/character.h"
#include "Effect/effect_sound_queue.h"

#define EFFECT_MOVE_STRAIGHT 1
#define EFFECT_MOVE_ARC_UP 2
#define EFFECT_MOVE_ARC_DOWN 3
#define EFFECT_MOVE_OUT_AND_BACK 5
#define EFFECT_MOVE_WAVE 6
#define EFFECT_MOVE_ARC_TO_GROUND 7
#define EFFECT_MOVE_SLOWING 8
#define EFFECT_MOVE_FOLLOW_OWNER 9
#define EFFECT_MOVE_FOLLOW_OWNER_XZ 10
#define EFFECT_STATE_FREE 0
#define EFFECT_STATE_ACTIVE 1
#define EFFECT_STATE_ENDED 2
#define EFFECT_FINISH_REQUESTED 2
#define EFFECT_STEER_NONE 0
#define EFFECT_STEER_DIRECTION 1
// no function stores this value
#define EFFECT_STEER_POINT 2
void AdvanceEffectSteering(EffectControl *effect);
void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns);
void ClearEffectSteering(EffectControl *effect);
void SetEffectHitCallback(EffectControl *effect, void (*callback)(HitArea *, HitArea *));

class EffectControl : public EffectBase {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    EffectControl(EffectMgr *system);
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
    /* 34c */ CharacterHandle mOwner;
    /* 354 */ s32 mSerial;
    /* 358 */ EffectColorAnim *mColorAnim;
    /* 35c */ EffectControl *mPrevEffect;
    /* 360 */ EffectControl *mNextEffect;
    /* 364 */ EffectMgr *mMgr;
};

void RemoveEffectFromList(EffectControl *effect, EffectControl **head);
void AddEffectToList(EffectControl *effect, EffectControl **head);
HitArea *GetEffectHitArea(EffectControl *effect);
void AimEmitterAtPoint(EffectEmitter *emitter, Vec3 *point);
void GetQuadrantDirection(Vec3 *direction, s32 quadrant);
u8 GetHeadingQuadrant(s32 heading);
s16 GetVectorHeading(Vec3 *vector);

#define EFFECT_SPIN_NONE 0
#define EFFECT_RESIZE_NONE 0
#define EFFECT_SPIN_SUBTRACT 1
// EffectControl::mVariant values that pick the anim by direction; some move kinds read the number itself too
#define EFFECT_VARIANT_TWO_ANIMS 1
#define EFFECT_VARIANT_FOUR_ANIMS 2
#define EFFECT_SPIN_ADD 2
#define EFFECT_RESIZE_BOTH 1
#define EFFECT_RESIZE_Y 2
#define EFFECT_RESIZE_X 3

void SetupEffectWave(EffectControl *effect);

BOOL IsEffectInViewOrCull(EffectControl *effect);
void AdvanceEffectAnimAndEnd(EffectControl *effect);
void ShiftEffectHitArea(EffectControl *effect);
void FinishEffect(EffectControl *effect);
void SpawnEndEffect(EffectControl *effect, u32 effectId, u16 targetMask);
void SpawnTrailEffect(EffectControl *effect);
void AdvanceEffectAlpha(EffectControl *effect);
void AdvanceEffectResize(EffectControl *effect);
void AdvanceEffectSpin(EffectControl *effect);
s32 AdvanceEffectEndCondition(EffectControl *effect, s32 animEnding);

void RefreshEffectScale(EffectControl *effect);

class Character;

void AdvanceEffectMotion(EffectControl *effect);
void AdvanceEffectFollowOwnerXz(EffectControl *effect);
void AdvanceEffectFollowOwner(EffectControl *effect);
void AddEffectAnimOffset(EffectControl *effect, Character *owner, Vec3 *pos);
void AdvanceEffectSlowing(EffectControl *effect);
void AdvanceEffectArcToGround(EffectControl *effect);
void AdvanceEffectWave(EffectControl *effect);
void AdvanceEffectOutAndBack(EffectControl *effect);
void AdvanceEffectArcDown(EffectControl *effect);
void AdvanceEffectArcUp(EffectControl *effect);
void AdvanceEffectArcPos(EffectControl *effect, BOOL isUp);
void AdvanceEffectStraight(EffectControl *effect);
void AdvanceEffectArcSpeed(EffectControl *effect);
void AdvanceActiveEffect(EffectControl *effect);
void UpdateEffectHitArea(EffectControl *effect);

extern EffectColorAnimPool *gEffectColorAnimPool;
extern EffectSoundRequest *gEffectSoundQueue;

void StopActiveEffect(EffectControl *effect);

void MarkEffectFinished(EffectControl *effect);

s32 GetLayerSortDepth(s32 layer);
void DrawEffect(EffectControl *effect, s32 tint);
void AdvanceEffectAtPlayRate(EffectControl *effect);
void InitEffectArc(EffectControl *effect);
void InitEffectArcToGround(EffectControl *effect);
void InitEffectOutAndBack(EffectControl *effect);
void InitEffectSlowing(EffectControl *effect);
void InitEffectMotion(EffectControl *effect);
void SetEffectAnimByHeading(EffectControl *effect, s32 heading);
void SetEffectAnimByOwnerAnim(EffectControl *effect, s32 ownerAnimIndex, s32 directionMode);
