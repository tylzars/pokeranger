#pragma once

#include "types.h"
#include "registers.h"
#include "Math/sin_cos.h"

void RotateVecZ(Vec3 *vec, s32 angle);
void RotateVecY(Vec3 *vec, s32 angle);
s32 GetVecLengthSquared(Vec3 *vec);
void NormalizePair(s32 *first, s32 *second);
