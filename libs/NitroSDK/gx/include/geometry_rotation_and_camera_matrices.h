#pragma once

#include "types.h"
#include "registers.h"
#include "fixed_divide_and_square_root.h"
#include "Graphics/rotation_matrix_mult.h"
#include "vector_by_matrix_multiply.h"

// Four rows of four words.
typedef struct MtxFx44 {
    /* 00 */ Vec4 mRows[4];
} MtxFx44;

// Matrix of three direction vectors and a position.
typedef struct MtxFx43 {
    union {
        /* 00 */ Vec3 mRows[4];
        /* 00 */ MtxFx33 mAxes;
    };
} MtxFx43;

#ifdef __cplusplus
extern "C" {
#endif

void G3_RotZ(fx32 sine, fx32 cosine);
void G3i_LookAt_(const Vec3 *camPos, const Vec3 *camUp, const Vec3 *target, int draw, MtxFx43 *mtx);
void G3i_OrthoW_(s32 top, s32 bottom, s32 left, s32 right, s32 nearPlane, s32 farPlane, s32 scaleW, int draw,
                 MtxFx44 *mtx);
void LoadOrWriteMatrix44(s32 fovSine, s32 fovCosine, s32 aspect, s32 nearPlane, s32 farPlane, s32 scaleW, s32 draw,
                         MtxFx44 *mtx);

#ifdef __cplusplus
}
#endif
