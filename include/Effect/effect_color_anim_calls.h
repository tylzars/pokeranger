#pragma once

#include "types.h"
#include "Effect/effect_color_anim.h"
#include "Map/map_base_and_mgr_parts.h"

void ResetEffectColorAnim(EffectColorAnim *anim);
u8 BlendColorChannel(s32 ratio, s32 target, s32 start);
BOOL AdvanceEffectColorAnim(EffectColorAnim *anim);
EffectColorAnim *StartEffectColorAnim(EffectColorAnimPool *pool, s32 scriptId);
