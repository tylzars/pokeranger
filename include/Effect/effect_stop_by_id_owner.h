#pragma once

#include "types.h"

class Character;
#include "Effect/jagged_beam_create_and_stops.h"

class Character;

void StopEffectByIdOwner(EffectMgr *manager, s16 effectId, Character *owner);
