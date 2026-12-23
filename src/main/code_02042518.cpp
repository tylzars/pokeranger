#include "main/code_02042518.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"

#pragma thumb on

void Pokemon::SpawnTimeLimitEffect() {
    Vec3 offset;
    Vec3 position;
    Unk0206a318C handle;
    Vec3 *source;
    s32 height;
    if (mCanHide != 0 && mHidden != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    SetVec(&offset, 0, height, 4);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x111, &position, NULL, &offset, 0xffff);
}

void Pokemon::SpawnSlowedEffect() {
    Vec3 offset;
    Vec3 position;
    Unk0206a318C handle;
    Vec3 *source;
    SetVec(&offset, 0, GetEffectHeight(), 8);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x7d, &position, NULL, &offset, 0xffff);
}
