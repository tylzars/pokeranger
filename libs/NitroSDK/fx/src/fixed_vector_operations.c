#include "fixed_vector_operations.h"

// Adds two vectors component by component: sum = a + b.
void VEC_Add(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *sum) {
    sum->x = firstVec->x + secondVec->x;
    sum->y = firstVec->y + secondVec->y;
    sum->z = firstVec->z + secondVec->z;
}

// Subtracts two vectors component by component: difference = a - b.
void VEC_Subtract(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *difference) {
    difference->x = firstVec->x - secondVec->x;
    difference->y = firstVec->y - secondVec->y;
    difference->z = firstVec->z - secondVec->z;
}

// Dot product of two 20.12 vectors, rounded to 20.12.
s32 VEC_DotProduct(const Vec3 *firstVec, const Vec3 *secondVec) {
    return DOT3_Q12_ROUNDED(firstVec->x, secondVec->x, firstVec->y, secondVec->y, firstVec->z, secondVec->z);
}

// Cross product of two 20.12 vectors, rounded to 20.12.
void VEC_CrossProduct(const Vec3 *firstVec, const Vec3 *secondVec, Vec3 *result) {
    s32 resultX;
    s32 resultY;
    s32 resultZ;

    resultX = CROSS2_Q12_ROUNDED(firstVec->y, secondVec->z, firstVec->z, secondVec->y);
    resultY = CROSS2_Q12_ROUNDED(firstVec->z, secondVec->x, firstVec->x, secondVec->z);
    resultZ = CROSS2_Q12_ROUNDED(firstVec->x, secondVec->y, firstVec->y, secondVec->x);
    result->x = resultX;
    result->y = resultY;
    result->z = resultZ;
}

// Length of a vector, from the square root coprocessor.
s32 VEC_Mag(const Vec3 *vec) {
    s64 squared;

    squared = (s64) vec->x * vec->x;
    squared += (s64) vec->y * vec->y;
    squared += (s64) vec->z * vec->z;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = squared << 2;
    while (reg_CP_SQRTCNT & REG_CP_SQRTCNT_BUSY_MASK) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}

// Scales a vector to length 1.0 using the divider and square root coprocessors.
void VEC_Normalize(const Vec3 *src, Vec3 *dst) {
    s64 squared;
    s32 root;
    s64 scale;

    squared = (s64) src->x * src->x;
    squared += (s64) src->y * src->y;
    squared += (s64) src->z * src->z;
    reg_CP_DIVCNT = 2;
    reg_CP_DIV_NUMER = 0x0100000000000000ULL;
    reg_CP_DIV_DENOM = squared;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = squared << 2;
    while (reg_CP_SQRTCNT & REG_CP_SQRTCNT_BUSY_MASK) {
    }
    root = reg_CP_SQRT_RESULT;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    scale = (s64) reg_CP_DIV_RESULT * root;
    dst->x = (scale * src->x + 0x100000000000LL) >> 45;
    dst->y = (scale * src->y + 0x100000000000LL) >> 45;
    dst->z = (scale * src->z + 0x100000000000LL) >> 45;
}

// result = base + vector * scale, with scale in 20.12.
void VEC_MultAdd(s32 scale, const Vec3 *vector, const Vec3 *base, Vec3 *result) {
    result->x = base->x + MUL_FIXED12_NO_ROUND(scale, vector->x);
    result->y = base->y + MUL_FIXED12_NO_ROUND(scale, vector->y);
    result->z = base->z + MUL_FIXED12_NO_ROUND(scale, vector->z);
}

// Distance between two points, from the square root coprocessor.
s32 VEC_Distance(const Vec3 *firstVec, const Vec3 *secondVec) {
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;
    s64 squared;

    deltaX = firstVec->x - secondVec->x;
    squared = (s64) deltaX * deltaX;
    deltaY = firstVec->y - secondVec->y;
    squared += (s64) deltaY * deltaY;
    deltaZ = firstVec->z - secondVec->z;
    squared += (s64) deltaZ * deltaZ;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = squared << 2;
    while (reg_CP_SQRTCNT & REG_CP_SQRTCNT_BUSY_MASK) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}
