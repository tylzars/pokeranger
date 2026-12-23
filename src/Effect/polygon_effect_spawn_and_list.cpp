#pragma thumb off

#include "Effect/polygon_effect_spawn_and_list.h"

#include "Effect/polygon_effect_kind_updates.h"
#include "Effect/polygon_effect_mgr.h"
#include "Effect/polygon_effect_remove.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "Character/character_mgr.h"
#include "matrix_3x3_basic_3.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "code_020c1750.h"
#include "Effect/effect_position_set.h"
#include "Math/random.h"
#include "Map/map.h"
#include "Effect/polygon_effect_update_and_draw.h"
#include "registers.h"
#include "Graphics/geometry_commands.h"
#include "Effect/jagged_beam_draw.h"
#include "Math/random_below.h"
#include "Effect/polygon_effect_zsort_draw.h"
#include "Effect/effect_mgr.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Collision/hit_area_remove_by_serial.h"
#include "Effect/effect_handle.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Effect/polygon_effect_remove_ref.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Graphics/texture_vram.h"
#include "Collision/hit_area_find.h"
#include "Effect/polygon_effect_free_slot.h"
#include "Collision/hit_area_add.h"
#include "Effect/effect_spawn.h"
#include "Character/character_handle_set.h"
#include "fixed_vector_math_4.h"

static const s16 gBeamJitterByVariant[8] = {
    0x0400, 0x0800, 0x0000, 0x1000, 0x1400, 0x1400, 0x1400, 0x0000,
};

static char gAnivyTDatName[] = "anivy_t.dat";
static char gLsGreenTDatName[] = "ls_green_t.dat";
static char gLsThunderPDatName[] = "ls_thunder_p.dat";
static char gLsRainbowTDatName[] = "ls_rainbow_t.dat";
static char gLsWaterTDatName[] = "ls_water_t.dat";
static char gLsThunderYellowPDatName[] = "ls_thunder_yellow_p.dat";
static char gLsFirePDatName[] = "ls_fire_p.dat";
static char gLsPurpleTDatName[] = "ls_purple_t.dat";
static char gLsWaterPDatName[] = "ls_water_p.dat";
static char gLsThunderPinkPDatName[] = "ls_thunder_pink_p.dat";
static char gAnivyPDatName[] = "anivy_p.dat";
static char gLsThunderPinkTDatName[] = "ls_thunder_pink_t.dat";
static char gLsFireTDatName[] = "ls_fire_t.dat";
static char gLsPurplePDatName[] = "ls_purple_p.dat";
static char gLsRainbowPDatName[] = "ls_rainbow_p.dat";
static char gLsGreenPDatName[] = "ls_green_p.dat";
static char gLsThunderYellowTDatName[] = "ls_thunder_yellow_t.dat";
s32 gLastPolygonEffectId = 1;
static char gLsThunderTDatName[] = "ls_thunder_t.dat";
#define EFFECT_TEXTURE_COUNT 9
static const char *gEffectPaletteNames[EFFECT_TEXTURE_COUNT] = {
    gAnivyPDatName,     gLsWaterPDatName,       gLsFirePDatName,          gLsGreenPDatName,  gLsRainbowPDatName,
    gLsThunderPDatName, gLsThunderPinkPDatName, gLsThunderYellowPDatName, gLsPurplePDatName,
};
static const char *gEffectTextureNames[EFFECT_TEXTURE_COUNT] = {
    gAnivyTDatName,     gLsWaterTDatName,       gLsFireTDatName,          gLsGreenTDatName,  gLsRainbowTDatName,
    gLsThunderTDatName, gLsThunderPinkTDatName, gLsThunderYellowTDatName, gLsPurpleTDatName,
};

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
        radius = SIN_OF_ANGLE(along << 3);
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
        radius = SIN_OF_ANGLE(fraction << 3);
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
        radius = SIN_OF_ANGLE(fraction << 3);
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
            sway = SIN_OF_ANGLE(params->mSwayAngle);
            params->mParticles[i].mOffsetX += sway >> 8;
            fall = COS_OF_ANGLE(params->mSecondTiltAngle);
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

