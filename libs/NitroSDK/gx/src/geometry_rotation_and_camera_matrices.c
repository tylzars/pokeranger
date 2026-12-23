#include "geometry_rotation_and_camera_matrices.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "dma_and_halfword_copy_and_fill.h"

void LoadOrWriteMatrix44(s32 fovSine, s32 fovCosine, s32 aspect, s32 nearPlane, s32 farPlane, s32 scaleW, s32 draw,
                         MtxFx44 *mtx) {
    vu32 *loadReg;
    s64 twiceNearFar;
    s64 inverseDepth;
    s32 translateZ;
    s32 k;
    s32 j;
    s32 i;
    i = DivideFixed(fovCosine, fovSine);
    if (scaleW != 0x1000) {
        i = i * scaleW / 0x1000;
    }
    reg_CP_DIV_NUMER = (u64) ((u32) i) << 32;
    reg_CP_DIV_DENOM = (u32) aspect;
    if (draw != 0) {
        reg_G3_MTX_MODE = 0;
        loadReg = &reg_G3_MTX_LOAD_4x4;
    }
    if (mtx != 0) {
        mtx->mRows[0].y = 0;
        mtx->mRows[0].z = 0;
        mtx->mRows[0].wComponent = 0;
        mtx->mRows[1].x = 0;
        mtx->mRows[1].z = 0;
        mtx->mRows[1].wComponent = 0;
        mtx->mRows[2].x = 0;
        mtx->mRows[2].y = 0;
        mtx->mRows[2].wComponent = -scaleW;
        mtx->mRows[3].x = 0;
        mtx->mRows[3].y = 0;
        mtx->mRows[3].wComponent = 0;
    }
    j = FX_GetDivResult();
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) (nearPlane - farPlane);
    if (draw != 0) {
        *loadReg = j;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = i;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = 0;
    }
    if (mtx != 0) {
        mtx->mRows[0].x = j;
        mtx->mRows[1].y = i;
    }
    inverseDepth = FX_GetDivResultFx64c();
    if (scaleW != 0x1000) {
        inverseDepth = inverseDepth * scaleW / 0x1000;
    }
    twiceNearFar = (s64) (nearPlane << 1) * farPlane + 0x800 >> 12;
    k = inverseDepth * (farPlane + nearPlane) + 0x80000000 >> 32;
    translateZ = inverseDepth * (s32) twiceNearFar + 0x80000000 >> 32;
    if (draw != 0) {
        *loadReg = k;
        *loadReg = -scaleW;
        *loadReg = 0;
        *loadReg = 0;
        *loadReg = translateZ;
        *loadReg = 0;
    }
    if (mtx != 0) {
        mtx->mRows[2].z = k;
        mtx->mRows[3].z = translateZ;
    }
}

