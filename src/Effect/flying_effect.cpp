#include "Effect/flying_effect.h"
#include "Effect/effect_ids.h"
#include "Map/map.h"

FlyingEffect::FlyingEffect() {
    mEffect.mEmitter = NULL;
    mEffect.mSerial = 0;
    mFlying = FALSE;
}

FlyingEffect::~FlyingEffect() {
    StopFlightEffect();
}

BOOL FlyingEffect::UpdateFlight() {
    s32 frames;
    s32 progress;
    s32 travelY;
    s32 travelZ;
    if (mFlying == FALSE) {
        return FALSE;
    }
    Vec3 travel = mStartPos;
    frames = mFlightFrames;
    progress = mProgress;
    travel.x = progress * ((frames * (mTargetPos.x - mStartPos.x)) >> 5);
    travelY = travel.y = progress * ((frames * (mTargetPos.y - mStartPos.y)) >> 5);
    travelZ = travel.z = progress * ((frames * (mTargetPos.z - mStartPos.z)) >> 5);
    if (frames < FLYING_EFFECT_FLIGHT_FRAMES) {
        if (IsEffectAlive(&mEffect)) {
            Vec3 pos = mStartPos;
            pos.x += FX_DivS32(travel.x + (FLYING_EFFECT_FULL_PROGRESS - mProgress) * (mProgress * mArc.x),
                               FLYING_EFFECT_FULL_PROGRESS);
            pos.y += FX_DivS32(travelY + (FLYING_EFFECT_FULL_PROGRESS - mProgress) * (mProgress * mArc.y),
                               FLYING_EFFECT_FULL_PROGRESS);
            pos.z += FX_DivS32(travelZ + (FLYING_EFFECT_FULL_PROGRESS - mProgress) * (mProgress * mArc.z),
                               FLYING_EFFECT_FULL_PROGRESS);
            SetEffectPos(&mEffect, &pos);
        }
        mFlightFrames = mFlightFrames + 1;
        mProgress = mProgress + (mFlightFrames << 3);
    } else if (frames == FLYING_EFFECT_FLIGHT_FRAMES) {
        StopFlightEffect();
        mFlightFrames = mFlightFrames + 1;
    } else if (frames < FLYING_EFFECT_TOTAL_FRAMES) {
        mFlightFrames = mFlightFrames + 1;
    } else {
        mFlying = FALSE;
        return TRUE;
    }
    return FALSE;
}

// Each flight draws a new arc at random: any direction in x and z, of a random size.
void FlyingEffect::StartFlight(EffectMgr *mgr, Vec3 *startPos, Vec3 *targetPos) {
    EffectHandle effect;
    u16 angle;
    s32 arcExtent;
    RandomState *random;
    mEffectMgr = mgr;
    mStartPos.x = startPos->x;
    mStartPos.y = startPos->y;
    mStartPos.z = startPos->z;
    mTargetPos.x = targetPos->x;
    mTargetPos.y = targetPos->y;
    mTargetPos.z = targetPos->z;
    mFlightFrames = 0;
    mProgress = 0;
    StopFlightEffect();
    random = &gMapMgr->mRandom;
    angle = NextRandom(random);
    arcExtent = RandomBelow(random, 24) + 16;
    mArc.x = MUL_FIXED12_ROUNDED(arcExtent, COS_OF_ANGLE(angle));
    mArc.z = MUL_FIXED12_ROUNDED(arcExtent, SIN_OF_ANGLE(angle));
    mArc.y = 0;
    SetEffectHandle(&effect,
                    SpawnEffect(mEffectMgr, EFFECT_ID_DEKAI_KIRA_L_FLIGHT, NULL, NULL, NULL, NULL, 0xffff, 0, 0, 6));
    mEffect.mEmitter = effect.mEmitter;
    mEffect.mSerial = effect.mSerial;
    if (IsEffectAlive(&mEffect)) {
        SetEffectPos(&mEffect, &mStartPos);
    }
    mFlying = TRUE;
}

void FlyingEffect::StopFlightEffect() {
    if (IsEffectAlive(&mEffect)) {
        StopEffect(&mEffect);
    }
}

FlyingEffectSet::FlyingEffectSet() : mNextEffectIndex(0), mArrivedCount(0) {}

FlyingEffectSet::~FlyingEffectSet() {}

void FlyingEffectSet::StartNextEffect(Vec3 *startPos, Vec3 *targetPos) {
    mEffects[mNextEffectIndex].StartFlight(&gMapMgr->mCurrentMap->mEffectMgr, startPos, targetPos);
    mNextEffectIndex = mNextEffectIndex + 1;
    if (mNextEffectIndex >= 8) {
        mNextEffectIndex = 0;
    }
}

BOOL TryTakeArrivedEffect(FlyingEffectSet *flyingEffects) {
    if (flyingEffects->mArrivedCount != 0) {
        flyingEffects->mArrivedCount = flyingEffects->mArrivedCount - 1;
        return TRUE;
    }
    return FALSE;
}

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (flyingEffects->mEffects[i].UpdateFlight() != FALSE) {
            flyingEffects->mArrivedCount = flyingEffects->mArrivedCount + 1;
        }
    }
}
