#pragma once

#include "types.h"

class Character;
#include "Effect/jagged_beam_create_and_stops.h"

class Character;

void StopAllEffectsByOwner(EffectMgr *manager, Character *owner);
