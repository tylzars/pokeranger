#include "Math/normalize_length_and_rotate.h"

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
