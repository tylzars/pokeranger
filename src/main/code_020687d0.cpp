#include "main/code_020687d0.h"
#include "main/code_02067a20.h"
#include "main/code_02068fa4.h"
#include "main/code_02066e28.h"
#include "registers.h"
#include "matrix_3x3_basic_3.h"

#pragma thumb off

static inline void WriteParticleVertex(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | ((u16) y << 16);
    reg_G3_VTX_16 = (u16) z;
}

static inline void WriteParticleVertexXY(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | ((u16) y << 16);
}

static inline void WriteParticleTranslate(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void WriteParticleScale(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

void UpdatePolygonEffect(PolygonEffect *effect) {
    if (effect->mPresent == 0) {
        return;
    }
    switch (effect->mKind) {
        case POLYGON_EFFECT_NONE:
        case POLYGON_EFFECT_WHITE_QUAD:
            break;
        case POLYGON_EFFECT_CURVE_BEAM:
            UpdateCurveBeamEffect((Unk02068fa4_H *) effect);
            UpdatePolygonEffectLifeTimer((Unk02068fa4 *) effect);
            break;
        case POLYGON_EFFECT_PARTICLES:
            UpdateParticleEffect((Unk02068fa4_F *) effect);
            UpdatePolygonEffectLifeTimer((Unk02068fa4 *) effect);
            break;
        case POLYGON_EFFECT_PARTICLE_REPEATER:
            UpdateRepeatingParticleEffect((Unk020691fc *) effect);
            UpdatePolygonEffectLifeTimer((Unk02068fa4 *) effect);
            break;
        case POLYGON_EFFECT_JAGGED_BEAM:
            UpdateJaggedBeamEffect((Unk02068fa4 *) effect);
            UpdatePolygonEffectLifeTimer((Unk02068fa4 *) effect);
            break;
    }
}

void DrawWhiteQuadEffect(void) {
    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff7fff;
    reg_G3_POLYGON_ATTR = 0x141e00c0;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_XY = 0x7d000000;
    reg_G3_VTX_XY = 0x7d007d00;
    reg_G3_VTX_XY = 0x7d00;
    reg_G3_END_VTXS = 0;
}

void DrawCurveBeamEffect(PolygonEffect *effect) {
    CurveBeamParams *params;
    u32 texAddress;
    u32 plttAddress;
    MtxFx33 matrix;
    Vec3 direction;
    Vec3 point;
    Vec3 nextPoint;
    Vec3 side;
    u32 segment;
    s32 zero = 0;
    s32 deltaY;
    s32 deltaZ;
    s32 deltaX;
    s32 vtxX;
    s32 vtxZ;

    FindOrLoadEffectTexture(gPolygonEffectMgr, 0, &texAddress, &plttAddress);
    reg_G3_TEXIMAGE_PARAM = 0x0c0f0000 | (texAddress >> 3);
    reg_G3_TEXPLTT_BASE = plttAddress >> 4;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    params = OFFSET_PTR(CurveBeamParams, effect, 0x3c);
    deltaY = params->mEndY;
    deltaZ = params->mEndZ - params->mStartZ;
    deltaY -= params->mStartY;
    deltaY = -deltaY;
    deltaX = params->mEndX - params->mStartX;
    direction.y = deltaY;
    direction.x = deltaX;
    direction.z = deltaZ;
    matrix.mElements[6] = deltaX;
    matrix.mElements[8] = direction.y + direction.z;
    direction.y = zero;
    VEC_Normalize(&direction, &direction);
    matrix.mElements[0] = -direction.z;
    matrix.mElements[5] = 0x1000;
    matrix.mElements[7] = zero;
    matrix.mElements[4] = zero;
    matrix.mElements[3] = zero;
    matrix.mElements[2] = zero;
    matrix.mElements[1] = zero;
    reg_G3_MTX_PUSH = zero;
    deltaZ = params->mStartZ - params->mStartY;
    reg_G3_MTX_TRANS = params->mStartX;
    reg_G3_MTX_TRANS = zero;
    reg_G3_MTX_TRANS = deltaZ;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    ComputeCurveBeamPoint(_u32_div_f(params->mElapsedFrames << 12, 69), zero, &point);
    MTX_MultVec33(&point, &matrix, &point);
    reg_G3_BEGIN_VTXS = 3;
    for (segment = 1; segment <= 16; segment++) {
        ComputeCurveBeamPoint(_u32_div_f(params->mElapsedFrames << 12, 69), segment << 12 >> 4, &nextPoint);
        MTX_MultVec33(&nextPoint, &matrix, &nextPoint);
        side.x = point.z - nextPoint.z;
        side.z = nextPoint.x - point.x;
        side.y = zero;
        VEC_Normalize(&side, &side);
        side.x >>= 2;
        side.z >>= 2;
        reg_G3_TEXCOORD = zero;
        vtxZ = point.z - side.z << 14 >> 16;
        vtxX = (u16) (point.x - side.x << 14 >> 16);
        reg_G3_VTX_16 = vtxX;
        reg_G3_VTX_16 = (u16) vtxZ;
        reg_G3_TEXCOORD = 0x00800100;
        vtxZ = point.z + side.z << 14 >> 16;
        vtxX = point.x + side.x << 14 >> 16;
        reg_G3_VTX_16 = (u16) vtxX;
        reg_G3_VTX_16 = (u16) vtxZ;
        point.x = nextPoint.x;
        point.y = nextPoint.y;
        point.z = nextPoint.z;
    }

    reg_G3_END_VTXS = zero;
    reg_G3_MTX_POP = 1;
}

void DrawParticleEffect(PolygonEffect *effect) {
    ParticleEffectParams *params;
    s32 index;
    s16 sinSpin;
    s16 cosSpin;
    s16 cosTilt2;
    s16 sinTilt1;
    s16 halfCos;
    s16 halfSin;
    s16 quarterSin;
    s16 outline2;
    s16 outline1;
    Unk02003260A *target;
    s16 brightness;
    u16 color;
    u32 red;
    u32 green;
    u32 blue;

    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    params = OFFSET_PTR(ParticleEffectParams, effect, 0x3c);
    cosTilt2 = gSinCosTable[(params->mSecondTiltAngle >> 4) * 2 + 1];
    sinTilt1 = gSinCosTable[(params->mFirstTiltAngle >> 4) * 2];
    cosSpin = gSinCosTable[(params->mSpinAngle >> 4) * 2 + 1];
    sinSpin = gSinCosTable[(params->mSpinAngle >> 4) * 2];
    halfCos = cosSpin >> 1;
    halfSin = sinSpin >> 1;
    quarterSin = sinSpin >> 2;
    outline1 = (cosSpin >> 7) * (sinTilt1 >> 7) + 0x400;
    outline2 = (cosSpin >> 7) * (cosTilt2 >> 6);
    for (index = 0; index < EFFECT_PARTICLE_COUNT; index++) {
        reg_G3_MTX_PUSH = 0;
        target = IsCharacterHandleValid(&effect->mCharacter) ? effect->mCharacter.mCharacter : NULL;
        Vec3 v = *target->vfunc_130();
        WriteParticleTranslate(v.x + (params->mParticles[index].mOffsetX << 4),
                               v.y + (params->mParticles[index].mOffsetY << 4), v.z + 1);
        WriteParticleScale(params->mParticles[index].mScale, params->mParticles[index].mScale,
                           params->mParticles[index].mScale);
        brightness = (gSinCosTable[(params->mSpinAngle >> 4) * 2 + 1] * 8) >> 12;
        if (brightness > 0) {
            green = (params->mParticles[index].mColor & 0x3e0) ? 31 : brightness;
            red = (params->mParticles[index].mColor & 0x1f) ? 31 : brightness;
            blue = (params->mParticles[index].mColor & 0x7c00) ? 31 : brightness;
            color = red | (green << 5) | (blue << 10);
        } else {
            green = (params->mParticles[index].mColor & 0x3e0) ? brightness + 31 : 0;
            red = (params->mParticles[index].mColor & 0x1f) ? brightness + 31 : 0;
            blue = (params->mParticles[index].mColor & 0x7c00) ? brightness + 31 : 0;
            color = red | (green << 5) | (blue << 10);
        }
        reg_G3_DIF_AMB = color | (color << 16) | 0x8000;
        reg_G3_SPE_EMI = color | (color << 16);
        reg_G3_BEGIN_VTXS = 1;
        switch (params->mParticles[index].mShape) {
            case 0:
                WriteParticleVertex(halfSin, outline1, 0);
                WriteParticleVertexXY(halfCos, -quarterSin);
                WriteParticleVertexXY(-halfSin, -outline1);
                WriteParticleVertexXY(-halfCos, quarterSin);
                break;
            case 1:
                WriteParticleVertex(outline2, halfSin, 0);
                WriteParticleVertexXY(quarterSin, -halfCos);
                WriteParticleVertexXY(-outline2, -halfSin);
                WriteParticleVertexXY(-quarterSin, halfCos);
                break;
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}
