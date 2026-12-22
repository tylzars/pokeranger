#pragma once

#include "types.h"
#include "registers.h"

extern s16 data_020df688[];

void RotateVecZ(Vec3 *vec, s32 angle);
void RotateVecY(Vec3 *vec, s32 angle);
s32 GetVecLengthSquared(Vec3 *vec);
void NormalizePair(s32 *first, s32 *second);
