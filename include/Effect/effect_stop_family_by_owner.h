#pragma once

#include "types.h"

class Character;
#include "Effect/jagged_beam_create_and_stops.h"

class Character;

void RemoveEffectEmittersByOwner(EffectMgr *manager, Character *owner);
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, Character *owner);
