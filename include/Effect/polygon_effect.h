#pragma once

#include "types.h"

class Character;
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Effect/polygon_effect_mgr.h"
#include "Pokemon/states_fly_away_and_circle.h"

void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Character *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength);
