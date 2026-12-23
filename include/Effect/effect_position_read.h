#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"

void SetEffectOffset(EffectHandle *handle, const Vec3 &offset);
void PlaceFollowEffect(EffectHandle *handle, Vec3 *position);
Vec3 *GetEffectPos(EffectHandle *handle);