void UpdatePolygonEffect(PolygonEffect *effect) {
    if (effect->mPresent == 0) {
        return;
    }
    switch (effect->mKind) {
        case POLYGON_EFFECT_NONE:
        case POLYGON_EFFECT_WHITE_QUAD:
            break;
        case POLYGON_EFFECT_CURVE_BEAM:
            UpdateCurveBeamEffect(effect);
            UpdatePolygonEffectLifeTimer(effect);
            break;
        case POLYGON_EFFECT_PARTICLES:
            UpdateParticleEffect(effect);
            UpdatePolygonEffectLifeTimer(effect);
            break;
        case POLYGON_EFFECT_PARTICLE_REPEATER:
            UpdateRepeatingParticleEffect(effect);
            UpdatePolygonEffectLifeTimer(effect);
            break;
        case POLYGON_EFFECT_JAGGED_BEAM:
            UpdateJaggedBeamEffect(effect);
            UpdatePolygonEffectLifeTimer(effect);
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

// Draws the beam as a strip of textured pieces along a curve from its start to its end.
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
    params = &effect->mCurveBeamParams;
    deltaY = params->mEnd.y;
    deltaZ = params->mEnd.z - params->mStart.z;
    deltaY -= params->mStart.y;
    deltaY = -deltaY;
    deltaX = params->mEnd.x - params->mStart.x;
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
    deltaZ = params->mStart.z - params->mStart.y;
    reg_G3_MTX_TRANS = params->mStart.x;
    reg_G3_MTX_TRANS = zero;
    reg_G3_MTX_TRANS = deltaZ;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    ComputeCurveBeamPoint((params->mElapsedFrames << 12) / 69, zero, &point);
    MTX_MultVec33(&point, &matrix, &point);
    reg_G3_BEGIN_VTXS = 3;
    for (segment = 1; segment <= 16; segment++) {
        ComputeCurveBeamPoint((params->mElapsedFrames << 12) / 69, segment << 12 >> 4, &nextPoint);
        MTX_MultVec33(&nextPoint, &matrix, &nextPoint);
        // The strip is widened square to the way the curve runs.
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

// Draws each particle as a small tilted, spinning four cornered flake placed around the character.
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
    Character *target;
    s16 brightness;
    u16 color;
    u32 red;
    u32 green;
    u32 blue;

    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    params = &effect->mParticleParams;
    cosTilt2 = COS_OF_ANGLE(params->mSecondTiltAngle);
    sinTilt1 = SIN_OF_ANGLE(params->mFirstTiltAngle);
    cosSpin = COS_OF_ANGLE(params->mSpinAngle);
    sinSpin = SIN_OF_ANGLE(params->mSpinAngle);
    halfCos = cosSpin >> 1;
    halfSin = sinSpin >> 1;
    quarterSin = sinSpin >> 2;
    outline1 = (cosSpin >> 7) * (sinTilt1 >> 7) + 0x400;
    outline2 = (cosSpin >> 7) * (cosTilt2 >> 6);
    for (index = 0; index < EFFECT_PARTICLE_COUNT; index++) {
        reg_G3_MTX_PUSH = 0;
        target = effect->mCharacter.GetCharacter();
        Vec3 position = *target->GetPosition();
        WriteTranslation(position.x + (params->mParticles[index].mOffsetX << 4),
                         position.y + (params->mParticles[index].mOffsetY << 4), position.z + 1);
        WriteScale(params->mParticles[index].mScale, params->mParticles[index].mScale,
                   params->mParticles[index].mScale);
        // The colour pulses with the spin, paler in one half of the turn and darker in the other.
        brightness = FROM_FIXED12(COS_OF_ANGLE(params->mSpinAngle) * 8);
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
                WriteVertex(halfSin, outline1, 0);
                WriteVertexXY(halfCos, -quarterSin);
                WriteVertexXY(-halfSin, -outline1);
                WriteVertexXY(-halfCos, quarterSin);
                break;
            case 1:
                WriteVertex(outline2, halfSin, 0);
                WriteVertexXY(quarterSin, -halfCos);
                WriteVertexXY(-outline2, -halfSin);
                WriteVertexXY(-quarterSin, halfCos);
                break;
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

static inline void WriteBeamTexCoord(s32 texS, s32 texT) {
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(texS >> 8, texT >> 8);
}

static inline void WriteBeamVertex(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(x, y);
    reg_G3_VTX_16 = (u16) z;
}

static inline void WriteBeamVertexXZ(s16 x, s16 z) {
    reg_G3_VTX_XZ = PACK_HALFWORDS_S16(x, z);
}

static inline s32 MultiplyBeamFixed(s32 value, s32 factor) {
    return MUL_FIXED12_ROUNDED(value, factor);
}

static inline s16 GetBeamSin(s32 angle) {
    return SIN_OF_ANGLE(angle);
}

static inline s16 GetBeamCos(s32 angle) {
    return COS_OF_ANGLE(angle);
}

static inline void WriteBeamMatrixPush() {
    reg_G3_MTX_PUSH = 0;
}

static inline void WriteBeamBeginVertices(s32 primitive) {
    reg_G3_BEGIN_VTXS = primitive;
}

static inline void WriteBeamEndVertices() {
    reg_G3_END_VTXS = 0;
}

static inline void WriteBeamMatrixPop(s32 count) {
    reg_G3_MTX_POP = count;
}

// Draws a beam as a chain of textured pieces with randomly offset, jagged joints.
void DrawJaggedBeamEffect(PolygonEffect *effect) {
    JaggedBeamParams *params = &effect->mParams;
    // Seeded from the effect, so the shape stays the same until the seed changes.
    RandomState random(params->mRandomSeed);
    u32 texAddress;
    s32 stepZ;
    s32 lowField;
    u32 plttAddress;
    s32 posX;
    s32 textureIndex;
    s32 one;
    s32 texHeight;
    s32 angle;
    s32 texT;
    s32 posZ;
    s32 midField;
    s32 stepX;
    s16 sideZ;
    s32 highField;
    PolygonEffectMgr *effects;

    lowField = 1;
    texHeight = 16;
    midField = 0;
    highField = 0;
    effects = gPolygonEffectMgr;
    one = 1;

    // Each kind picks its texture and the texture's size settings.
    switch (params->mTextureKind) {
        case 0:
            textureIndex = one;
            break;
        case 2:
            textureIndex = 3;
            break;
        case 1:
            textureIndex = 2;
            texHeight = 32;
            lowField = textureIndex;
            midField = textureIndex;
            highField = one;
            break;
        case 3:
            textureIndex = 4;
            lowField = 2;
            midField = one;
            break;
        case 4:
            textureIndex = 5;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            highField = one;
            break;
        case 5:
        case 6:
            textureIndex = 6;
            highField = one;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            break;
        case 7:
            textureIndex = 8;
            break;
    }
    FindOrLoadEffectTexture(effects, textureIndex, &texAddress, &plttAddress);

    reg_G3_TEXIMAGE_PARAM =
        (texAddress >> 3) | 0xc000000 | (lowField << 20) | (midField << 23) | 0xb0000 | (highField << 29);
    if (params->mFlashing == 0) {
        reg_G3_TEXPLTT_BASE = plttAddress >> 4;
    } else if (params->mTextureKind == 1) {
        reg_G3_TEXPLTT_BASE = GetFlashPlttAddress(effects, 1) >> 4;
    } else {
        reg_G3_TEXPLTT_BASE = GetFlashPlttAddress(effects, 0) >> 4;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x140000c0 | (params->mAlpha << 16);

    s32 texS;
    s16 width;
    s32 length;
    s32 segmentZ;
    s32 dirX;
    s16 sideX;
    s32 rest;
    s32 dirZ;
    u32 roll;
    s32 stepLength;
    s16 jitterZ;
    s16 jitterX;
    posX = params->mStart.x;
    posZ = params->mStart.z;
    jitterX = 0;
    jitterZ = 0;
    width = params->mHalfWidth;
    // The texture scrolls along the beam as time passes.
    texS = ((params->mElapsedFrames << 2) & 0x3f) << 12;
    sideX = MUL_FIXED12_ROUNDED(GetBeamSin(params->mHeading), width);
    sideZ = MultiplyBeamFixed(width, (s16) -GetBeamCos(params->mHeading));
    length = 0x1000;
    dirX = MultiplyBeamFixed(length, GetBeamCos(params->mHeading));
    dirZ = MultiplyBeamFixed(length, GetBeamSin(params->mHeading));
    texT = (texHeight << 12) + 0x800;
    // The first piece narrows to a point at the start.
    WriteBeamMatrixPush();
    WriteBeamBeginVertices(1);
    WriteTranslation(posX, params->mStart.y, posZ);
    WriteBeamTexCoord(texS, -0x800);
    s32 edgeX = sideX;
    s32 edgeZ = sideZ;
    WriteBeamVertex(dirX + edgeX, 0, dirZ + edgeZ);
    WriteBeamTexCoord(texS, texT);
    segmentZ = posZ + dirZ;
    posX += dirX;
    texS -= 0x8000;
    edgeX = -edgeX;
    edgeZ = -edgeZ;
    WriteBeamVertexXZ(dirX + edgeX, dirZ + edgeZ);
    WriteBeamTexCoord(texS, texT);
    WriteBeamVertexXZ(0, 0);
    WriteBeamTexCoord(texS, -0x800);
    WriteBeamVertexXZ(0, 0);
    WriteBeamEndVertices();
    WriteBeamMatrixPop(1);
    // Middle pieces have random lengths.
    while (length < *(s32 *) &params->mLength - 0x2000) {
        roll = RandomBelow(&random, 16);
        stepLength = (roll << 11 >> 4) + 0x1000;
        stepX = MultiplyBeamFixed(GetBeamCos(params->mHeading), stepLength);
        stepZ = MultiplyBeamFixed(GetBeamSin(params->mHeading), stepLength);
        WriteBeamMatrixPush();
        WriteBeamBeginVertices(1);
        WriteTranslation(posX, params->mStart.y, segmentZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertex(sideX + jitterX, 0, sideZ + jitterZ);
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(jitterX - sideX, jitterZ - sideZ);
        texS -= stepLength << 3;
        s16 jitter = (gBeamJitterByVariant[params->mTextureKind] * RandomSigned(&random, 16)) >> 4;
        length += stepLength;
        jitterX = MultiplyBeamFixed(jitter, GetBeamSin(params->mHeading));
        jitterZ = MultiplyBeamFixed(jitter, -GetBeamCos(params->mHeading));
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(stepX + (jitterX - sideX), stepZ + (jitterZ - sideZ));
        WriteBeamTexCoord(texS, -0x800);
        posX += stepX;
        WriteBeamVertexXZ(stepX + (sideX + jitterX), stepZ + (sideZ + jitterZ));
        segmentZ += stepZ;
        WriteBeamEndVertices();
        WriteBeamMatrixPop(1);
    }
    // The last piece narrows to a point at the end.
    rest = params->mLength - length;
    if (rest > 0) {
        angle = params->mHeading;
        stepZ = MultiplyBeamFixed(GetBeamSin(angle), rest);
        WriteBeamMatrixPush();
        WriteBeamBeginVertices(1);
        WriteTranslation(posX, params->mStart.y, segmentZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertex(sideX + jitterX, 0, sideZ + jitterZ);
        WriteBeamTexCoord(texS, texT);
        texS -= rest << 3;
        WriteBeamVertexXZ(jitterX - sideX, jitterZ - sideZ);
        stepX = MultiplyBeamFixed(GetBeamCos(angle), rest);
        WriteBeamTexCoord(texS, texT);
        WriteBeamVertexXZ(stepX, stepZ);
        WriteBeamTexCoord(texS, -0x800);
        WriteBeamVertexXZ(stepX, stepZ);
        WriteBeamEndVertices();
        WriteBeamMatrixPop(1);
    }
}

void PolygonEffect::Draw() {
    switch (mKind) {
        case POLYGON_EFFECT_NONE:
            break;
        case POLYGON_EFFECT_WHITE_QUAD:
            DrawWhiteQuadEffect();
            break;
        case POLYGON_EFFECT_CURVE_BEAM:
            DrawCurveBeamEffect(this);
            break;
        case POLYGON_EFFECT_PARTICLES:
        case POLYGON_EFFECT_PARTICLE_REPEATER:
            break;
        case POLYGON_EFFECT_JAGGED_BEAM:
            DrawJaggedBeamEffect(this);
            break;
    }
}

void AddPolygonEffectToZSort(PolygonEffect *effect) {
    s32 depth;
    if (effect->mKind == POLYGON_EFFECT_CURVE_BEAM || effect->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
        if (effect->mDepthLayer != 1) {
            depth = GetLayerSortDepth(effect->mDepthLayer);
        } else {
            depth = effect->GetPosition()->z;
        }
    } else {
        depth = 0;
    }
    SetZSortPolygonAttr(*effect, 0, 0, 3, 0, 30, 0);
    DrawOrAddZSort(*effect, depth, 3);
}

void DrawPolygonEffectIfParticles(PolygonEffect *effect) {
    if (effect->mKind == POLYGON_EFFECT_PARTICLES) {
        DrawParticleEffect(effect);
    }
}

void RemovePolygonEffect(PolygonEffect *effect) {
    s32 i;

    if (effect->mKind != POLYGON_EFFECT_CURVE_BEAM) {
        if (effect->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
            if (effect->mParams.mUseHitAreas != 0) {
                if (gMapMgr->mCurrentMap != NULL) {
                    for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
                        RequestHitAreaRemovalBySerial(&gMapMgr->mCurrentMap->mHitAreas.mActiveList,
                                                      effect->mParams.mHitAreaIds[i]);
                    }
                }
            }
        }
    } else {
        if (effect->mCurveBeamParams.mUseHitAreas != 0) {
            if (gMapMgr->mCurrentMap != NULL) {
                for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
                    if (effect->mCurveBeamParams.mHitAreaIds[i] != 0) {
                        RequestHitAreaRemovalBySerial(&gMapMgr->mCurrentMap->mHitAreas.mActiveList,
                                                      effect->mCurveBeamParams.mHitAreaIds[i]);
                    }
                }
            }
        }
    }
    StopEffect(&effect->mEffectHandle);
    effect->mPresent = 0;
    effect->mKind = POLYGON_EFFECT_NONE;
}

void SetPolygonEffectRef(PolygonEffectRef *ref, PolygonEffect *effect) {
    ref->mEffect = effect;
    if (effect != NULL) {
        ref->mId = effect->mId;
    } else {
        ref->mId = 0;
    }
}

void RemovePolygonEffectByRef(PolygonEffectRef *ref) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect != NULL) {
        RemovePolygonEffect(effect);
    }
}

PolygonEffectMgr *gPolygonEffectMgr;

BOOL IsCurveBeamComplete(PolygonEffectRef *ref) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect != NULL && effect->mKind == POLYGON_EFFECT_CURVE_BEAM &&
        effect->mCurveBeamParams.mElapsedFrames >= CURVE_BEAM_FRAME_COUNT) {
        return TRUE;
    }
    return FALSE;
}

void SetCurveBeamStart(PolygonEffectRef *ref, Vec3 *start) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect == NULL) {
        return;
    }
    if (effect->mKind != POLYGON_EFFECT_CURVE_BEAM) {
        return;
    }
    effect->mCurveBeamParams.mStart.x = start->x;
    effect->mCurveBeamParams.mStart.y = start->y;
    effect->mCurveBeamParams.mStart.z = start->z;
}

