#pragma once

#include "types.h"
#include "main/code_020346f0.h"

BOOL TryWarpOffView(Pokemon *object);
void UpdateFollowPoint(Pokemon *object);
BOOL UpdateTimersAndFollow(Pokemon *object);
BOOL UpdateFacingPlayer(Pokemon *object);
BOOL UpdateBeforeState(Pokemon *object);
BOOL IsActionEffectActive(Pokemon *object);
void StopActionEffect(Pokemon *object);
void DecrementActionEffectTimer(Pokemon *object);
