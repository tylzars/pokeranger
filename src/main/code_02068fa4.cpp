#include "main/code_02068fa4.h"
#include "main/code_02067a20.h"
#include "main/code_02067d10.h"
#include "main/code_02066e28.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_02003260.h"
#include "matrix_3x3_basic_3.h"
#include "main/code_020346f0.h"
#include "code_020c1750.h"
#include "main/code_0206ec18.h"
#include "main/code_020b2bb8.h"
#include "main/code_02047210.h"

#pragma thumb off

char *BuildPolygonEffectPath(char *path, const char *name) {
    func_020d59ac(path, "/pe/pe_");
    func_020d5918(path, name);
    return path;
}

// A point on a curve beam: progress picks the beam's stage, fraction the place along it
void ComputeCurveBeamPoint(s32 progress, s32 fraction, Vec3 *point) {
    s32 along;
    s32 radius;
    s32 index;
    s16 sine;
    s16 firstCosine;
    s16 cosine;
    s64 firstSine;
    if (progress < 0x800) {
        along = (s64) fraction * (progress << 1) + 0x800 >> 12;
        radius = gSinCosTable[(along << 3 >> 4) * 2];
        index = ((along << 6 & 0xffff) >> 4) * 2;
        firstCosine = gSinCosTable[index + 1];
        firstSine = (s64) gSinCosTable[index];
        point->x = firstSine * radius + 0x800 >> 12;
        point->y = (s64) firstCosine * radius + 0x800 >> 12;
        point->z = along;
        return;
    }
    if (progress < 0xc00) {
        s32 remaining = 0x1000 - (progress - 0x800 << 2);
        s32 turn = ((s64) remaining << 18) + 0x800 >> 12;
        s32 bend = (s64) turn * fraction + 0x800 >> 12;
        radius = gSinCosTable[(fraction << 3 >> 4) * 2];
        index = ((0x40000 - turn + bend & 0xffff) >> 4) * 2;
        sine = gSinCosTable[index];
        cosine = gSinCosTable[index + 1];
        point->x = (s64) sine * radius + 0x800 >> 12;
        point->y = (s64) cosine * radius + 0x800 >> 12;
        point->z = fraction;
        return;
    }
    {
        s32 shifted = progress - 0x3000 & ~3;
        s32 reach;
        index = ((shifted << 6 & 0xffff) >> 4) * 2;
        radius = gSinCosTable[(fraction << 3 >> 4) * 2];
        reach = (s64) radius * gSinCosTable[index] + 0x800 >> 12;
        point->x = (s64) reach * (0x1000 - shifted) + 0x800 >> 12;
        point->y = 0;
        point->z = fraction;
    }
}

void UpdatePolygonEffectLifeTimer(Unk02068fa4 *effect) {
    if (effect->mLifeTimer != 0) {
        effect->mLifeTimer -= 1;
        if (effect->mLifeTimer == 0) {
            RemovePolygonEffect(effect);
        }
    }
}

void UpdateCurveBeamEffect(Unk02068fa4_H *effect) {
    Unk02068fa4_G *params;
    Unk02068fa4_G *hitParams;
    MtxFx33 matrix;
    Vec3 flatDirection;
    Vec3 point;
    Vec3 areaPosition;
    s32 x;
    s32 y;
    s32 z;
    s32 negatedY;
    s32 i;

    u32 frames = effect->mElapsedFrames;
    if (frames < CURVE_BEAM_FRAME_COUNT) {
        effect->mElapsedFrames = frames + 1;
    }
    params = (Unk02068fa4_G *) &effect->mElapsedFrames;
    y = params->mEnd.y - params->mStart.y;
    z = params->mEnd.z - params->mStart.z;
    negatedY = -y;
    x = params->mEnd.x - params->mStart.x;
    flatDirection.y = negatedY;
    flatDirection.z = z;
    flatDirection.x = x;
    matrix.mElements[6] = x;
    matrix.mElements[8] = negatedY + z;
    flatDirection.y = 0;
    VEC_Normalize(&flatDirection, &flatDirection);
    matrix.mElements[0] = -flatDirection.z;
    matrix.mElements[7] = 0;
    matrix.mElements[4] = 0;
    matrix.mElements[3] = 0;
    matrix.mElements[2] = 0;
    matrix.mElements[1] = 0;
    matrix.mElements[5] = 0x1000;
    ComputeCurveBeamPoint(_u32_div_f(effect->mElapsedFrames << 12, 69), 0x1000, &point);
    MTX_MultVec33(&point, &matrix, &point);
    VEC_Add(&point, &params->mStart, &point);
    SetEffectPos(&effect->mEffectHandle, &point);
    hitParams = (Unk02068fa4_G *) &effect->mElapsedFrames;
    if (hitParams->mUseHitAreas != 0 && gMapMgr->mCurrentMap != NULL) {
        for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
            HitArea *area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, hitParams->mHitAreaIds[i]);
            if (area != NULL) {
                area->mFlags |= 1;
                VEC_Subtract(&point, &params->mStart, &areaPosition);
                VEC_MultAdd((((i << 12) / POLYGON_EFFECT_HIT_AREA_COUNT) + (effect->mElapsedFrames << 8)) & 0xfff,
                            &areaPosition, &params->mStart, &areaPosition);
                area->mPosX = areaPosition.x;
                area->mPosY = areaPosition.y;
                area->mPosZ = areaPosition.z;
            }
        }
    }
}

