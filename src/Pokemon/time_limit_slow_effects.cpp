#include "Pokemon/time_limit_slow_effects.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/size_class_extent.h"
#include "Pokemon/effect_height.h"

#pragma thumb on

void Pokemon::SpawnTimeLimitEffect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle handle;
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
    EffectHandle handle;
    Vec3 *source;
    SetVec(&offset, 0, GetEffectHeight(), 8);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x7d, &position, NULL, &offset, 0xffff);
}
