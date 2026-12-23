#pragma once

#include "types.h"
#include "main/code_0206f0a8.h"
#include "main/code_02048acc.h"

void ResetEffectColorAnim(EffectColorAnim *anim);
u8 BlendColorChannel(s32 ratio, s32 target, s32 start);
BOOL AdvanceEffectColorAnim(EffectColorAnim *anim);
EffectColorAnim *StartEffectColorAnim(EffectColorAnimPool *pool, s32 scriptId);
