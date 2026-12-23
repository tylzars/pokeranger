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
    strcpy(path, "/pe/pe_");
    strcat(path, name);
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
        along = MUL_FIXED12_ROUNDED(fraction, progress << 1);
        radius = gSinCosTable[(along << 3 >> 4) * 2];
        index = ((along << 6 & 0xffff) >> 4) * 2;
        firstCosine = gSinCosTable[index + 1];
        firstSine = gSinCosTable[index];
        point->x = MUL_FIXED12_ROUNDED(firstSine, radius);
        point->y = MUL_FIXED12_ROUNDED(firstCosine, radius);
        point->z = along;
        return;
    }
    if (progress < 0xc00) {
        s32 remaining = 0x1000 - (progress - 0x800 << 2);
        s32 turn = ((s64) remaining << 18) + 0x800 >> 12;
        s32 bend = MUL_FIXED12_ROUNDED(turn, fraction);
        radius = gSinCosTable[(fraction << 3 >> 4) * 2];
        index = ((0x40000 - turn + bend & 0xffff) >> 4) * 2;
        sine = gSinCosTable[index];
        cosine = gSinCosTable[index + 1];
        point->x = MUL_FIXED12_ROUNDED(sine, radius);
        point->y = MUL_FIXED12_ROUNDED(cosine, radius);
        point->z = fraction;
        return;
    }
    {
        s32 shifted = progress - 0x3000 & ~3;
        s32 reach;
        index = ((shifted << 6 & 0xffff) >> 4) * 2;
        radius = gSinCosTable[(fraction << 3 >> 4) * 2];
        reach = MUL_FIXED12_ROUNDED(radius, gSinCosTable[index]);
        point->x = MUL_FIXED12_ROUNDED(reach, 0x1000 - shifted);
        point->y = 0;
        point->z = fraction;
    }
}

void UpdatePolygonEffectLifeTimer(PolygonEffect *effect) {
    if (effect->mLifeTimer != 0) {
        effect->mLifeTimer -= 1;
        if (effect->mLifeTimer == 0) {
            RemovePolygonEffect(effect);
        }
    }
}

// Moves a curve beam's effect along the curve and drags its hit areas after it.
void UpdateCurveBeamEffect(PolygonEffect *effect) {
    CurveBeamParams *params;
    CurveBeamParams *hitParams;
    MtxFx33 matrix;
    Vec3 flatDirection;
    Vec3 point;
    Vec3 areaPosition;
    s32 x;
    s32 y;
    s32 z;
    s32 negatedY;
    s32 i;

    u32 frames = effect->mCurveBeamParams.mElapsedFrames;
    if (frames < CURVE_BEAM_FRAME_COUNT) {
        effect->mCurveBeamParams.mElapsedFrames = frames + 1;
    }
    params = &effect->mCurveBeamParams;
    y = params->mEnd.y - params->mStart.y;
    z = params->mEnd.z - params->mStart.z;
    negatedY = -y;
    x = params->mEnd.x - params->mStart.x;
    flatDirection.y = negatedY;
    flatDirection.z = z;
    flatDirection.x = x;
    // The curve is laid from start to end as the screen shows it, with height folded into depth.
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
    ComputeCurveBeamPoint((effect->mCurveBeamParams.mElapsedFrames << 12) / 69, 0x1000, &point);
    MTX_MultVec33(&point, &matrix, &point);
    VEC_Add(&point, &params->mStart, &point);
    SetEffectPos(&effect->mEffectHandle, &point);
    hitParams = &effect->mCurveBeamParams;
    if (hitParams->mUseHitAreas != 0 && gMapMgr->mCurrentMap != NULL) {
        // The hit areas are spread from the start to the effect's point and keep sliding outward.
        for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
            HitArea *area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, hitParams->mHitAreaIds[i]);
            if (area != NULL) {
                area->mFlags |= HIT_AREA_FLAG_ENABLED;
                VEC_Subtract(&point, &params->mStart, &areaPosition);
                VEC_MultAdd(
                    (((i << 12) / POLYGON_EFFECT_HIT_AREA_COUNT) + (effect->mCurveBeamParams.mElapsedFrames << 8)) &
                        0xfff,
                    &areaPosition, &params->mStart, &areaPosition);
                area->mPos.x = areaPosition.x;
                area->mPos.y = areaPosition.y;
                area->mPos.z = areaPosition.z;
            }
        }
    }
}

