#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206549c.h"

void AdvanceEffectSteering(Unk020655e0B *effect);
void SetEffectSteerDirection(Unk020655e0B *effect, Vec3 *direction, s32 turns);
void ClearEffectSteering(Unk020655e0B *effect);
void SetEffectHitCallback(Unk020655e0B *effect, void (*callback)(Unk02024a4c *, Unk020655e0 *));