PolygonEffect::PolygonEffect() {
    mId = 0;
    mPresent = FALSE;
    mKind = POLYGON_EFFECT_NONE;
    mEffectHandle.mEmitter = NULL;
    mEffectHandle.mSerial = 0;
    mCharacter.mCharacter = NULL;
}

EffectTextureSlot::EffectTextureSlot() {}

PolygonEffectMgr::PolygonEffectMgr() {
    s32 i;
    gPolygonEffectMgr = this;
    mWhitePaletteData = AllocBlock(32);
    mRedPaletteData = AllocBlock(32);
    for (i = 0; i < EFFECT_TEXTURE_SLOT_COUNT; i++) {
        mTextureSlots[i].mTexelData = AllocBlock(1024);
        mTextureSlots[i].mPaletteData = AllocBlock(32);
        mTextureSlots[i].mTextureIndex = -1;
    }
    InitFlashPalettes(this);
}

PolygonEffectMgr::~PolygonEffectMgr() {
    s32 i;
    for (i = 0; i < EFFECT_TEXTURE_SLOT_COUNT; i++) {
        FreeBlock(mTextureSlots[i].mTexelData);
        FreeBlock(mTextureSlots[i].mPaletteData);
    }
    FreeBlock(mRedPaletteData);
    FreeBlock(mWhitePaletteData);
    gPolygonEffectMgr = NULL;
}

