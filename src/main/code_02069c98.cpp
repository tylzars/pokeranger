#include "main/code_02069c98.h"
#include "types.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "main/code_02066e28.h"
#include "main/code_02067a20.h"
#include "main/code_02007010.h"
#include "main/code_0206bfb4.h"
#include "main/code_0206e838.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9cc.h"
#include "main/code_020b2bb8.h"
#include "code_020c1b28.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_02047210.h"
#include "main/code_0206e34c.h"

#pragma thumb off

// Runs every live effect emitter for a frame and frees those that are done.
void AdvanceEffectEmitters(EffectMgr *mgr) {
    s32 i;
    s32 noScript = 0;
    s32 zeroMissing = 0;
    s32 zeroNoHandle = 0;
    s32 zeroOneShot = 0;
    s32 zeroExpired = 0;
    s32 zeroFinished = 0;
    s32 hasScript;
    EffectEmitter *emitter;
    PolygonEffect *polygon;

    for (i = 0; i < mgr->mEmitterCount; i++) {
        emitter = &mgr->mEmitters[i];
        if (emitter->mEffectId == 0) {
            continue;
        }
        emitter->mAliveFrames++;
        if (IsSequenceEffectId(emitter->mEffectId)) {
            // A sequence emitter keeps a pointer to its sequence in X and ends with its script.
            if (emitter->mSequence != NULL) {
                hasScript = emitter->mSequence->mScript != NULL ? 1 : noScript;
                if (hasScript == 0) {
                    emitter->mSequence = NULL;
                    emitter->mEffectId = zeroFinished;
                }
            } else {
                emitter->mEffectId = zeroNoHandle;
            }
        } else if (IsPolygonEffectId(emitter->mEffectId)) {
            polygon = FindPolygonEffectById(gPolygonEffectMgr->mEffects, emitter->mPolygonEffectId);
            if (polygon == NULL) {
                emitter->mEffectId = zeroMissing;
                if (emitter->mPlayingSoundId != 0) {
                    StopEffectSound(gEffectSoundQueue, emitter->mPlayingSoundId, zeroMissing);
                }
            } else if (polygon->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
                polygon->mParams.mStart.x = emitter->mPos.x;
                polygon->mParams.mStart.y = emitter->mPos.y;
                polygon->mParams.mStart.z = emitter->mPos.z;
            }
        } else {
            // Other emitters emit at their interval, or only once when it is zero.
            if (emitter->mIntervalTimer != 0) {
                emitter->mIntervalTimer--;
            } else {
                EmitEffects(mgr, emitter);
                emitter->mIntervalTimer = emitter->mInterval;
                if (emitter->mIntervalTimer == 0) {
                    emitter->mEffectId = zeroOneShot;
                }
            }
            if (emitter->mDurationTimer != 0) {
                emitter->mDurationTimer--;
                if (emitter->mDurationTimer == 0) {
                    emitter->mEffectId = zeroExpired;
                }
            }
        }
    }
}

// Three objects: one straight ahead and one turned to each side
void EmitEffectFan(EffectMgr *manager, EffectEmitter *emitter, s32 angle) {
    Vec3 velocity;
    EffectControl *effect;

    SpawnEmitterEffect(manager, emitter);
    velocity.x = emitter->mVelocity.x;
    velocity.y = emitter->mVelocity.y;
    velocity.z = emitter->mVelocity.z;
    RotateVecY(&velocity, angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mVelocity.x = velocity.x;
        effect->mVelocity.y = velocity.y;
        effect->mVelocity.z = velocity.z;
    }
    velocity.x = emitter->mVelocity.x;
    velocity.y = emitter->mVelocity.y;
    velocity.z = emitter->mVelocity.z;
    RotateVecY(&velocity, -angle);
    effect = SpawnEmitterEffect(manager, emitter);
    if (effect != NULL) {
        effect->mVelocity.x = velocity.x;
        effect->mVelocity.y = velocity.y;
        effect->mVelocity.z = velocity.z;
    }
}

