#include "Pokemon/move_target_view_and_spawn.h"
#include "Effect/plain_effect_spawn.h"
#include "Map/map.h"

#pragma thumb on

void SpawnPlainEffect(EffectHandle *handle, Character *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                      Vec3 *offset, u16 duration) {
    SetEffectHandle(handle, SpawnEffect(&owner->mAccessMap->mEffectMgr, effectId, owner, position, direction, offset,
                                        duration, 0, 0, EFFECT_END_ANIM_LOOPS));
}