void UpdateParticleEffect(Unk02068fa4_F *effect) {
    Unk02068fa4_C *params = &effect->mParams;
    s32 i;
    RandomState *random = &gMapMgr->mRandom;
    s32 sway;
    s32 fall;

    params->mSpinAngle += RandomBelow(random, 0x100) + 0x300;
    params->mFirstTiltAngle += RandomBelow(random, 0x200) + 0x400;
    params->mSwayAngle += RandomBelow(random, 0x300) + 0x500;
    params->mSecondTiltAngle += RandomBelow(random, 0x400) + 0x700;
    for (i = 0; i < EFFECT_PARTICLE_COUNT; i++) {
        Unk02068fa4_E *particle = (Unk02068fa4_E *) ((u8 *) params + i * 14);
        particle->mOffsetX += particle->mVelocityX;
        particle->mOffsetY -= particle->mVelocityY;
        if (particle->mShape != 0) {
            if (particle->mShape == 1) {
                particle->mOffsetY -= 16;
            }
        } else {
            sway = gSinCosTable[(params->mSwayAngle >> 4) * 2];
            particle->mOffsetX += sway >> 8;
            fall = gSinCosTable[(params->mSecondTiltAngle >> 4) * 2 + 1];
            particle->mOffsetY -= ((fall + 0x1800 + RandomSigned(random, 0x800)) << 8) >> 16;
        }
    }
}

void UpdateRepeatingParticleEffect(Unk020691fc *effect) {
    PolygonEffectRef ref;
    u16 *frames = &effect->mRepeatFrames;

    effect->mRepeatFrames += 1;
    if (effect->mRepeatFrames == 20) {
        *frames = 0;
        SpawnParticleEffect(&ref, gPolygonEffectMgr,
                            (Unk02003260A *) (IsCharacterHandleValid(&effect->mCharacter) ? effect->mCharacter : NULL),
                            300);
    }
}

void TurnJaggedBeam(Unk02068fa4 *effect) {
    JaggedBeamParams *params = &effect->mParams;
    if (params->mHeadingPerFrame == 0) {
        return;
    }
    if (params->mLength >= 0x30000) {
        params->mHeading += params->mHeadingPerFrame;
    }
}

void UpdateJaggedBeamEffect(Unk02068fa4 *effect) {
    JaggedBeamParams *params = &effect->mParams;
    RandomState *random = &gMapMgr->mRandom;
    u16 framesRemaining;
    s32 distance;
    s32 i;

    params->mRandomSeed = NextRandom(random) | 1;
    params->mHalfWidth = 0x1000;
    if (!(params->mElapsedFrames & 1)) {
        params->mHalfWidth += (RandomSigned(random, 16) << 23) >> 16;
    }
    params->mHalfWidth = ((s64) params->mHalfWidth * params->mWidthScale + 0x800) >> 12;
    params->mFlashing = FALSE;
    if (RandomBelow(random, 16) == 0) {
        params->mFlashing = TRUE;
    }
    if (params->mLength < 0x30000) {
        params->mLength += params->mLengthPerFrame;
    }
    params->mAlpha = 30;
    framesRemaining = effect->mLifeTimer;
    if (framesRemaining != 0 && framesRemaining < 16) {
        switch (params->mTextureKind) {
            case 1:
                params->mAlpha = framesRemaining * 2;
                break;
            default:
                params->mHalfWidth = (params->mHalfWidth * framesRemaining) >> 4;
                break;
        }
    }
    TurnJaggedBeam(effect);
    if (params->mUseHitAreas != 0 && gMapMgr->mCurrentMap != NULL) {
        distance = (params->mElapsedFrames & 7) << 12;
        for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
            HitArea *area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, params->mHitAreaIds[i]);
            if (area != NULL) {
                if (distance >= params->mLength) {
                    area->mFlags &= ~1;
                } else {
                    area->mFlags |= 1;
                    s32 x = params->mStartX;
                    s32 y = params->mStartY;
                    s32 z = params->mStartZ;
                    s32 tableIndex = (params->mHeading >> 4) * 2;
                    s32 cosine = gSinCosTable[tableIndex + 1];
                    s32 sine = gSinCosTable[tableIndex];
                    x += MUL_FIXED12_ROUNDED(cosine, distance);
                    z += MUL_FIXED12_ROUNDED(sine, distance);
                    area->mPosX = x;
                    area->mPosY = y;
                    area->mPosZ = z;
                    distance += 0x8000;
                }
            }
        }
    }
    params->mElapsedFrames++;
}
