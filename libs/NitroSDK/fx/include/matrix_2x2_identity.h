#pragma once

#include "types.h"

// Two rows of two words.
typedef struct Matrix2x2 {
    /* 00 */ s32 mUnk_00[4];
} Matrix2x2;

#ifdef __cplusplus
extern "C" {
#endif

void MTX_Identity22_(Matrix2x2 *mtx);
void SetScaleMatrix2x2(s32 *a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif
