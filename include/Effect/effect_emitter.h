#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"
#include "Effect/effect_mgr.h"
#include "Effect/effect_sequence.h"
#include "Effect/effect_csv_tables.h"

struct HitArea;
class EffectMgr;
class Character;

// One spawned effect id: the slot its effect objects are made from
struct EffectEmitter {
    EffectEmitter();

    /* 00 */ u16 mEffectId;
    /* 02 */ u16 mAliveFrames;
    union {
        /* 04 */ Vec3 mPos;
        /* 04 */ struct EffectSequence *mSequence;
    };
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
};

EffectEmitter *AllocEffectEmitter(EffectMgr *manager);
extern EffectSequencePool *gEffectSequencePool;

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets, EffectEmitter *emitter);

#define EFFECT_EMIT_NONE 0
#define EFFECT_EMIT_SINGLE 1
#define EFFECT_EMIT_RING 2
#define EFFECT_EMIT_ALL_AROUND 3
#define EFFECT_EMIT_SINGLE_4 4
#define EFFECT_EMIT_UPWARD 5
#define EFFECT_EMIT_JITTERED 6
#define EFFECT_EMIT_FAN_NARROW 7
#define EFFECT_EMIT_FAN_MEDIUM 8
#define EFFECT_EMIT_FAN_WIDE 9
#define EFFECT_EMIT_SINGLE_10 10
#define EFFECT_EMIT_FALLING 11
void InitEffectEmitter(EffectMgr *manager, u32 effectId, Character *owner, u16 targetMask, u16 strength,
                       EffectEmitter *emitter, EffectReqCsvRow *request);

EffectControl *SpawnEmitterEffect(EffectMgr *manager, EffectEmitter *emitter);

void EmitEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitFallingEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsJittered(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsUpward(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsAllAround(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectRing(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectFan(EffectMgr *manager, EffectEmitter *emitter, s32 angle);
void AdvanceEffectEmitters(EffectMgr *mgr);

#define EFFECT_END_LIFE 0
#define EFFECT_END_ANIM_LOOPS 1
#define EFFECT_END_RESIZED 2
#define EFFECT_END_FADED 3
EffectEmitter *SpawnEffect(EffectMgr *manager, u32 effectId, Character *owner, Vec3 *pos, Vec3 *direction, Vec3 *offset,
                           u16 duration, u16 targetMask, u16 strength, s32 endKind);
