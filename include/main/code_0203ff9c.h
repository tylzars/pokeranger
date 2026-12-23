#pragma once

#include "types.h"

class Character;
#include "main/code_020346f0.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"

void SpawnPlainEffect(EffectHandle *handle, Character *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                      Vec3 *offset, u16 duration);
