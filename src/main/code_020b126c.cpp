#include "main/code_020b126c.h"
#include "registers.h"

#pragma thumb off

s32 func_020b126c(Vec3 *a) {
    s64 s = (s64) a->x * a->x + (s64) a->z * a->z;
    reg_CP_SQRTCNT = 1;
    reg_CP_SQRT_PARAM = s << 2;
    while (reg_CP_SQRTCNT & 0x8000) {
    }
    return ((s32) reg_CP_SQRT_RESULT + 1) >> 1;
}
