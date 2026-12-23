#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_color_anim.h"
#include "Effect/effect_sound_queue_add.h"

extern EffectColorAnimPool *gEffectColorAnimPool;
extern EffectSoundRequest *gEffectSoundQueue;

void StopActiveEffect(EffectControl *effect);
