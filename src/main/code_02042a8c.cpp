#include "main/code_02042a8c.h"
#include "main/code_02042ab4.h"
#include "main/code_020b132c.h"

#pragma thumb on

Vec3 Pokemon::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, GetEffectHeight(), 1);
    return offset;
}
