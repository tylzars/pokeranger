#pragma once

#include "types.h"

Vec3 *NormalizeVec(Vec3 *vec);
Vec3 *DivideVec(Vec3 *vec, s32 divisor);
Vec3 *ScaleVec(Vec3 *vec, s32 scale);
Vec3 *SubtractFromVec(Vec3 *vec, const Vec3 &other);
Vec3 *AddToVec(Vec3 *vec, const Vec3 &other);
Vec3 *CopyVec(Vec3 *vec, const Vec3 *source);
void SetVec(Vec3 *vec, s32 x, s32 y, s32 z);
