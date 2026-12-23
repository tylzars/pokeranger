#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"

#define EFFECT_STEER_NONE 0
#define EFFECT_STEER_DIRECTION 1
// no function stores this value
#define EFFECT_STEER_POINT 2
void AdvanceEffectSteering(EffectControl *effect);
void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns);
void ClearEffectSteering(EffectControl *effect);
void SetEffectHitCallback(EffectControl *effect, void (*callback)(Unk02024a4c *, Unk020655e0 *));
