#include "Pokemon/effects_78_7a.h"
#include "Pokemon/size_class_extent.h"
#include "Pokemon/effect_height.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SpawnEffect78() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 7);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x78, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnEffect7a() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mCanHide != 0 && mHidden != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    SetVec(&offset, 0, height, 4);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x7a, &position, 0, &offset, 0xffff);
}
