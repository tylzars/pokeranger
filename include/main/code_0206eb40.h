#pragma once

#include "types.h"
#include "main/code_020655e0.h"

void SetEffectOffset(EffectHandle *handle, const Vec3 &offset);
void PlaceFollowEffect(EffectHandle *handle, Vec3 *position);
Vec3 *GetEffectPos(EffectHandle *handle);