void UpdateParticleEffect(PolygonEffect *effect) {
    ParticleEffectParams *params = &effect->mParticleParams;
    s32 i;
    RandomState *random = &gMapMgr->mRandom;
    s32 sway;
    s32 fall;

    params->mSpinAngle += RandomBelow(random, 0x100) + 0x300;
    params->mFirstTiltAngle += RandomBelow(random, 0x200) + 0x400;
    params->mSwayAngle += RandomBelow(random, 0x300) + 0x500;
    params->mSecondTiltAngle += RandomBelow(random, 0x400) + 0x700;
    for (i = 0; i < EFFECT_PARTICLE_COUNT; i++) {
        params->mParticles[i].mOffsetX += params->mParticles[i].mVelocityX;
        params->mParticles[i].mOffsetY -= params->mParticles[i].mVelocityY;
        if (params->mParticles[i].mShape != 0) {
            if (params->mParticles[i].mShape == 1) {
                params->mParticles[i].mOffsetY -= 16;
            }
        } else {
            sway = gSinCosTable[(params->mSwayAngle >> 4) * 2];
            params->mParticles[i].mOffsetX += sway >> 8;
            fall = gSinCosTable[(params->mSecondTiltAngle >> 4) * 2 + 1];
            params->mParticles[i].mOffsetY -= ((fall + 0x1800 + RandomSigned(random, 0x800)) << 8) >> 16;
        }
    }
}

void UpdateRepeatingParticleEffect(PolygonEffect *effect) {
    PolygonEffectRef ref;
    u16 *frames = &effect->mRepeatFrames;

    effect->mRepeatFrames += 1;
    if (effect->mRepeatFrames == 20) {
        *frames = 0;
        SpawnParticleEffect(&ref, gPolygonEffectMgr, effect->mCharacter.GetCharacter(), 300);
    }
}

void TurnJaggedBeam(PolygonEffect *effect) {
    JaggedBeamParams *params = &effect->mParams;
    if (params->mHeadingPerFrame == 0) {
        return;
    }
    if (params->mLength >= 0x30000) {
        params->mHeading += params->mHeadingPerFrame;
    }
}

// Steps a jagged beam: growth, flicker, turning, fading near the end and its hit areas.
void UpdateJaggedBeamEffect(PolygonEffect *effect) {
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
    params->mHalfWidth = MUL_FIXED12_ROUNDED(params->mHalfWidth, params->mWidthScale);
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
        // The hit areas sit eight cells apart and creep outward; those past the beam's length are off.
        distance = (params->mElapsedFrames & 7) << 12;
        for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
            HitArea *area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, params->mHitAreaIds[i]);
            if (area != NULL) {
                if (distance >= params->mLength) {
                    area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
                } else {
                    area->mFlags |= HIT_AREA_FLAG_ENABLED;
                    s32 x = params->mStart.x;
                    s32 y = params->mStart.y;
                    s32 z = params->mStart.z;
                    s32 tableIndex = (params->mHeading >> 4) * 2;
                    s32 cosine = gSinCosTable[tableIndex + 1];
                    s32 sine = gSinCosTable[tableIndex];
                    x += MUL_FIXED12_ROUNDED(cosine, distance);
                    z += MUL_FIXED12_ROUNDED(sine, distance);
                    area->mPos.x = x;
                    area->mPos.y = y;
                    area->mPos.z = z;
                    distance += 0x8000;
                }
            }
        }
    }
    params->mElapsedFrames++;
}
