#pragma once

#include "registers.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 VEC_Distance(const Vec3 *firstVec, const Vec3 *secondVec);
void VEC_MultAdd(s32 scale, const Vec3 *vector, const Vec3 *base, Vec3 *result);

#ifdef __cplusplus
}
#endif