// Builds an orthographic projection matrix from the six edge values, scaled by scaleW. With draw nonzero it sets the
// projection matrix mode and loads the 16 words with the 4x4 load command; with mtx not null it stores them there.
void G3i_OrthoW_(s32 top, s32 bottom, s32 left, s32 right, s32 nearPlane, s32 farPlane, s32 scaleW, int draw,
                 MtxFx44 *mtx) {
    s64 invWidth;
    s64 invHeight;
    s64 invDepth;
    s32 xScale;
    s32 yScale;
    s32 zScale;
    vu32 *fifo;

    FX_InvAsync(right - left);
    if (draw != 0) {
        reg_G3_MTX_MODE = 0;
        fifo = &reg_G3_MTX_LOAD_4x4;
    }
    if (mtx != 0) {
        mtx->mRows[0].y = 0;
        mtx->mRows[0].z = 0;
        mtx->mRows[0].wComponent = 0;
        mtx->mRows[1].x = 0;
        mtx->mRows[1].z = 0;
        mtx->mRows[1].wComponent = 0;
        mtx->mRows[2].x = 0;
        mtx->mRows[2].y = 0;
        mtx->mRows[2].wComponent = 0;
        mtx->mRows[3].wComponent = scaleW;
    }
    invWidth = FX_GetDivResultFx64c();
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) (top - bottom);
    if (scaleW != 0x1000) {
        invWidth = invWidth * scaleW / 0x1000;
    }
    xScale = ((invWidth << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = xScale;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[0].x = xScale;
    }
    invHeight = FX_GetDivResultFx64c();
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) (nearPlane - farPlane);
    if (scaleW != 0x1000) {
        invHeight = invHeight * scaleW / 0x1000;
    }
    yScale = ((invHeight << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = yScale;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[1].y = yScale;
    }
    invDepth = FX_GetDivResultFx64c();
    if (scaleW != 0x1000) {
        invDepth = invDepth * scaleW / 0x1000;
    }
    zScale = ((invDepth << 13) + 0x80000000) >> 32;
    if (draw != 0) {
        *fifo = zScale;
        *fifo = 0;
    }
    if (mtx != 0) {
        mtx->mRows[2].z = zScale;
    }
    {
        s32 negSumLR = -(right + left);
        s32 negSumTB = -(top + bottom);
        s32 sumNF = farPlane + nearPlane;
        s32 xTranslate = (invWidth * negSumLR + 0x80000000) >> 32;
        s32 yTranslate = (invHeight * negSumTB + 0x80000000) >> 32;
        s32 zTranslate = (invDepth * sumNF + 0x80000000) >> 32;
        if (draw != 0) {
            *fifo = xTranslate;
            *fifo = yTranslate;
            *fifo = zTranslate;
            *fifo = scaleW;
        }
        if (mtx != 0) {
            mtx->mRows[3].x = xTranslate;
            mtx->mRows[3].y = yTranslate;
            mtx->mRows[3].z = zTranslate;
        }
    }
}

// Builds a view matrix from the camera position, the up vector and the target. With draw nonzero it sets the position
// vector matrix mode and loads the 12 words with the 4x3 load command; with mtx not null it stores them there.
void G3i_LookAt_(const Vec3 *camPos, const Vec3 *camUp, const Vec3 *target, int draw, MtxFx43 *mtx) {
    Vec3 look;
    Vec3 right;
    Vec3 up;
    s32 transX;
    s32 transY;
    s32 transZ;
    vu32 *fifo;

    look.x = camPos->x - target->x;
    look.y = camPos->y - target->y;
    look.z = camPos->z - target->z;
    VEC_Normalize(&look, &look);
    VEC_CrossProduct(camUp, &look, &right);
    VEC_Normalize(&right, &right);
    VEC_CrossProduct(&look, &right, &up);
    if (draw != 0) {
        reg_G3_MTX_MODE = 2;
        fifo = &reg_G3_MTX_LOAD_4x3;
        *fifo = right.x;
        *fifo = up.x;
        *fifo = look.x;
        *fifo = right.y;
        *fifo = up.y;
        *fifo = look.y;
        *fifo = right.z;
        *fifo = up.z;
        *fifo = look.z;
    }
    transX = -VEC_DotProduct(camPos, &right);
    transY = -VEC_DotProduct(camPos, &up);
    transZ = -VEC_DotProduct(camPos, &look);
    if (draw != 0) {
        *fifo = transX;
        *fifo = transY;
        *fifo = transZ;
    }
    if (mtx != 0) {
        mtx->mRows[0].x = right.x;
        mtx->mRows[0].y = up.x;
        mtx->mRows[0].z = look.x;
        mtx->mRows[1].x = right.y;
        mtx->mRows[1].y = up.y;
        mtx->mRows[1].z = look.y;
        mtx->mRows[2].x = right.z;
        mtx->mRows[2].y = up.z;
        mtx->mRows[2].z = look.z;
        mtx->mRows[3].x = transX;
        mtx->mRows[3].y = transY;
        mtx->mRows[3].z = transZ;
    }
}

void MultRotationX(s32 sine, s32 cosine) {
    reg_G3_MTX_MULT_3x3 = 0x1000;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = cosine;
}

void MultRotationY(s32 sine, s32 cosine) {
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0x1000;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = cosine;
}

void G3_RotZ(s32 sine, s32 cosine) {
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = sine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = -sine;
    reg_G3_MTX_MULT_3x3 = cosine;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0;
    reg_G3_MTX_MULT_3x3 = 0x1000;
}