EffectTextureSlot::~EffectTextureSlot() {}

PolygonEffect *FindFreePolygonEffect(PolygonEffect *effects) {
    s32 i;
    for (i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (effects[i].mPresent == 0) {
            return &effects[i];
        }
    }
    return NULL;
}

// Takes a free polygon effect for the beam, with hit areas when hitMask is set; ref gets NULL if none.
void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Character *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength) {
    PolygonEffect *effect;
    CurveBeamParams *words;
    EffectEmitter *emitter;
    Vec3 direction;
    EffectHandle handle;
    HitArea *area;
    HitAreaList *areas;
    s32 index;
    s32 sixth;

    effect = FindFreePolygonEffect(mgr->mEffects);
    if (effect != NULL) {
        gLastPolygonEffectId++;
        if (gLastPolygonEffectId == 0) {
            gLastPolygonEffectId = 1;
        }
        effect->mId = gLastPolygonEffectId;
        effect->mPresent = TRUE;
        effect->mKind = POLYGON_EFFECT_CURVE_BEAM;
        effect->mDepthLayer = 1;
        effect->mLifeTimer = lifetime;
        emitter = NULL;
        effect->mEffectHandle.mEmitter = emitter;
        if (emitter != NULL) {
            effect->mEffectHandle.mSerial = emitter->mSerial;
        } else {
            effect->mEffectHandle.mSerial = 0;
        }
        SetCharacterHandle(&effect->mCharacter, NULL);
        effect->mCurveBeamParams.mStart.x = start->x;
        effect->mCurveBeamParams.mStart.y = start->y;
        effect->mCurveBeamParams.mStart.z = start->z;
        effect->mCurveBeamParams.mEnd.x = end->x;
        effect->mCurveBeamParams.mEnd.y = end->y;
        effect->mCurveBeamParams.mEnd.z = end->z;
        effect->mCurveBeamParams.mMidpoint.x = start->x + ((end->x - start->x) >> 1);
        effect->mCurveBeamParams.mMidpoint.y = start->y + ((end->y - start->y) >> 1);
        effect->mCurveBeamParams.mMidpoint.z = start->z + ((end->z - start->z) >> 1);
        effect->mCurveBeamParams.mElapsedFrames = 0;
        effect->mCurveBeamParams.mSortPosition.x = start->x;
        effect->mCurveBeamParams.mSortPosition.y = start->y;
        effect->mCurveBeamParams.mSortPosition.z = start->z;
        effect->mCurveBeamParams.mSpawnSortPosition.x = effect->mCurveBeamParams.mSortPosition.x;
        effect->mCurveBeamParams.mSpawnSortPosition.y = effect->mCurveBeamParams.mSortPosition.y;
        effect->mCurveBeamParams.mSpawnSortPosition.z = effect->mCurveBeamParams.mSortPosition.z;
        effect->mCurveBeamParams.mAttachedEffectPosition.x = effect->mCurveBeamParams.mSortPosition.x;
        effect->mCurveBeamParams.mAttachedEffectPosition.y = effect->mCurveBeamParams.mSortPosition.y;
        effect->mCurveBeamParams.mAttachedEffectPosition.z = effect->mCurveBeamParams.mSortPosition.z;
        VEC_Subtract(start, end, &direction);
        VEC_Normalize(&direction, &direction);
        effect->mCurveBeamParams.mUnk_08 = direction.x << 1;
        effect->mCurveBeamParams.mUnk_0c = 0;
        effect->mCurveBeamParams.mUnk_10 =
            MUL_FIXED12_ROUNDED(direction.z << 1, direction.x < 0 ? -direction.x : direction.x);
        sixth = direction.x / 6;
        effect->mCurveBeamParams.mUnk_04 = sixth < 0 ? -sixth : sixth;
        words = &effect->mCurveBeamParams;
        effect->mCurveBeamParams.mUseHitAreas = hitMask;
        if (hitMask != 0 && gMapMgr->mCurrentMap != NULL) {
            for (index = 0; index < POLYGON_EFFECT_HIT_AREA_COUNT; index++) {
                areas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
                words->mHitAreaIds[index] = AddHitArea(areas, owner, NULL, NULL, 0x1000, 0x1000, strength);
                if (words->mHitAreaIds[index] != 0) {
                    area = FindHitArea(areas, words->mHitAreaIds[index]);
                    if (area != NULL) {
                        area->mKindBits = typeBits;
                        area->mTargetMask = hitMask;
                    }
                }
            }
        }
        SetEffectHandle(&handle, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x105, owner,
                                             &effect->mCurveBeamParams.mAttachedEffectPosition, 0, 0, 0, hitMask, 0,
                                             EFFECT_END_ANIM_LOOPS));
        effect->mEffectHandle.mEmitter = handle.mEmitter;
        effect->mEffectHandle.mSerial = handle.mSerial;
        UpdatePolygonEffect(effect);
    }
    SetPolygonEffectRef(ref, effect);
}

