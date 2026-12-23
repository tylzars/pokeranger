#pragma once

#include "types.h"
#include "Pokemon/pokemon.h"

s32 GetPartyMemberCount(s32 party);
void RemovePartyCharacter(s32 party, Pokemon *character);
void StartMapShake(s32 pattern);
s32 GetFirstPartyStillFrames();

Vec3 *GetPlayerPosition();

BOOL GetLineTailMapPos(Vec3 *outPos);
BOOL GetLineHeadMapPos(Vec3 *outPos);

#include "Character/character_mgr.h"
#include "Math/random.h"

s32 MapRandomSigned(s32 limit);

u32 MapRandomBelow(s32 bound);
