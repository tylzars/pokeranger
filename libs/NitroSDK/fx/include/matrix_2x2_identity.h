#pragma once

#include "types.h"

// Two rows of two words.
typedef struct Unk020c1404 {
    /* 00 */ s32 mUnk_00[4];
} Unk020c1404;

#ifdef __cplusplus
extern "C" {
#endif

void MTX_Identity22_(Unk020c1404 *mtx);
void SetScaleMatrix2x2(s32 *a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif
