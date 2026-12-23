#pragma once

#include "types.h"
#include "main/code_020346f0.h"

s32 GetPartyMemberCount(s32 party);
void RemovePartyCharacter(s32 party, Pokemon *character);
void StartMapShake(s32 pattern);
s32 GetFirstPartyStillFrames();
