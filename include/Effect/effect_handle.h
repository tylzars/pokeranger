#pragma once

#include "types.h"
#include "Effect/emitter_alloc.h"
#include "Collision/hit_area_effect_bonus.h"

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