void EmitEffectRing(EffectMgr *manager, EffectEmitter *emitter) {
    s32 angleStep = FX_DivS32(RADIANS_FULL_TURN, emitter->mEmitCount);
    s32 angle = 0;
    s32 i = angle;
    Vec3 velocity;
    EffectControl *effect;

    for (; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, angle);
        angle += angleStep;
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            if (velocity.x != 0 || velocity.z != 0) {
                SetEffectAnimByHeading(effect, FX_Atan2(-velocity.x, -velocity.z));
            }
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitEffectsAllAround(EffectMgr *manager, EffectEmitter *emitter) {
    s32 i;
    Vec3 velocity;
    EffectControl *effect;

    for (i = 0; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, RADIANS_FULL_TURN));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

// Emits each effect upward at the velocity's length, tilted at random about z.
void EmitEffectsUpward(EffectMgr *manager, EffectEmitter *emitter) {
    s32 speed = VEC_Mag(&emitter->mVelocity);
    s32 i = 0;
    s32 zero = i;
    Vec3 velocity;
    EffectControl *effect;

    for (; i < emitter->mEmitCount; i++) {
        velocity.x = zero;
        velocity.y = speed;
        velocity.z = zero;
        RotateVecZ(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitEffectsJittered(EffectMgr *manager, EffectEmitter *emitter) {
    s32 i;
    Vec3 velocity;
    EffectControl *effect;

    for (i = 0; i < emitter->mEmitCount; i++) {
        velocity.x = emitter->mVelocity.x;
        velocity.y = emitter->mVelocity.y;
        velocity.z = emitter->mVelocity.z;
        RotateVecY(&velocity, RandomSigned(manager->mRandom, 0x2ca));
        effect = SpawnEmitterEffect(manager, emitter);
        if (effect != NULL) {
            effect->mVelocity.x = velocity.x;
            effect->mVelocity.y = velocity.y;
            effect->mVelocity.z = velocity.z;
        }
    }
}

void EmitFallingEffects(EffectMgr *manager, EffectEmitter *emitter) {
    u32 i;
    s32 zero = 0;
    s32 velocityY = emitter->mVelocity.x;
    s32 negated;
    Vec3 *source = &emitter->mPos;
    if (velocityY < 0) {
        velocityY = -velocityY;
    }
    negated = -velocityY;
    velocityY = negated;
    velocityY = velocityY;
    for (i = 0; i < 4; i++) {
        EffectControl *effect;
        Vec3 center = emitter->mPos;
        Vec3 position = center;
        effect = SpawnEmitterEffect(manager, emitter);
        position.x += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += RandomSigned(manager->mRandom, 0x1000) << 2;
        position.z += RandomSigned(manager->mRandom, 0x1000) << 4;
        position.y += 0x18000;
        if (effect != NULL) {
            SetBillboardPosition(*effect, position);
            effect->mVelocity.x = zero;
            effect->mVelocity.y = velocityY;
            effect->mVelocity.z = zero;
        }
    }
}

void EmitEffects(EffectMgr *manager, EffectEmitter *emitter) {
    switch (emitter->mEmitPattern) {
        case EFFECT_EMIT_NONE:
            break;
        case EFFECT_EMIT_SINGLE:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_RING:
            EmitEffectRing(manager, emitter);
            break;
        case EFFECT_EMIT_ALL_AROUND:
            EmitEffectsAllAround(manager, emitter);
            break;
        case EFFECT_EMIT_SINGLE_4:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_UPWARD:
            EmitEffectsUpward(manager, emitter);
            break;
        case EFFECT_EMIT_JITTERED:
            EmitEffectsJittered(manager, emitter);
            break;
        case EFFECT_EMIT_FAN_NARROW:
            EmitEffectFan(manager, emitter, 0x648);
            break;
        case EFFECT_EMIT_FAN_MEDIUM:
            EmitEffectFan(manager, emitter, 0xa0d);
            break;
        case EFFECT_EMIT_FAN_WIDE:
            EmitEffectFan(manager, emitter, RADIANS_EIGHTH_TURN);
            break;
        case EFFECT_EMIT_SINGLE_10:
            SpawnEmitterEffect(manager, emitter);
            break;
        case EFFECT_EMIT_FALLING:
            EmitFallingEffects(manager, emitter);
            break;
    }
}
