#pragma once

#include "Collision/hit_area_effect_bonus.h"
#include "Effect/polygon_effect_kind_updates.h"
#include "Effect/jagged_beam_create_and_stops.h"

class Character;

void RequestEffectFinishByOwner(EffectMgr *manager, Character *owner);
