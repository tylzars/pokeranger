#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"

void AdvanceEffectSteering(EffectControl *effect);
void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns);
void ClearEffectSteering(EffectControl *effect);
void SetEffectHitCallback(EffectControl *effect, void (*callback)(Unk02024a4c *, Unk020655e0 *));
