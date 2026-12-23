#pragma thumb off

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

static char gAnivyPDatName[] = "anivy_p.dat";
static char gLsWaterTDatName[] = "ls_water_t.dat";
static char gLsRainbowPDatName[] = "ls_rainbow_p.dat";
static char gLsRainbowTDatName[] = "ls_rainbow_t.dat";
static char gLsGreenPDatName[] = "ls_green_p.dat";
static char gLsThunderYellowPDatName[] = "ls_thunder_yellow_p.dat";
static char gLsFirePDatName[] = "ls_fire_p.dat";
static char gLsPurpleTDatName[] = "ls_purple_t.dat";
static char gLsGreenTDatName[] = "ls_green_t.dat";
static char gLsThunderPinkTDatName[] = "ls_thunder_pink_t.dat";
static char gAnivyTDatName[] = "anivy_t.dat";
static char gLsThunderPinkPDatName[] = "ls_thunder_pink_p.dat";
static char gLsFireTDatName[] = "ls_fire_t.dat";
static char gLsPurplePDatName[] = "ls_purple_p.dat";
static char gLsThunderPDatName[] = "ls_thunder_p.dat";
static char gLsWaterPDatName[] = "ls_water_p.dat";
static char gLsThunderYellowTDatName[] = "ls_thunder_yellow_t.dat";
s32 gLastPolygonEffectId = 1;
static char gLsThunderTDatName[] = "ls_thunder_t.dat";
#define EFFECT_TEXTURE_COUNT 9
static const char *gEffectTextureNames[EFFECT_TEXTURE_COUNT] = {
    gAnivyTDatName,     gLsWaterTDatName,       gLsFireTDatName,          gLsGreenTDatName,  gLsRainbowTDatName,
    gLsThunderTDatName, gLsThunderPinkTDatName, gLsThunderYellowTDatName, gLsPurpleTDatName,
};
static const char *gEffectPaletteNames[EFFECT_TEXTURE_COUNT] = {
    gAnivyPDatName,     gLsWaterPDatName,       gLsFirePDatName,          gLsGreenPDatName,  gLsRainbowPDatName,
    gLsThunderPDatName, gLsThunderPinkPDatName, gLsThunderYellowPDatName, gLsPurplePDatName,
};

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
