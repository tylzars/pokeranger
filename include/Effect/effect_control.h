#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_control_dtor.h"
#include "Effect/effect_steering.h"
#include "Effect/effect_color_anim_calls.h"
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
