#pragma once

#include "types.h"

class Character;
#include "Pokemon/states_fly_away_and_circle.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Effect/active_effect_stop.h"

class Character;

void StopFollowEffectsByOwner(EffectMgr *manager, Character *owner);
