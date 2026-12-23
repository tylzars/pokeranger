#include "main/code_0203ffe0.h"

void SpawnKindFlagEffect(Unk0206a318C *handle, UnkStruct_020346f0 *owner, u32 effectId, Vec3 *position, Vec3 *d,
                         u16 duration) {
    func_02040018(handle, owner, effectId, position, d, 0, duration);
}

void SpawnKindFlagOffsetEffect(Unk0206a318C *handle, UnkStruct_020346f0 *owner, u32 effectId, Vec3 *position, Vec3 *d,
                               Vec3 *offset, u16 duration) {
    func_02040018(handle, owner, effectId, position, d, offset, duration);
}
