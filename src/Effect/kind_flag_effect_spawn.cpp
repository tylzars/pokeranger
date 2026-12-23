#include "Effect/kind_flag_effect_spawn.h"

void SpawnKindFlagEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, 0, duration);
}

void SpawnKindFlagOffsetEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, offset, duration);
}
