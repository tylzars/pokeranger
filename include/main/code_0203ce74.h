#pragma once

#include "types.h"
#include "main/code_020346f0.h"

int TryWarpOffView(Pokemon *object);
void UpdateFollowPoint(Pokemon *object);
int UpdateTimersAndFollow(Pokemon *object);
int UpdateFacingPlayer(Pokemon *object);
int UpdateBeforeState(Pokemon *object);
int IsActionEffectActive(Pokemon *object);
void StopActionEffect(Pokemon *object);
void DecrementActionEffectTimer(Pokemon *object);
