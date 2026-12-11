#pragma once

#include "registers.h"
#include "types.h"

#define MUL_FIXED12_NO_ROUND(a, b) ((s32) (((s64) (a) * (b)) >> 12))

#ifdef __cplusplus
extern "C" {
#endif

s32 VEC_Distance(const Vec3 *firstVec, const Vec3 *secondVec);
void VEC_MultAdd(s32 scale, const Vec3 *vector, const Vec3 *base, Vec3 *result);

#ifdef __cplusplus
}
#endif
