#pragma once

#include "types.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Sprite/billboard_position_colors.h"

Vec3 *GetEffectPosBySerial(EffectMgr *manager, EffectHandle *handle);
void PlaceFollowEffectBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *anchor);
void SetEffectOffsetBySerial(EffectMgr *manager, EffectHandle *handle, const Vec3 *offset);
