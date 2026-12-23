#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"

void SetEffectScale(EffectHandle *handle, Vec3 *scale);
s32 GetEffectScaleX(EffectHandle *handle);
s32 GetEffectScaleY(EffectHandle *handle);
s32 GetEffectScaleZ(EffectHandle *handle);
void SetEffectAlphaMax(EffectHandle *handle, s32 alpha);
void SetEffectHidden(EffectHandle *handle, BOOL hidden);
void SetEffectViewCull(EffectHandle *handle, BOOL canCull);
void RequestEffectFinish(EffectHandle *handle);
