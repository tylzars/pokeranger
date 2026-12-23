#include "Math/vector_length_xz.h"
#include "registers.h"

#pragma thumb off

s32 GetVecLengthXZ(Vec3 *vec) {
    s64 lengthSquared = SQUARE_SUM2(vec->x, vec->z);
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = lengthSquared << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}
