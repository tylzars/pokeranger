#include "Pokemon/effect_offset.h"
#include "Pokemon/effect_height.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

Vec3 Pokemon::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, GetEffectHeight(), 1);
    return offset;
}
