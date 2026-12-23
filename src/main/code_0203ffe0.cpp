#include "main/code_0203ffe0.h"

void SpawnKindFlagEffect(Unk0206a318C *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, 0, duration);
}

void SpawnKindFlagOffsetEffect(Unk0206a318C *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, offset, duration);
}
