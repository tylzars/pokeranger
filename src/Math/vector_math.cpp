#include "Math/vector_math.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"
#include "Math/arc_cosine.h"

#pragma thumb off

#pragma optimize_for_size off

// Scales the pair so that its length is one, using the hardware divider and square root together
void NormalizePair(s32 *first, s32 *second) {
    s64 lengthSquared = (s64) *first * *first;
    lengthSquared = (s64) *second * *second + lengthSquared;
    s64 scale;
    s32 length;
    reg_CP_DIVCNT = 2;
    reg_CP_DIV_NUMER = 0x0100000000000000LL;
    reg_CP_DIV_DENOM = lengthSquared;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = lengthSquared << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    length = reg_CP_SQRT_RESULT;
    while (reg_CP_DIVCNT & 0x8000) {
    }
    scale = reg_CP_DIV_RESULT * length;
    *first = (scale * *first + 0x100000000000LL) >> 45;
    *second = (scale * *second + 0x100000000000LL) >> 45;
}

s32 GetVecLengthSquared(Vec3 *vec) {
    return MUL_FIXED12_ROUNDED(vec->z, vec->z) +
           (MUL_FIXED12_ROUNDED(vec->x, vec->x) + MUL_FIXED12_ROUNDED(vec->y, vec->y));
}

void RotateVecY(Vec3 *vec, s32 angle) {
    s32 sinVal;
    s32 cosVal;
    s32 x;
    s32 z;
    sinVal = LookupSin(angle);
    cosVal = LookupCos(angle);
    x = vec->x;
    z = vec->z;
    vec->x = MUL_FIXED12_ROUNDED(x, cosVal) + MUL_FIXED12_ROUNDED(z, sinVal);
    vec->z = MUL_FIXED12_ROUNDED(z, cosVal) - MUL_FIXED12_ROUNDED(x, sinVal);
}

void RotateVecZ(Vec3 *vec, s32 angle) {
    s32 sinVal;
    s32 cosVal;
    s32 x;
    s32 y;
    sinVal = LookupSin(angle);
    cosVal = LookupCos(angle);
    y = vec->y;
    x = vec->x;
    vec->x = MUL_FIXED12_ROUNDED(x, cosVal) - MUL_FIXED12_ROUNDED(y, sinVal);
    vec->y = MUL_FIXED12_ROUNDED(x, sinVal) + MUL_FIXED12_ROUNDED(y, cosVal);
}

void SetVec(Vec3 *vec, s32 x, s32 y, s32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

Vec3 *CopyVec(Vec3 *vec, const Vec3 *source) {
    vec->x = source->x;
    vec->y = source->y;
    vec->z = source->z;
    return vec;
}

Vec3 *AddToVec(Vec3 *vec, const Vec3 &other) {
    VEC_Add(vec, &other, vec);
    return vec;
}

Vec3 *SubtractFromVec(Vec3 *vec, const Vec3 &other) {
    VEC_Subtract(vec, &other, vec);
    return vec;
}

Vec3 *ScaleVec(Vec3 *vec, s32 scale) {
    vec->x = MUL_FIXED12_ROUNDED(vec->x, scale);
    vec->y = MUL_FIXED12_ROUNDED(vec->y, scale);
    vec->z = MUL_FIXED12_ROUNDED(vec->z, scale);
}

Vec3 *DivideVec(Vec3 *vec, s32 divisor) {
    s32 inverse = FX_DivS32(0x1000000, divisor);
    vec->x = MUL_FIXED12_ROUNDED(vec->x, inverse);
    vec->y = MUL_FIXED12_ROUNDED(vec->y, inverse);
    vec->z = MUL_FIXED12_ROUNDED(vec->z, inverse);
    return vec;
}

Vec3 *NormalizeVec(Vec3 *vec) {
    VEC_Normalize(vec, vec);
    return vec;
}

Vec3 *ResizeVec(Vec3 *vec, s32 length) {
    VEC_Normalize(vec, vec);
    ScaleVec(vec, length);
    return vec;
}

Vec3 *NormalizeVecXY(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->y);
    return vec;
}

Vec3 *NormalizeVecXZ(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->z);
    return vec;
}

s32 GetVecLengthXZ(Vec3 *vec) {
    s64 lengthSquared = SQUARE_SUM2(vec->x, vec->z);
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = lengthSquared << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}

BOOL IsZeroVec(Vec3 *vec) {
    return ((vec->z == 0) & ((vec->x == 0) & (vec->y == 0))) != 0 ? TRUE : FALSE;
}

#pragma thumb on
