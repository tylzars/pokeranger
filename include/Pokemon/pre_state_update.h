#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"

BOOL TryWarpOffView(Pokemon *object);
void UpdateFollowPoint(Pokemon *object);
BOOL UpdateTimersAndFollow(Pokemon *object);
BOOL UpdateFacingPlayer(Pokemon *object);
BOOL UpdateBeforeState(Pokemon *object);
BOOL IsActionEffectActive(Pokemon *object);
void StopActionEffect(Pokemon *object);
void DecrementActionEffectTimer(Pokemon *object);
