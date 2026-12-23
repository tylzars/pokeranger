#pragma once

#include "types.h"

class Character;
#include "Effect/jagged_beam_create_and_stops.h"

class Character;

void RemoveEffectEmittersByIdOwner(EffectMgr *manager, u32 effectId, Character *owner);
