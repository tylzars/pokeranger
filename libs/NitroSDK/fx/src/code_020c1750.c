#include "code_020c1750.h"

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
