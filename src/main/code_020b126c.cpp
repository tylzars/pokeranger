#include "main/code_020b126c.h"
#include "registers.h"

#pragma thumb off

s32 GetVecLengthXZ(Vec3 *vec) {
    s64 lengthSquared = (s64) vec->x * vec->x + (s64) vec->z * vec->z;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = lengthSquared << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}
