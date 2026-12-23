#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"

#pragma thumb off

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
