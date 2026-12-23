#pragma once

#include "types.h"

s32 GetVecLengthXZ(Vec3 *vec);

Vec3 *NormalizeVec(Vec3 *vec);
Vec3 *DivideVec(Vec3 *vec, s32 divisor);
Vec3 *ScaleVec(Vec3 *vec, s32 scale);
Vec3 *SubtractFromVec(Vec3 *vec, const Vec3 &other);
Vec3 *AddToVec(Vec3 *vec, const Vec3 &other);
Vec3 *CopyVec(Vec3 *vec, const Vec3 *source);
void SetVec(Vec3 *vec, s32 x, s32 y, s32 z);

static inline void CopyPosition(Vec3 *dst, Vec3 *src) {
    Vec3 copy;
    copy.x = src->x;
    copy.y = src->y;
    copy.z = src->z;
    CopyVec(dst, &copy);
}

static inline void SubtractVecCopy(Vec3 *vec, const Vec3 &value) {
    Vec3 copy;
    copy = value;
    SubtractFromVec(vec, copy);
}

static inline void SubtractVec(Vec3 *vec, const Vec3 *subtracted) {
    Vec3 copy;
    copy.x = subtracted->x;
    copy.y = subtracted->y;
    copy.z = subtracted->z;
    SubtractFromVec(vec, copy);
}

static inline void AddCopyToVec(Vec3 *vec, const Vec3 &value) {
    Vec3 copy;
    copy = value;
    AddToVec(vec, copy);
}

#include "registers.h"
#include "Math/sin_cos.h"

void RotateVecZ(Vec3 *vec, s32 angle);
void RotateVecY(Vec3 *vec, s32 angle);
s32 GetVecLengthSquared(Vec3 *vec);
void NormalizePair(s32 *first, s32 *second);

Vec3 *NormalizeVecXZ(Vec3 *vec);
Vec3 *NormalizeVecXY(Vec3 *vec);

Vec3 *ResizeVec(Vec3 *vec, s32 length);

BOOL IsZeroVec(Vec3 *vec);