#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_free_slot.h"
#include "Collision/hit_area_add.h"
#include "Collision/hit_area_find.h"
#include "Character/character_handle_set.h"
#include "Effect/polygon_effect_zsort_draw.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Effect/emitter_alloc.h"
#include "Graphics/vram_upload.h"
#include "File/file_init_and_open.h"
#include "Math/random.h"
#include "Math/random_below.h"
#include "Math/random_next.h"
#include "Menu/menu_screens.h"
#include "Effect/polygon_effect_kind_updates.h"
#include "Effect/polygon_effect_update_and_draw.h"
#include "Character/character_mgr.h"
#include "Map/map_base_and_mgr_parts.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "cpu_copy_fill.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "File/compressible_file.h"
#include "Effect/polygon_effect_remove.h"
#include "Map/map.h"

// Starts an effect that spawns particles round the character at intervals
void SpawnRepeatingParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Character *character, s32 lifetime) {
    PolygonEffect *effect;

    effect = FindFreePolygonEffect(mgr->mEffects);
    if (effect != NULL) {
        gLastPolygonEffectId++;
        if (gLastPolygonEffectId == 0) {
            gLastPolygonEffectId = 1;
        }
        effect->mId = gLastPolygonEffectId;
        effect->mPresent = TRUE;
        effect->mKind = POLYGON_EFFECT_PARTICLE_REPEATER;
        effect->mDepthLayer = 1;
        effect->mLifeTimer = lifetime;
        StoreEffectHandle(&effect->mEffectHandle, NULL);
        SetCharacterHandle(&effect->mCharacter, NULL);
        SetCharacterHandle(&effect->mCharacter, character);
        effect->mRepeatFrames = 0;
    }
    SetPolygonEffectRef(ref, effect);
}

void SpawnParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Character *character, s32 lifetime) {
    PolygonEffect *effect;
    s32 index;
    RandomState *random = &gMapMgr->mRandom;
    effect = FindFreePolygonEffect(mgr->mEffects);
    if (effect != NULL) {
        gLastPolygonEffectId++;
        if (gLastPolygonEffectId == 0) {
            gLastPolygonEffectId = 1;
        }
        effect->mId = gLastPolygonEffectId;
        effect->mPresent = TRUE;
        effect->mKind = POLYGON_EFFECT_PARTICLES;
        effect->mDepthLayer = 1;
        effect->mLifeTimer = lifetime;
        StoreEffectHandle(&effect->mEffectHandle, NULL);
        SetCharacterHandle(&effect->mCharacter, NULL);
        for (index = 0; index < EFFECT_PARTICLE_COUNT; index++) {
            effect->mParticleParams.mParticles[index].mOffsetX = RandomSigned(random, 64) << 6;
            effect->mParticleParams.mParticles[index].mOffsetY = (RandomSigned(random, 64) << 4) + 3584;
            effect->mParticleParams.mParticles[index].mVelocityX = RandomSigned(random, 16);
            effect->mParticleParams.mParticles[index].mVelocityY = RandomSigned(random, 24) + 16;
            effect->mParticleParams.mParticles[index].mScale = RandomBelow(random, 0x1000) + 2048;
            switch (RandomBelow(random, 6)) {
                case 0:
                    effect->mParticleParams.mParticles[index].mColor = 31;
                    break;

                case 1:
                    effect->mParticleParams.mParticles[index].mColor = 992;
                    break;

                case 2:
                    effect->mParticleParams.mParticles[index].mColor = 31744;
                    break;

                case 3:
                    effect->mParticleParams.mParticles[index].mColor = 0x3ff;
                    break;

                case 4:
                    effect->mParticleParams.mParticles[index].mColor = 0x7fe0;
                    break;

                case 5:
                    effect->mParticleParams.mParticles[index].mColor = 0x7c1f;
                    break;

                default:
                    effect->mParticleParams.mParticles[index].mColor = 0x7fff;
                    break;
            }

            effect->mParticleParams.mParticles[index].mShape = 0;
        }

        effect->mParticleParams.mSpinAngle = NextRandom(random);
        effect->mParticleParams.mFirstTiltAngle = NextRandom(random);
        effect->mParticleParams.mSwayAngle = NextRandom(random);
        effect->mParticleParams.mSecondTiltAngle = NextRandom(random);
        SetCharacterHandle(&effect->mCharacter, character);
    }
    SetPolygonEffectRef(ref, effect);
}

void SpawnJaggedBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *position, Vec3 *direction,
                           u8 textureKind, s16 widthScale, Character *owner, s32 typeBits, u16 hitMask, s32 depthLayer,
                           s32 extent, s32 lifetime, s32 strength) {
    PolygonEffect *effect;
    JaggedBeamParams *params;
    Vec3 *noVector = NULL;
    s32 index;
    u32 mask;
    effect = FindFreePolygonEffect(mgr->mEffects);
    if (effect != NULL) {
        gLastPolygonEffectId++;
        if (gLastPolygonEffectId == 0) {
            gLastPolygonEffectId = 1;
        }
        effect->mId = gLastPolygonEffectId;
        effect->mPresent = TRUE;
        effect->mKind = POLYGON_EFFECT_JAGGED_BEAM;
        effect->mDepthLayer = 1;
        effect->mLifeTimer = lifetime;
        StoreEffectHandle(&effect->mEffectHandle, NULL);
        SetCharacterHandle(&effect->mCharacter, NULL);
        SetCharacterHandle(&effect->mCharacter, owner);
        params = &effect->mParams;
        effect->mDepthLayer = depthLayer;
        params->mTextureKind = textureKind;
        params->mElapsedFrames = 0;
        params->mUseHitAreas = hitMask;
        params->mLength = 0;
        params->mHeading = FX_Atan2Idx(direction->z, direction->x);
        params->mLengthPerFrame =
            FX_Sqrt(MUL_FIXED12_ROUNDED(direction->x, direction->x) + MUL_FIXED12_ROUNDED(direction->z, direction->z));
        params->mStart.x = position->x;
        params->mStart.y = position->y;
        params->mStart.z = position->z;
        params->mWidthScale = widthScale;
        params->mHeadingPerFrame = 0;
        if (hitMask != 0 && gMapMgr->mCurrentMap != NULL) {
            mask = hitMask;
            for (index = 0; index < POLYGON_EFFECT_HIT_AREA_COUNT; index++) {
                HitAreaList *areas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
                params->mHitAreaIds[index] = AddHitArea(areas, owner, noVector, noVector, extent, 0x1000, strength);
                HitArea *area = FindHitArea(areas, params->mHitAreaIds[index]);
                if (area != NULL) {
                    area->mKindBits = typeBits;
                    area->mTargetMask = mask;
                }
            }
        }
    }
    SetPolygonEffectRef(ref, effect);
}

