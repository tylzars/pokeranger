#pragma once

#include "types.h"

class Character;
#include "Character/character.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"

void SpawnPlainEffect(EffectHandle *handle, Character *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                      Vec3 *offset, u16 duration);
