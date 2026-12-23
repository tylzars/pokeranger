#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206e34c.h"
#include "main/code_0206df10.h"
#include "main/code_0206f0d0.h"
#define EFFECT_SPIN_NONE 0
#define EFFECT_RESIZE_NONE 0
#define EFFECT_SPIN_SUBTRACT 1
#define EFFECT_SPIN_ADD 2
#define EFFECT_RESIZE_BOTH 1
#define EFFECT_RESIZE_Y 2
#define EFFECT_RESIZE_X 3

void SetupEffectWave(EffectControl *effect);

BOOL IsEffectInViewOrCull(EffectControl *effect);
void AdvanceEffectAnimAndEnd(EffectControl *effect);
void ShiftEffectHitArea(EffectControl *effect);
void FinishEffect(EffectControl *effect);
void SpawnEffectAtObject(EffectControl *effect, u32 effectId, u16 targetMask);
void SpawnTrailEffect(EffectControl *effect);
void AdvanceEffectAlpha(EffectControl *effect);
void AdvanceEffectResize(EffectControl *effect);
void AdvanceEffectSpin(EffectControl *effect);
s32 AdvanceEffectEndCondition(EffectControl *effect, s32 animEnding);
