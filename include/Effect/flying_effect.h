#pragma once

#include "types.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_stop_by_serial.h"

#define FLYING_EFFECT_FLIGHT_FRAMES 32
#define FLYING_EFFECT_TOTAL_FRAMES 36
#define FLYING_EFFECT_FULL_PROGRESS 0x1080

// An effect that flies along a curve from a start to a target position.
class FlyingEffect {
public:
    FlyingEffect();
    ~FlyingEffect();
    void StopFlightEffect();
    void StartFlight(EffectMgr *mgr, Vec3 *startPos, Vec3 *targetPos);
    BOOL UpdateFlight();

    /* 00 */ EffectHandle mEffect;
    /* 08 */ s32 mArcX;
    /* 0c */ s32 mArcY;
    /* 10 */ s32 mArcZ;
    /* 14 */ s32 mFlightFrames;
    /* 18 */ s32 mProgress;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ EffectMgr *mEffectMgr;
    /* 24 */ Vec3 mStartPos;
    /* 30 */ Vec3 mTargetPos;
    /* 3c */ u8 mFlying;
    /* 3d */ u8 pad_3d[0x3];
};

// The eight flying effects and the count of arrivals not yet taken.
class FlyingEffectSet {
public:
    FlyingEffectSet();
    ~FlyingEffectSet();
    void StartNextEffect(Vec3 *startPos, Vec3 *targetPos);

    /* 00 */ s32 mNextEffectIndex;
    /* 04 */ s32 mArrivedCount;
    /* 08 */ FlyingEffect mEffects[8];
};

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects);
BOOL TryTakeArrivedEffect(FlyingEffectSet *flyingEffects);
