#pragma once

#include "types.h"
#include "main/code_02003260G.h"

struct HitArea;
class EffectMgr;

// One spawned effect id: the slot its effect objects are made from
typedef struct EffectEmitter {
    /* 00 */ u16 mEffectId;
    /* 02 */ u16 mAliveFrames;
    /* 04 */ Vec3 mPos;
    union {
        /* 10 */ Vec3 mOffset;
        /* 10 */ s32 mPolygonEffectId;
    };
    /* 1c */ Vec3 mVelocity;
    /* 28 */ u16 mDurationTimer;
    /* 2a */ u16 mLifeFrameCount;
    /* 2c */ u16 mEmitCount;
    /* 2e */ u16 mTargetMask;
    /* 30 */ s32 mAngle;
    /* 34 */ s16 mScaleX;
    /* 36 */ s16 mScaleY;
    /* 38 */ s16 mScaleZ;
    /* 3a */ u8 mStrength;
    /* 3b */ u8 mIntervalTimer;
    /* 3c */ u8 mInterval;
    /* 3d */ u8 mEmitPattern : 4;
    /* 3d */ u8 mEndKind : 3;
    /* 3d */ u8 mUseAngle : 1;
    /* 3e */ u8 mAlphaMax : 5;
    /* 3e */ u8 mHidden : 1;
    /* 3e */ u8 mHitAreaDisabled : 1;
    /* 3e */ u8 mCullDisabled : 1;
    /* 3f */ u8 mPriority;
    /* 40 */ u8 mKeptOnHit;
    /* 41 */ u8 mHitBonus : 7;
    /* 41 */ u8 mUseSoundQueue : 1;
    /* 42 */ s16 mPlayRate;
    /* 44 */ u16 mEndSoundId;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mPlayingSoundId;
    /* 4c */ s32 mSerial;
    /* 50 */ CharacterHandle mOwner;
    /* 58 */ class EffectMgr *mManager;
    /* 5c */ void (*mHitCallback)(struct HitArea *, struct HitArea *);
} EffectEmitter;

typedef struct Unk0206a318 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ EffectEmitter *mEmitters;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mEmitterCount;
} Unk0206a318;

typedef struct EffectHandle {
    /* 00 */ EffectEmitter *mEmitter;
    /* 04 */ s32 mSerial;
} EffectHandle;

EffectEmitter *AllocEffectEmitter(Unk0206a318 *manager);
void SetEmitterUniformScale(EffectHandle *handle, s32 scale);
void SetEffectHandle(EffectHandle *handle, EffectEmitter *emitter);

static inline void StoreEffectHandle(EffectHandle *handle, EffectEmitter *emitter) {
    handle->mEmitter = emitter;
    if (emitter != NULL) {
        handle->mSerial = emitter->mSerial;
    } else {
        handle->mSerial = 0;
    }
}
