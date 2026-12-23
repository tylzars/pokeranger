#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"

s32 GetPartyMemberCount(s32 party);
void RemovePartyCharacter(s32 party, Pokemon *character);
void StartMapShake(s32 pattern);
s32 GetFirstPartyStillFrames();
