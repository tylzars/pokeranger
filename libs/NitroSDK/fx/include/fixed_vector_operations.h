#pragma once

#include "types.h"
#include "registers.h"
#include "fixed_divide_and_square_root.h"

#define DOT3_Q12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                        \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      0x800) >>                                                                                                        \
     12)

// The same difference, rounded.
#define CROSS2_Q12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond)                                             \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond) + 0x800) >> 12)

#define CROSS2_Q12_ROUNDED_S64LAST(leftFirst, rightFirst, leftSecond, rightSecond)                                     \
    ((s32) (((s64) (leftFirst) * (rightFirst) - (leftSecond) * (s64) (rightSecond) + 0x800) >> 12))
#define CROSS2_Q12(leftFirst, rightFirst, leftSecond, rightSecond)                                                     \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond)) >> 12)

#ifdef __cplusplus
extern "C" {
#endif

s32 VEC_Distance(const Vec3 *firstVec, const Vec3 *secondVec);
void VEC_MultAdd(s32 scale, const Vec3 *vector, const Vec3 *base, Vec3 *result);
void VEC_Normalize(const Vec3 *src, Vec3 *dst);
s32 VEC_Mag(const Vec3 *vec);
void VEC_CrossProduct(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *result);
fx32 VEC_DotProduct(const Vec3 *firstVec, const Vec3 *secondVec);
void VEC_Subtract(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *difference);
void VEC_Add(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *sum);

#ifdef __cplusplus
}
#endif
