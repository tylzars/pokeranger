#include "main/code_020b132c.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"

#pragma thumb off

void SetVec(Vec3 *vec, s32 x, s32 y, s32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

Vec3 *CopyVec(Vec3 *vec, Vec3 *source) {
    vec->x = source->x;
    vec->y = source->y;
    vec->z = source->z;
    return vec;
}

Vec3 *AddToVec(Vec3 *vec, Vec3 *other) {
    VEC_Add(vec, other, vec);
    return vec;
}

Vec3 *SubtractFromVec(Vec3 *vec, Vec3 *other) {
    VEC_Subtract(vec, other, vec);
    return vec;
}

Vec3 *ScaleVec(Vec3 *vec, s32 scale) {
    vec->x = (s32) (((s64) vec->x * scale + 0x800) >> 12);
    vec->y = (s32) (((s64) vec->y * scale + 0x800) >> 12);
    vec->z = (s32) (((s64) vec->z * scale + 0x800) >> 12);
}

Vec3 *DivideVec(Vec3 *vec, s32 divisor) {
    s32 inverse = FX_DivS32(0x1000000, divisor);
    vec->x = (s32) (((s64) vec->x * inverse + 0x800) >> 12);
    vec->y = (s32) (((s64) vec->y * inverse + 0x800) >> 12);
    vec->z = (s32) (((s64) vec->z * inverse + 0x800) >> 12);
    return vec;
}

Vec3 *NormalizeVec(Vec3 *vec) {
    VEC_Normalize(vec, vec);
    return vec;
}
