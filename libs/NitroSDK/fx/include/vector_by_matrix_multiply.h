#pragma once

#include "types.h"

#define DOT3_Q12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                                \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird)) >> 12)

// Three rows of three words.
typedef struct MtxFx33 {
    union {
        /* 00 */ Vec3 mRows[3];
        /* 00 */ s32 mElements[9];
    };
} MtxFx33;

#define MUL_Q12_TRUNC(a, b) ((s32) ((s64) (a) * (b) >> 12))

#ifdef __cplusplus
extern "C" {
#endif

void MTX_MultVec33(const Vec3 *vec, const MtxFx33 *mtx, Vec3 *dst);

#ifdef __cplusplus
}
#endif