Vec3 *PolygonEffect::GetPosition() {
    switch (mKind) {
        case POLYGON_EFFECT_CURVE_BEAM:
            return &mCurveBeamParams.mSortPosition;
        case POLYGON_EFFECT_JAGGED_BEAM:
            return &mParams.mStart;
        default:
            return &mParams.mStart;
    }
}

void UpdatePolygonEffects(PolygonEffectMgr *mgr) {
    for (u32 i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (mgr->mEffects[i].mPresent != 0) {
            UpdatePolygonEffect(&mgr->mEffects[i]);
        }
    }
}

void AddPolygonEffectsToZSort(PolygonEffectMgr *mgr) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    for (u32 i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (mgr->mEffects[i].mPresent != 0) {
            AddPolygonEffectToZSort(&mgr->mEffects[i]);
        }
    }
}

void DrawParticlePolygonEffects(PolygonEffectMgr *mgr) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    for (u32 i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (mgr->mEffects[i].mPresent != 0) {
            DrawPolygonEffectIfParticles(&mgr->mEffects[i]);
        }
    }
}

// VRAM addresses of a texture and its palette; loads them into a slot if no slot holds them
void FindOrLoadEffectTexture(PolygonEffectMgr *mgr, s32 textureIndex, u32 *texAddress, u32 *plttAddress) {
    s32 slot = 2;
    s32 i = 0;
    for (; i < EFFECT_TEXTURE_SLOT_COUNT; i++) {
        s32 heldIndex = mgr->mTextureSlots[i].mTextureIndex;
        if (textureIndex == heldIndex) {
            *texAddress = mgr->mTextureSlots[i].mTexAddress;
            *plttAddress = mgr->mTextureSlots[i].mPlttAddress;
            return;
        }
        if (heldIndex == -1) {
            slot = i;
        }
    }
    CompressibleFile textureFile;
    CompressibleFile paletteFile;
    char path[0x28];
    mgr->mTextureSlots[slot].mTextureIndex = textureIndex;
    InitAndOpenFile(&textureFile, BuildPolygonEffectPath(path, gEffectTextureNames[textureIndex]));
    ReadFileData(&textureFile, mgr->mTextureSlots[slot].mTexelData, 0);
    DC_FlushRange(mgr->mTextureSlots[slot].mTexelData, GetFileDataSize(&textureFile));
    TextureVram *vram = &mgr->mTextureSlots[slot].mVram;
    mgr->mTextureSlots[slot].mTexAddress = UploadVramTexture(vram, 3, mgr->mTextureSlots[slot].mTexelData, 0x400, 0, 0);
    *texAddress = mgr->mTextureSlots[slot].mTexAddress;
    if (IsFileOpen(&textureFile)) {
        FS_CloseFile(&textureFile);
    }
    InitAndOpenFile(&paletteFile, BuildPolygonEffectPath(path, gEffectPaletteNames[textureIndex]));
    ReadFileData(&paletteFile, mgr->mTextureSlots[slot].mPaletteData, 0);
    DC_FlushRange(mgr->mTextureSlots[slot].mPaletteData, 32);
    mgr->mTextureSlots[slot].mPlttAddress = UploadVramPalette(vram, mgr->mTextureSlots[slot].mPaletteData, 32);
    *plttAddress = mgr->mTextureSlots[slot].mPlttAddress;
    if (IsFileOpen(&paletteFile)) {
        FS_CloseFile(&paletteFile);
    }
}

void InitFlashPalettes(PolygonEffectMgr *mgr) {
    vu32 white = 0x7fff7fff;
    MIi_CpuClearFast(white, mgr->mWhitePaletteData, 32);
    mgr->mWhitePlttAddress = UploadVramPalette(mgr->mFlashVram, mgr->mWhitePaletteData, 32);
    vu32 red = 0x00570057;
    MIi_CpuClearFast(red, mgr->mRedPaletteData, 32);
    mgr->mRedPlttAddress = UploadVramPalette(&mgr->mFlashVram[1], mgr->mRedPaletteData, 32);
}

u32 GetFlashPlttAddress(PolygonEffectMgr *mgr, s32 index) {
    return (&mgr->mWhitePlttAddress)[index];
}

PolygonEffect *FindPolygonEffectById(PolygonEffect *effects, s32 effectId) {
    u32 i;
    for (i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (effectId == effects[i].mId && effects[i].mPresent != 0) {
            return &effects[i];
        }
    }
    return NULL;
}

void RemoveAllPolygonEffects(PolygonEffectMgr *mgr) {
    for (u32 i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (mgr->mEffects[i].mPresent != 0) {
            RemovePolygonEffect(&mgr->mEffects[i]);
        }
    }
}
