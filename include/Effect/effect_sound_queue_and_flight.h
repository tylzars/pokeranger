#pragma once

#include "types.h"
#include "Effect/flying_effect.h"

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects);
BOOL TryTakeArrivedEffect(FlyingEffectSet *flyingEffects);
