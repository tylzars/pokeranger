#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206f0a8.h"
#include "main/code_0206fa4c.h"

extern EffectColorAnimPool *gEffectColorAnimPool;
extern EffectSoundRequest *gEffectSoundQueue;

void StopActiveEffect(EffectControl *effect);
