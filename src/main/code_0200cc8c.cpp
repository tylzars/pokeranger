#include "main/code_0200cc8c.h"
#include "main/code_0201dba4.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"

#pragma thumb off

void ModeBase::SetHpGaugeEnabled(u8 a) {}

void ModeMgr::SetHpGaugeEnabled(u8 enabled) {
    if (mCurrentMode != 0) {
        mCurrentMode->SetHpGaugeEnabled(enabled);
    }
}

void CopyPlayerVelocity(Vec3 *dest, Vec3 *source) {
    *dest = *source;
}

s32 GetPlayerVecDotProduct(Vec3 *left, Vec3 *right) {
    return VEC_DotProduct(left, right);
}

void CopyPlayerMoveVec(Vec3 *dest, Vec3 *source) {
    *dest = *source;
}

void SetScaledPlayerVec(Vec3 *dest, Vec3 *source, s32 scale) {
    *dest = *ScaleVec(source, scale);
}

// dest = from - amount; from is changed as well.
void SetPlayerVecDifference(Vec3 *dest, Vec3 *from, Vec3 *amount) {
    *dest = *SubtractFromVec(from, *amount);
}

s32 GetPlayerVecLength(Vec3 *vector) {
    return VEC_Mag(vector);
}

void NopMapSpecialSlowDownScroll() {}

// Tide point of a map that does not move it: the position itself.
Vec3 GetUnchangedTidePoint(void *mapSpecial, Vec3 *position) {
    return *position;
}
