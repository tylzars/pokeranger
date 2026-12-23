#pragma once

#include "types.h"
#include "Effect/effect_emitter.h"

typedef struct EffectHandle {
    /* 00 */ EffectEmitter *mEmitter;
    /* 04 */ s32 mSerial;
} EffectHandle;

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

void StopEffect(EffectHandle *handle);

void SetEffectScale(EffectHandle *handle, Vec3 *scale);
s32 GetEffectScaleX(EffectHandle *handle);
s32 GetEffectScaleY(EffectHandle *handle);
s32 GetEffectScaleZ(EffectHandle *handle);
void SetEffectAlphaMax(EffectHandle *handle, s32 alpha);
void SetEffectHidden(EffectHandle *handle, BOOL hidden);
void SetEffectViewCull(EffectHandle *handle, BOOL canCull);
void RequestEffectFinish(EffectHandle *handle);

void SetEffectUniformScale(EffectHandle *handle, s32 scale);

void SetEffectOffset(EffectHandle *handle, const Vec3 &offset);
void PlaceFollowEffect(EffectHandle *handle, Vec3 *position);
Vec3 *GetEffectPos(EffectHandle *handle);

void SetEffectPos(EffectHandle *handle, Vec3 *position);

void AimEffectAtPoint(EffectHandle *handle, Vec3 *point);

BOOL IsEffectTimerZero(EffectHandle *handle);

void SetEmitterScale(EffectHandle *handle, Vec3 *scale);
void SetEmitterAlphaMax(EffectHandle *handle, s32 alpha);

void SetEmitterOffset(EffectHandle *handle, const Vec3 *offset);

void SetEmitterPos(EffectHandle *handle, Vec3 *position);

BOOL IsEffectFinishing(EffectHandle *handle);

BOOL IsEffectAlive(EffectHandle *handle);
