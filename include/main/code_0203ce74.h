#pragma once

#include "types.h"
#include "main/code_020346f0.h"

int TryWarpOffView(UnkStruct_020346f0 *object);
void UpdateFollowPoint(UnkStruct_020346f0 *object);
int UpdateTimersAndFollow(UnkStruct_020346f0 *object);
int UpdateFacingPlayer(UnkStruct_020346f0 *object);
int UpdateBeforeState(UnkStruct_020346f0 *object);
int IsActionEffectActive(UnkStruct_020346f0 *object);
void StopActionEffect(UnkStruct_020346f0 *object);
void DecrementActionEffectTimer(UnkStruct_020346f0 *object);
