#include "Capture/capture_line.h"
#include "Capture/capture_line_class.h"
#include "Sprite/billboard_anim_restart.h"
#include "Character/character_destructors.h"
#include "Graphics/texture_vram.h"
#include "Camera/map_camera_class.h"
#include "Character/script_control_create.h"
#include "Effect/flying_effect.h"
#include "Menu/menu_screens.h"
#include "Sound/sound_mgr.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "File/file_init_and_open.h"
#include "File/compressible_file.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Memory/new_and_block_alloc.h"
#include "Graphics/vram_upload.h"
#include "Camera/camera.h"
#include "Math/vector_arithmetic.h"
#include "Sprite/billboard_get_texture.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Effect/effect_base.h"
#include "File/data_file_cache_release.h"
#include "Sprite/billboard_pool_alloc.h"
#include "File/data_file_cache_instance.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"
#include "Capture/capture_line_fgm.h"
#include "fixed_vector_math.h"
#include "Sprite/anim_player_set.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Map/map.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Math/random.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Graphics/screen_fade.h"
#include "Character/character_handle_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Capture/capture_line_edges_and_touch.h"
#include "Math/random_below.h"
#include "Character/character_mgr.h"
#include "Graphics/rotation_matrix_mult.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Effect/effect_spawn.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Input/input_key_getters.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Collision/hit_area_effect_id.h"
#include "Effect/effect_stop_by_serial.h"
#include "Effect/effect_uniform_scale.h"
#include "Effect/effect_position_set.h"
#include "Effect/effect_alive_test.h"
#include "Math/vector_resize.h"
#include "fixed_vector_math_4.h"
#include "Collision/hit_area_effect_frames.h"
#include "Effect/effect_finishing_test.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Effect/effect_finish_find_by_id_owner.h"
#include "Effect/effect_control_dtor.h"
#include "Menu/hp_gauge.h"
#include "Sprite/capture_and_obj_draw.h"
#include "Capture/capture_line_collision.h"
#include "Pokemon/state_captured.h"
#include "Math/random_next.h"
#include "Graphics/call_queue.h"
#include "Capture/character_loop_count.h"
#include "Capture/anchor_stems.h"
#include "Mode/mode_mgr_classes.h"
#include "Effect/emitter_alloc.h"

inline void Anchor::LoadNormalAnchor(s32 type) {
    char path[32];
    CachedDataFile *file;
    sprintf(path, "anchor/anchor_%s.dat", GetAnchorStem(type));
    file = mDataFileRef->mFile;
    GetDataFileCache();
    if (file) {
        file->mFlags |= DATA_FILE_RELOAD_IN_PLACE;
    }
    LoadEffectBaseFile(this, path);
    file = mDataFileRef->mFile;
    GetDataFileCache();
    if (file) {
        file->mFlags &= ~DATA_FILE_RELOAD_IN_PLACE;
    }
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(*this, mStandDesc);
}

static char *gLineDescNames[18] = {
    "normalObjDesc", "kakutouObjDesc", "dokuObjDesc",   "jimenObjDesc",  "hikouObjDesc", "musiObjDesc",
    "iwaObjDesc",    "ghostObjDesc",   "haganeObjDesc", "honooObjDesc",  "mizuObjDesc",  "denkiObjDesc",
    "kusaObjDesc",   "kooriObjDesc",   "espObjDesc",    "dragonObjDesc", "akuObjDesc",   0,
};
static const s32 gLineCameraBounds[4] = {-0xc00, 0xc00, -0x1000, 0x1000};
static const u16 gLineLoopPalette[16] = {0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff,
                                         0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff};

inline Anchor::Anchor() : EffectBase(0x898, 0) {
    Vec3 position;
    AllocTextureVram(GetBillboardTexture(*this), 0x2800, 0x200);
    SetEffectBasePolygonId(this, 0x15);
    SetEffectBaseAlpha(this, 0x1e);
    LoadNormalAnchor(LINE_TYPE_NORMAL);
    SetVec(&position, 0, 0, 0x800);
    SetBillboardPosition(*this, position);
}

inline LineFlash::LineFlash() : EffectBase("flash.dat") {
    Vec3 position;
    GetBillboardTexture(*this)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    SetEffectBasePolygonId(this, 0x15);
    SetEffectBaseAlpha(this, 0x1e);
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    mHideDesc = FindEffectBaseEntry(this, "hideObjDesc");
    SetBillboardDataAndRestart(*this, mStandDesc);
    SetVec(&position, 0, 0, 0x800);
    SetBillboardPosition(*this, position);
}

// Sets up an empty line: a flat camera over the screen, the pictures of every line type and cleared buffers.
CaptureLine::CaptureLine()
    : mLineDat(0), mHeadIndex(-1), mPrevHeadIndex(-1), mLength(0), mLengthUnit(0xb000), mLengthLimit(100),
      mLoopIndex(0), mLoopCount(5), mTouchDown(0), mTouchPressed(0), mTouchReleased(0), mLineDropped(0), mPrevTouchX(0),
      mPrevTouchY(0), mTouchMoveLevel(0), mHitStrength(0), mFlashTimer(0), mNoHitTimer(0), mHitScreenPos(0, 0, 0),
      mHitMapPos(0, 0, 0), mNeedsAllAtOnce(0), mMaxCapturedAtOnce(0), mMultiCaptureCount(0), mTotalLength(0),
      mParticleSearchStartIndex(0), mTailPos(0, 0, 0x400), mUnk_dd48(0), mUnk_dd4c(0), mLastEffectPos(-100, -100, 0),
      mUnk_dd5c(0) {
    Vec3 cameraPos;
    Vec3 cameraTarget;
    DataFile dataFile;
    CompressibleFile file;
    s32 i;
    mHikouPointCount = 0;
    mIwaCharge = 0;
    mMusiCharge = 0;
    mMizuVelocity.x = mMizuVelocity.y = mMizuVelocity.z = 0;
    mIwaVelocity.x = mIwaVelocity.y = mIwaVelocity.z = 0;
    mMusiVelocity.x = mMusiVelocity.y = mMusiVelocity.z = 0;
    mQueuedTypeCount = 0;
    mTypeTimerEnabled = 1;
    mAddedLength = 0;
    mTextureScroll = 0;
    mUpdateFrames = 0;
    mTouchFrames = 0;
    mMosaicTimer = 0;
    mUnk_e3b0 = 2;
    mUnk_e3b4 = 3;
    mUnk_e3b8 = 0;
    mUnk_e3bc = 0;
    mUseAntiAlias = 1;
    mUsePolygonIds = 0;
    mUnk_e3c8 = 4;
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = gLineCameraBounds[0];
    mCamera.mBottom = gLineCameraBounds[1];
    mCamera.mFovSinOrLeft = gLineCameraBounds[2];
    mCamera.mFovCosOrRight = gLineCameraBounds[3];
    SetVec(&cameraPos, 0, 0, 0x1000);
    SetCameraPosition(&mCamera, &cameraPos);
    SetVec(&cameraTarget, 0, 0, 0);
    CopyPosition(&mCamera.mLookAt, &cameraTarget);
    InitAndOpenFile(&file, "line.dat");
    mLineDat = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, mLineDat, 0);
    DC_FlushRange(mLineDat, GetFileDataSize(&file));
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, mLineDat, GetFileDataSize(&file));
    for (i = 0; i < 18; i++) {
        mTypeDescs[i] = gLineDescNames[i] ? (ObjDescEntry *) FindDataFileEntry(&dataFile, gLineDescNames[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (mTypeDescs[i]) {
            UploadVramPalette(&mTextures[i], mTypeDescs[i]->mPalette->mColors, mTypeDescs[i]->mPalette->mSize);
            UploadVramTexture(&mTextures[i], 3, mTypeDescs[i]->mTextures->mPieces->mData,
                              mTypeDescs[i]->mTextures->mPieces->mSize, 0, 0);
        }
    }
    UploadVramPalette(&mTextures[18], gLineLoopPalette, 0x20);
    mTouchY = 0;
    mTouchX = mTouchY;
    memset(mPoints, 0, 0xc00);
    memset(mLoopPoints, 0, 0x3c00);
    memset(mLoops, 0, 100);
    memset(mLoopedCharacters, 0, 0x78);
    memset(mRepeatLoopCharacters, 0, 0x78);
    memset(mParticles, 0, 0x800);
    memset(&pad_e2c4, 0, 0xec);
    memset(mKooriPoints, 0, 0xc8);
    for (i = 0; i < 5; i++) {
        mLoops[i].mPointCount = -1;
    }
    mAnchor.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mLineFlash.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    reg_G2_BG3CNT |= 0x40;
    mSavedVisiblePlanes = gModeMgr->GetMainVisiblePlanes();
    SetLineType(this, LINE_TYPE_NORMAL, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

static inline Vec3 GetMapViewOrigin(Map *map) {
    Vec3 zero;
    if (map) {
        return map->mOrigin;
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

CaptureLine::~CaptureLine() {
    if (mLineDat) {
        ::operator delete(mLineDat);
    }
    StopLineDrawFgm(this);
}

inline Billboard::~Billboard() {}
inline CaptureNumberMgr::~CaptureNumberMgr() {
    FreeBlock(mMarkFile);
    FreeBlock(mOkFile);
    FreeBlock(mDigitFile);
}

// Gives the newest point's screen position through the camera's ortho extents; FALSE with no line.
BOOL GetLineHeadScreenPos(CaptureLine *line, s32 *screenPos) {
    s32 width;
    s32 height;
    s32 bottom;
    s32 top;
    s32 pointX;
    s32 pointY;
    if (line->mHeadIndex >= 0) {
        width = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovCosOrRight : 0;
        width -= (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovSinOrLeft : 0;
        top = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mAspectOrTop : 0;
        bottom = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mBottom : 0;
        height = top - bottom;
        pointX = line->mPoints[line->mHeadIndex].mSignedX;
        pointY = line->mPoints[line->mHeadIndex].mSignedY;
        pointX = (pointX - 128) << 5;
        pointY = (96 - pointY) << 5;
        screenPos[0] = FX_DivS32((pointX + (width >> 1)) << 8, width);
        screenPos[1] = FX_DivS32((pointY + (height >> 1)) * 192, height);
        return TRUE;
    }
    return FALSE;
}

// Gives the first point's screen position through the camera's ortho extents; FALSE with no line.
BOOL GetLineTailScreenPos(CaptureLine *line, s32 *screenPos) {
    s32 width;
    s32 height;
    s32 bottom;
    s32 top;
    s32 pointX;
    s32 pointY;
    if (line->mHeadIndex >= 0) {
        width = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovCosOrRight : 0;
        width -= (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mFovSinOrLeft : 0;
        top = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mAspectOrTop : 0;
        bottom = (line->mCamera.mProjectionMode == CAMERA_PROJECTION_ORTHO) ? line->mCamera.mBottom : 0;
        height = top - bottom;
        pointX = line->mPoints[0].mSignedX;
        pointY = line->mPoints[0].mSignedY;
        pointX = (pointX - 128) << 5;
        pointY = (96 - pointY) << 5;
        screenPos[0] = FX_DivS32((pointX + (width >> 1)) << 8, width);
        screenPos[1] = FX_DivS32((pointY + (height >> 1)) * 192, height);
        return TRUE;
    }
    return FALSE;
}

Vec3 GetLineTouchMapPos(CaptureLine *line) {
    Vec3 origin;
    Vec3 touchPos;
    origin = GetMapViewOrigin(gMapMgr->mCurrentMap);
    SetVec(&touchPos, origin.x + ((line->mTouchX + 8) << 9), 0, origin.z + ((line->mTouchY + 3) << 9));
    return touchPos;
}

inline s32 LookupFlashPaletteNumber(s32 flashIndex) {
    static const u8 gFlashPaletteNumbers[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    return gFlashPaletteNumbers[flashIndex];
}

inline void LineFlash::SetFlashPaletteRow(s32 flashIndex) {
    mPaletteRow = LookupFlashPaletteNumber(flashIndex);
}

// Changes the type of the line: starts its timer, swaps the anchor and flash pictures and tells the menu.
void SetLineType(CaptureLine *line, s32 type, s32 duration, s32 unread) {
    line->mType = type;
    line->mTypeDuration = duration;
    line->mUnk_e204 = unread;
    // Most types last the given number of seconds; three take the number as it is.
    switch (type) {
        case LINE_TYPE_NORMAL:
            line->mTypeTimer = 0;
            break;
        case LINE_TYPE_KAKUTOU:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_DOKU:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_JIMEN:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_HIKOU:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_MUSI:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_IWA:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_GHOST:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_HAGANE:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_HONOO:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_MIZU:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_DENKI:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_KUSA:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_KOORI:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_ESP:
            line->mTypeTimer = duration;
            break;
        case LINE_TYPE_DRAGON:
            line->mTypeTimer = duration * 60;
            break;
        case LINE_TYPE_AKU:
            line->mTypeTimer = duration;
            break;
        case 17:
            line->mTypeTimer = duration;
            break;
    }
    line->mAnchor.LoadNormalAnchor(line->mType);
    line->mLineFlash.SetFlashPaletteRow(GetLineFlashIndex(line));
    s32 timer = line->mTypeTimer;
    MenuBase *listener = gMenuMgr->mMenu;
    if (listener) {
        listener->SetMenuShownTime(timer);
    }
}

static inline s32 AddBaseSpeed(s32 speed) {
    return speed + 20;
}

void SpawnYellowLineParticles(CaptureLine *line, Vec3 *mapPos) {
    Vec3 origin;
    s16 screenX;
    s16 screenY;
    s32 zero = 0;
    s32 i;
    origin = GetMapViewOrigin(gMapMgr->mCurrentMap);
    screenX = (((mapPos->x - origin.x - 0x1000) >> 9) - 128) << 5;
    screenY = (((mapPos->z - mapPos->y - origin.z - 0x600) >> 9) - 96) << 5;
    for (i = 0; i < 24; i++) {
        s32 sine;
        s32 velocityX;
        s32 velocityY;
        s32 yAngle;
        RandomState *random = &gMapMgr->mRandom;
        s32 xAngle = RandomBelow(random, RADIANS_FULL_TURN);
        RandomState *yRandom;
        sine = LookupSin(xAngle);
        sine *= RandomBelow(random, 20) + 20;
        velocityX = (sine << 4) >> 16;
        yRandom = &gMapMgr->mRandom;
        yAngle = RandomBelow(yRandom, RADIANS_FULL_TURN);
        yAngle = (yAngle < 0) ? -yAngle : yAngle;
        velocityY = RandomBelow(yRandom, 20);
        velocityY = (gSinCosTable[RADIANS_SIN_COS_INDEX(yAngle) + 1] * AddBaseSpeed(velocityY) << 4) >> 16;
        if (SpawnLineParticle(line, LINE_PARTICLE_SPIN_YELLOW, screenX, screenY, velocityX * 2, velocityY * 2, 60) ==
            ~zero) {
            break;
        }
    }
}

// Unlike the yellow ones, these only fly up the screen.
void SpawnCyanLineParticles(CaptureLine *line, Vec3 *mapPos) {
    Vec3 origin;
    s16 screenX;
    s16 screenY;
    s32 zero = 0;
    s32 i;
    origin = GetMapViewOrigin(gMapMgr->mCurrentMap);
    screenX = (mapPos->x - origin.x - 0x1000 >> 9) - 128 << 5;
    screenY = (mapPos->z - mapPos->y - origin.z - 0x600 >> 9) - 96 << 5;
    for (i = 0; i < 24; i++) {
        s32 sine;
        s16 velocityX;
        s32 velocityY;
        s32 yAngle;
        RandomState *random = &gMapMgr->mRandom;
        s32 xAngle = RandomBelow(random, RADIANS_FULL_TURN);
        RandomState *yRandom;
        sine = LookupSin(xAngle);
        sine *= RandomBelow(random, 20) + 20;
        velocityX = sine >> 12;
        yRandom = &gMapMgr->mRandom;
        yAngle = RandomSigned(yRandom, RADIANS_QUARTER_TURN);
        yAngle = (yAngle < 0) ? (-yAngle) : (yAngle);
        velocityY = RandomBelow(yRandom, 20);
        velocityY =
            (s16) -FROM_FIXED12((u32) (gSinCosTable[RADIANS_SIN_COS_INDEX(yAngle) + 1] * AddBaseSpeed(velocityY)));
        if (SpawnLineParticle(line, LINE_PARTICLE_SPIN_CYAN, screenX, screenY, velocityX, velocityY * 3, 60) == ~zero) {
            break;
        }
    }
}

// Spawns the effect of a capture line mode number; numbers without one spawn nothing
void SpawnCaptureLineTypeEffect(CaptureLine *captureLine, Character *character, Vec3 *position, s32 type,
                                s32 duration) {
    s32 effectId = 0;
    switch (type) {
        case LINE_TYPE_DOKU:
            effectId = 0x163;
            break;
        case LINE_TYPE_HIKOU:
            effectId = 0x164;
            break;
        case LINE_TYPE_GHOST:
            effectId = 0x165;
            break;
        case LINE_TYPE_HONOO:
            effectId = 0x166;
            break;
        case LINE_TYPE_MIZU:
            effectId = 0x167;
            break;
        case LINE_TYPE_DENKI:
            effectId = 0x168;
            break;
        case LINE_TYPE_ESP:
            effectId = 0x169;
            break;
        case LINE_TYPE_KUSA:
            effectId = 0x16a;
            break;
        case LINE_TYPE_KOORI:
            effectId = 0x16b;
            break;
        case LINE_TYPE_AKU:
            effectId = 0x16c;
            break;
        case LINE_TYPE_NORMAL:
            effectId = 0x16d;
            break;
    }
    if (effectId != 0) {
        SpawnLineTypeEffect(captureLine, character, effectId, position, type, duration);
    }
}

void RemoveLineCharacter(CaptureLine *line, Character *character) {
    s32 i;
    s32 j;
    Character *emptyLooped = NULL;
    Character *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;

    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != FALSE) {
            Character *current;
            current = entry->mCharacter.GetCharacter();
            if (character == current) {
                SetCharacterHandle(&entry->mCharacter, emptyLooped);
            }
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mRepeatLoopCharacters[j];
        if (IsCharacterHandleValid(repeatEntry) != FALSE) {
            Character *repeatCurrent;
            repeatCurrent = repeatEntry->mCharacter.GetCharacter();
            if (character == repeatCurrent) {
                SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
            }
        }
    }
}

void RemoveAllLineCharacters(CaptureLine *line) {
    s32 i;
    s32 j;
    Character *emptyLooped = NULL;
    Character *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;
    for (i = 0; i < 10; i++) {
        entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != FALSE) {
            Pokemon *character;
            character = entry->mCharacter.GetPokemon();
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, emptyLooped);
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mRepeatLoopCharacters[j];
        if (IsCharacterHandleValid(repeatEntry) != FALSE) {
            SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
        }
    }
}

s32 GetLineLengthLimit(CaptureLine *line) {
    if (line->mType == LINE_TYPE_AKU) {
        return line->mLengthLimit << 1;
    }
    return line->mLengthLimit;
}

#pragma thumb off

// Moves and ages the particles of the line each frame; a spent particle has its slot freed.
void UpdateLineParticles(LineParticle *particles, s32 count) {
    s32 i;
    LineParticle *particle;
    for (i = 0; i < count; i++) {
        switch (particles[i].mKind) {
            case LINE_PARTICLE_BREAK:
            case LINE_PARTICLE_BREAK_WEAK_HIT:
            case LINE_PARTICLE_BREAK_STRONG_HIT:
                particle = &particles[i];
                if (particle->mTimer != 0) {
                    particle->mTimer--;
                    break;
                }
                particle->mSize -= 12;
                if (particle->mSize < 4) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_HIT:
            case LINE_PARTICLE_HIT_WEAK:
            case LINE_PARTICLE_HIT_STRONG:
                particle = &particles[i];
                particle->mSize--;
                if (particle->mSize < 1) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_TIMED:
                particle = &particles[i];
                particle->mTimer--;
                if (particle->mTimer < 1) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_TURN_BACK:
                particle = &particles[i];
                particle->mTimer--;
                // When their time runs out these turn back at half speed and shrink away.
                if (particle->mTimer < 1) {
                    particles[i].mKind = LINE_PARTICLE_RETURN;
                    particle->mVelocityX = -particle->mVelocityX >> 1;
                    particle->mVelocityY = -particle->mVelocityY >> 1;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_RETURN:
                particle = &particles[i];
                particle->mSize -= 8;
                if (particle->mSize < 1) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_SPIN_YELLOW:
                particle = &particles[i];
                particle->mSize -= 12;
                if (particle->mSize < 1) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mAngle += 0x600;
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                break;
            case LINE_PARTICLE_SPIN_CYAN:
                particle = &particles[i];
                particle->mSize -= 12;
                if (particle->mSize < 1) {
                    particles[i].mKind = LINE_PARTICLE_FREE;
                    break;
                }
                particle->mAngle += 0x600;
                particle->mX += particle->mVelocityX;
                particle->mY += particle->mVelocityY;
                particle->mVelocityY += 8;
                break;
        }
    }
}

// Draws each live particle of a capture line as a small shape that depends on its kind.
void DrawLineParticles(LineParticle *particles, s32 count, s32 frame) {
    s32 i;
    s32 posX;
    s32 k;
    s32 firstSin;
    s32 angleIndex;
    s32 thirdAngleIndex;
    s32 secondAngleIndex;
    s32 secondCos;
    s32 secondSin;
    s32 thirdCos;
    s32 thirdSin;
    s32 posY;
    s32 size;
    s32 color;
    s32 kind;
    // Three corners a third of a turn apart, turning with the frame count.
    angleIndex = (frame << 13 & 0xffff) >> 4 << 1;
    secondAngleIndex = ((frame << 13) + 0x5555 & 0xffff) >> 4 << 1;
    thirdAngleIndex = ((frame << 13) + 0xaaaa & 0xffff) >> 4 << 1;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    k = gSinCosTable[angleIndex + 1];
    firstSin = gSinCosTable[angleIndex];
    secondCos = gSinCosTable[secondAngleIndex + 1];
    secondSin = gSinCosTable[secondAngleIndex];
    thirdCos = gSinCosTable[thirdAngleIndex + 1];
    thirdSin = gSinCosTable[thirdAngleIndex];
    for (i = 0; i < count; i++) {
        LineParticle *particle;
        kind = particles[i].mKind;
        if (kind == LINE_PARTICLE_FREE) {
            continue;
        }
        if (kind == LINE_PARTICLE_BREAK && particles[i].mTimer != 0) {
            continue;
        }
        particle = &particles[i];
        posX = particle->mX;
        posY = particle->mY;
        size = particle->mSize;
        color = particle->mColor;
        switch (kind) {
            case LINE_PARTICLE_HIT:
            case LINE_PARTICLE_HIT_WEAK:
            case LINE_PARTICLE_HIT_STRONG:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = color;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = PACK_HALFWORDS(posX, (s16) (posY - size));
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = PACK_HALFWORDS_S16(posX - size, posY + size);
                reg_G3_VTX_XY = PACK_HALFWORDS_S16(posX + size, posY + size);
                reg_G3_END_VTXS = 0;
                break;
            case LINE_PARTICLE_BREAK:
            case LINE_PARTICLE_BREAK_WEAK_HIT:
            case LINE_PARTICLE_BREAK_STRONG_HIT:
            case LINE_PARTICLE_TIMED:
            case LINE_PARTICLE_TURN_BACK:
            case LINE_PARTICLE_RETURN:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = color;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = PACK_HALFWORDS_S16(posX + (s16) (firstSin * size >> 12), posY + (s16) (k * size >> 12));
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY =
                    PACK_HALFWORDS_S16(posX + (s16) (secondSin * size >> 12), posY + (s16) (secondCos * size >> 12));
                reg_G3_VTX_XY =
                    PACK_HALFWORDS_S16(posX + (s16) (thirdSin * size >> 12), posY + (s16) (thirdCos * size >> 12));
                reg_G3_END_VTXS = 0;
                break;
            case LINE_PARTICLE_SPIN_YELLOW:
            case LINE_PARTICLE_SPIN_CYAN:
                angleIndex = (particle->mAngle & 0xffff) >> 4 << 1;
                reg_G3_POLYGON_ATTR = 0x031700c0;
                reg_G3_COLOR = color;
                reg_G3_MTX_PUSH = 0;
                reg_G3_MTX_TRANS = posX;
                reg_G3_MTX_TRANS = posY;
                reg_G3_MTX_TRANS = -1024;
                s32 x = gSinCosTable[angleIndex + 1];
                s32 y = gSinCosTable[angleIndex];
                MultRotationX(y, x);
                MultRotationY(y, x);
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = PACK_HIGH_HALFWORD_S16(-size);
                reg_G3_VTX_16 = 0;
                reg_G3_VTX_XY = PACK_HALFWORDS((s16) -size, size);
                reg_G3_COLOR = 0x7fff;
                reg_G3_VTX_XY = PACK_HALFWORDS(size, size);
                reg_G3_END_VTXS = 0;
                reg_G3_MTX_POP = 1;
                break;
        }
    }
}

// Puts a particle into the next free slot with the size and colour of its kind; -1 when all are taken.
s32 SpawnLineParticle(CaptureLine *line, s32 kind, s16 posX, s16 posY, s16 velocityX, s16 velocityY, u8 timer) {
    s32 i;
    for (i = line->mParticleSearchStartIndex; i < 128; i++) {
        if (line->mParticles[i].mKind == LINE_PARTICLE_FREE) {
            break;
        }
    }
    line->mParticleSearchStartIndex = i;
    if (i >= 128) {
        return -1;
    }
    line->mParticles[i].mKind = kind;
    line->mParticles[i].mX = posX;
    line->mParticles[i].mY = posY;
    line->mParticles[i].mVelocityX = velocityX;
    line->mParticles[i].mVelocityY = velocityY;
    line->mParticles[i].mTimer = timer;
    switch (kind) {
        case LINE_PARTICLE_BREAK:
        case LINE_PARTICLE_BREAK_WEAK_HIT:
        case LINE_PARTICLE_BREAK_STRONG_HIT:
            line->mParticles[i].mVelocityX >>= 1;
            line->mParticles[i].mVelocityY >>= 1;
            line->mParticles[i].mSize = 192;
            switch (kind) {
                case LINE_PARTICLE_BREAK:
                    line->mParticles[i].mColor = 0x7fff;
                    break;
                case LINE_PARTICLE_BREAK_WEAK_HIT:
                    line->mParticles[i].mColor = 0x3ff;
                    break;
                case LINE_PARTICLE_BREAK_STRONG_HIT:
                    line->mParticles[i].mColor = 0x1f;
                    break;
            }
            break;
        case LINE_PARTICLE_HIT:
        case LINE_PARTICLE_HIT_WEAK:
        case LINE_PARTICLE_HIT_STRONG:
            line->mParticles[i].mSize = 64;
            switch (kind) {
                case LINE_PARTICLE_HIT:
                    line->mParticles[i].mColor = 0x7fff;
                    break;
                case LINE_PARTICLE_HIT_WEAK:
                    line->mParticles[i].mColor = 0x3ff;
                    break;
                case LINE_PARTICLE_HIT_STRONG:
                    line->mParticles[i].mColor = 0x1f;
                    break;
            }
            break;
        case LINE_PARTICLE_TIMED:
        case LINE_PARTICLE_TURN_BACK:
            line->mParticles[i].mColor = 0x7fff;
            line->mParticles[i].mSize = 128;
            break;
        case LINE_PARTICLE_SPIN_YELLOW:
        case LINE_PARTICLE_SPIN_CYAN:
            line->mParticles[i].mX += velocityX * RandomBelow(&gMapMgr->mRandom, 8);
            line->mParticles[i].mY += velocityY * RandomBelow(&gMapMgr->mRandom, 8);
            line->mParticles[i].mAngle = NextRandom(&gMapMgr->mRandom);
            line->mParticles[i].mSize = RandomBelow(&gMapMgr->mRandom, 128) + 256;
            if (kind == LINE_PARTICLE_SPIN_YELLOW) {
                line->mParticles[i].mColor = 0x3ff;
            } else {
                line->mParticles[i].mColor = 0x7fe0;
            }
            break;
    }
    return i;
}

void RefreshLineEdgePoints(CaptureLine *line, LinePoint *points, s32 count, s32 halfWidth) {
    s32 i;
    for (i = 0; i < count; i++) {
        SetLineEdgePoints(line, points, i, halfWidth);
    }
}

void RefreshLineLoopDepths(CaptureLine *line) {
    s32 i;
    s32 loop;
    loop = line->mLoopIndex;
    for (i = 0; i < line->mLoopCount; i++) {
        line->mLoops[loop].mDepth = -4096 - (i << 9);
        loop--;
        if (loop < 0) {
            loop = line->mLoopCount - 1;
        }
    }
}

static const u32 gFlashIndexByLineType[18] = {0, 0, 3, 0, 5, 0, 0, 0, 0, 6, 9, 2, 8, 7, 4, 0, 1, 0};

u32 GetLineFlashIndex(CaptureLine *captureLine) {
    return gFlashIndexByLineType[captureLine->mType];
}

// Counts down what is left of the mode, then starts the next queued mode or mode 0
void AdvanceCaptureLineType(CaptureLine *captureLine) {
    s32 i;
    if (captureLine->mType == LINE_TYPE_NORMAL) {
        return;
    }
    if (captureLine->mTypeTimer != 0) {
        if (captureLine->mTypeTimerEnabled != 0) {
            (*(s32 *) &captureLine->mTypeTimer)--;
        }
    }
    if (captureLine->mTypeTimer != 0) {
        return;
    }
    captureLine->mFgmHandles[1].Play(SE_TIMEUP);
    if (captureLine->mQueuedTypeCount > 0) {
        SetLineType(captureLine, captureLine->mQueuedTypes[0].mType, captureLine->mQueuedTypes[0].mDuration, 0);
        captureLine->mQueuedTypeCount--;
        for (i = 0; i < captureLine->mQueuedTypeCount; i++) {
            captureLine->mQueuedTypes[i].mType = captureLine->mQueuedTypes[i + 1].mType;
            captureLine->mQueuedTypes[i].mDuration = captureLine->mQueuedTypes[i + 1].mDuration;
            captureLine->mQueuedTypes[i].mUnk_08[0] = captureLine->mQueuedTypes[i + 1].mUnk_08[0];
            captureLine->mQueuedTypes[i].mUnk_08[1] = captureLine->mQueuedTypes[i + 1].mUnk_08[1];
        }
    } else {
        gModeMgr->HideMenuCapturePokemon(0);
        SetLineType(captureLine, LINE_TYPE_NORMAL, 0, 0);
    }
}

#pragma thumb on

void Map::ApplyLineHitPenalty() {}

void Map::StartDamageEffect(s32 level) {}

void Map::ApplyLineBreakPenalty() {}

#pragma thumb off

// Runs when something hits the line: charges the damage, lets the looped Pokemon react and empties the line.
void BreakCaptureLine(CaptureLine *line) {
    s32 i;
    s32 j;
    s32 k;
    EffectHandle effect;
    EffectHandle secondEffect;
    Vec3 hitPos;
    LineCharacter *entry;
    LineCharacter *otherEntry;
    SpawnLineHitParticles(line);
    if (line->mHitStrength != 0) {
        hitPos = line->mHitMapPos;
        SetEffectHandle(
            &effect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0xbb, NULL, &hitPos, NULL, NULL, 0xffff, 0, 0, 6));
        SetEffectHandle(&secondEffect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0xbc, NULL, &hitPos, NULL, NULL,
                                                   0xffff, 0, 0, 6));
        for (i = 0; i < line->mHitStrength; i++) {
            gMapMgr->mCurrentMap->ApplyLineHitPenalty();
        }
        if (gMapMgr->mCurrentMap != NULL) {
            gMapMgr->mCurrentMap->StartDamageEffect(2);
        }
    } else {
        gMapMgr->mCurrentMap->ApplyLineBreakPenalty();
    }
    SpawnBrokenLineParticles(line);
    for (j = 0; j < 10; j++) {
        entry = &line->mLoopedCharacters[j];
        if (IsCharacterHandleValid(entry) != FALSE) {
            Pokemon *character;
            character = entry->mCharacter.GetPokemon();
            character->ReactToLineBreak();
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, NULL);
        }
    }
    for (k = 0; k < 10; k++) {
        otherEntry = &line->mRepeatLoopCharacters[k];
        if (IsCharacterHandleValid(otherEntry) != FALSE) {
            SetCharacterHandle(&otherEntry->mCharacter, NULL);
        }
    }
    StartLineBreakFgm(line);
    line->mAnchor.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    line->mLineFlash.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    line->mLength = 0;
    line->mHeadIndex = -1;
}

void SpawnLineHitParticles(CaptureLine *line) {
    s32 kind = LINE_PARTICLE_HIT;
    s16 x;
    s16 y;
    s32 i;
    if (line->mHitStrength > 0) {
        if (line->mHitStrength <= 4) {
            kind = LINE_PARTICLE_HIT_WEAK;
        } else {
            kind = LINE_PARTICLE_HIT_STRONG;
        }
    }
    x = (line->mHitScreenPos.x - 128) << 5;
    y = (line->mHitScreenPos.z - 96) << 5;
    for (i = 0; i < 32; i++) {
        s32 velocity;
        s16 velocityX;
        s32 speed;
        s32 velocityY;
        RandomState *random = &gMapMgr->mRandom;
        s32 angle = RandomBelow(random, RADIANS_FULL_TURN);
        RandomState *otherRandom;
        velocity = LookupSin(angle);
        velocity *= RandomBelow(random, 20) + 20;
        velocityX = velocity >> 12;
        otherRandom = &gMapMgr->mRandom;
        velocityY = RandomBelow(otherRandom, RADIANS_FULL_TURN);
        velocityY = (velocityY < 0) ? -velocityY : velocityY;
        speed = RandomBelow(otherRandom, 20);
        velocityY = gSinCosTable[RADIANS_SIN_COS_INDEX(velocityY) + 1];
        velocityY *= speed + 20;
        if (SpawnLineParticle(line, kind, x, y, velocityX, velocityY >> 12, 0) == -1) {
            break;
        }
    }
}

// Scatters particles along a line as it breaks, thrown to its two sides in turn.
void SpawnBrokenLineParticles(CaptureLine *line) {
    s32 walked = 0;
    s32 side = 0;
    s32 i;
    for (i = 1; i <= line->mHeadIndex; i++) {
        s32 nextLength = walked + line->mPoints[i].mLength;
        if (nextLength >= 0x4000) {
            s32 pos = walked;
            walked = nextLength;
            s32 nextMark = 0x4000;
            s32 startX = (s16) ((line->mPoints[i - 1].mSignedX - 128) << 5);
            s32 startY = (s16) ((line->mPoints[i - 1].mSignedY - 96) << 5);
            s32 endX = (s16) ((line->mPoints[i].mSignedX - 128) << 5);
            s32 endY = (s16) ((line->mPoints[i].mSignedY - 96) << 5);
            s32 angle = FX_Atan2(startX - endX, startY - endY);
            s32 sine;
            sine = LookupSin(angle);
            s32 incrementX = -(sine << 5);
            s32 incrementY = -(gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1] << 5);
            s32 x = startX << 12;
            s32 y = startY << 12;
            angle += RADIANS_QUARTER_TURN;
            if ((angle < 0 ? -angle : angle) >= RADIANS_FULL_TURN) {
                angle = angle % RADIANS_FULL_TURN;
            }
            if (angle > RADIANS_HALF_TURN) {
                angle -= RADIANS_FULL_TURN;
            }
            if (angle <= -RADIANS_HALF_TURN) {
                angle += RADIANS_FULL_TURN;
            }
            s32 sideSine;
            sideSine = LookupSin(angle);
            s32 offsetX = -(sideSine << 14) >> 12;
            s32 offsetY = -(LookupCos(angle) << 14) >> 12;
            s32 kind = LINE_PARTICLE_BREAK;
            if (line->mHitStrength > 0) {
                if (line->mHitStrength <= 4) {
                    kind = LINE_PARTICLE_BREAK_WEAK_HIT;
                } else {
                    kind = LINE_PARTICLE_BREAK_STRONG_HIT;
                }
            }
            s32 velocityY = offsetY << 3 >> 12;
            s32 velocityX = offsetX << 3 >> 12;
            s32 otherVelocityY = -offsetY << 3 >> 12;
            s32 otherVelocityX = -offsetX << 3 >> 12;
            while (pos <= nextLength) {
                pos += 0x1000;
                x += incrementX;
                y += incrementY;
                if (pos >= nextMark) {
                    nextMark += 0x4000;
                    walked -= 0x4000;
                    s32 hitDeltaX = line->mHitScreenPos.x - ((x >> 17) + 128);
                    s32 hitDeltaY = line->mHitScreenPos.z - ((y >> 17) + 96);
                    // Particles far from the hit start later, so the break runs along the line.
                    u8 delay = (u16) (FX_Sqrt((hitDeltaX * hitDeltaX + hitDeltaY * hitDeltaY) << 12) >> 12) >> 3;
                    if (side != 0) {
                        if (SpawnLineParticle(line, kind, x + offsetX >> 12, y + offsetY >> 12, velocityX, velocityY,
                                              delay) == -1) {
                            break;
                        }
                    } else {
                        if (SpawnLineParticle(line, kind, x - offsetX >> 12, y - offsetY >> 12, otherVelocityX,
                                              otherVelocityY, delay) == -1) {
                            break;
                        }
                    }
                    if (side == 0) {
                        side = 1;
                    } else {
                        side = 0;
                    }
                }
            }
        } else {
            walked = nextLength;
        }
    }
}

void ReadLineTouchInput(CaptureLine *line) {
    s16 x;
    s16 y;
    line->mTouchPressed = (GetPressedKeys(&gInputMgr->mCaptureLineInput) & KEY_TOUCH) ? TRUE : FALSE;
    line->mTouchReleased = (GetReleasedKeys(&gInputMgr->mCaptureLineInput) & KEY_TOUCH) ? TRUE : FALSE;
    line->mTouchDown = (GetHeldKeys(&gInputMgr->mCaptureLineInput) & KEY_TOUCH) ? TRUE : FALSE;
    y = gInputMgr->mCaptureLineInput.mTouchY;
    x = gInputMgr->mCaptureLineInput.mTouchX;
    if (gModeMgr->IsPointOnCaptureMenu(x, y) != FALSE) {
        if (line->mTouchPressed != FALSE) {
            line->mTouchDown = FALSE;
            line->mTouchPressed = line->mTouchDown;
        }
    }
    if (gMenuMgr->mHp <= 0) {
        line->mTouchDown = FALSE;
        line->mTouchPressed = line->mTouchDown;
    }
    if (line->mTouchDown != FALSE && x >= 0 && x <= 255 && y >= 0 && y <= 191) {
        line->mTouchX = x;
        line->mTouchY = y;
    }
    if (line->mTouchDown != FALSE && line->mTouchPressed == FALSE) {
        line->mTouchFrames++;
        return;
    }
    line->mTouchFrames = 0;
}

void UpdateLineLoops(CaptureLine *line) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (line->mLoops[i].mPointCount > 0) {
            switch (line->mLoops[i].mState) {
                case LINE_LOOP_STATE_NEW:
                    line->mLoops[i].mState = line->mLoops[i].mState + 1;
                    break;
                case LINE_LOOP_STATE_GROW:
                    line->mLoops[i].mHalfWidth += 0x2000;
                    if (line->mLoops[i].mHalfWidth >= 0xc000) {
                        line->mLoops[i].mState++;
                    }
                    RefreshLineEdgePoints(line, line->mLoopPoints[i], line->mLoops[i].mPointCount,
                                          line->mLoops[i].mHalfWidth);
                    line->mLoopPoints[i][line->mLoops[i].mPointCount] = line->mLoopPoints[i][0];
                    break;
                case LINE_LOOP_STATE_SHRINK:
                    line->mLoops[i].mHalfWidth -= 0x2000;
                    if (line->mLoops[i].mHalfWidth <= 0x4000) {
                        line->mLoops[i].mState++;
                    }
                    RefreshLineEdgePoints(line, line->mLoopPoints[i], line->mLoops[i].mPointCount,
                                          line->mLoops[i].mHalfWidth);
                    line->mLoopPoints[i][line->mLoops[i].mPointCount] = line->mLoopPoints[i][0];
                    break;
                case LINE_LOOP_STATE_DIM:
                    line->mLoops[i].mBrightness -= 0x30000;
                    if (line->mLoops[i].mBrightness <= 0x100000) {
                        line->mLoops[i].mState++;
                    }
                    break;
                default:
                    line->mLoops[i].mPointCount = -1;
                    break;
            }
        }
    }
}

// Mizu: water. After 60 frames the effect turns back when it meets effect 138.
void BounceMizuEffect(HitArea *area, HitArea *other) {
    Vec3 reversed;
    Vec3 *velocity;
    if (GetHitEffectAliveFrames(area) >= 60) {
        if (GetHitEffectId(other) == 138) {
            velocity = &area->mVelocity;
            SetVec(&reversed, -velocity->x, -velocity->y, -velocity->z);
            area->mVelocity.x = reversed.x;
            area->mVelocity.y = reversed.y;
            area->mVelocity.z = reversed.z;
        }
    }
}

// The effect of the water line appears at the pen, grows while the pen is held and bursts when it is let go.
void UpdateMizuLine(CaptureLine *line) {
    s32 x = line->mTouchX;
    s32 y = line->mTouchY;
    EffectHandle spawned;
    Vec3 effectPos;
    Vec3 direction;
    Vec3 touchPos;
    s32 size;
    touchPos = GetLineTouchMapPos(line);
    effectPos.x = touchPos.x;
    effectPos.y = touchPos.y;
    effectPos.z = touchPos.z;
    if (line->mType == LINE_TYPE_MIZU) {
        if (line->mHeadIndex >= 1) {
            SetVec(&direction, (x - line->mPoints[line->mHeadIndex - 1].mSignedX) << 9, 0,
                   (y - line->mPoints[line->mHeadIndex - 1].mSignedY) << 9);
            size = VEC_Mag(&direction);
            if (size > 0) {
                if (size < 0x800) {
                    size = 0x800;
                }
                ResizeVec(&direction, size);
            }
            CopyVec(&line->mMizuVelocity, &direction);
        }
        if (line->mTouchPressed != FALSE) {
            effectPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x156);
            SetEffectHandle(&spawned,
                            SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x156, NULL, &effectPos, NULL, NULL, 0xffff,
                                        HIT_AREA_TARGET_OTHER_POKEMON | HIT_AREA_TARGET_HIT_AREA, 0, 6));
            line->mMizuEffect.mEmitter = spawned.mEmitter;
            line->mMizuEffect.mSerial = spawned.mSerial;
            if (IsEffectAlive(&line->mMizuEffect)) {
                SetEffectHitCallbackBySerial(&gMapMgr->mCurrentMap->mEffectMgr, &line->mMizuEffect, BounceMizuEffect);
                SetEffectUniformScale(&line->mMizuEffect, 0x4cc);
            }
        } else if (line->mTouchDown != FALSE) {
            if (IsEffectAlive(&line->mMizuEffect)) {
                if (IsEffectFinishing(&line->mMizuEffect)) {
                    StoreEffectHandle(&line->mMizuEffect, NULL);
                } else if (line->mHeadIndex >= 0) {
                    SetEffectPos(&line->mMizuEffect, &effectPos);
                    size = GetEffectScaleX(&line->mMizuEffect) + 0x5b;
                    if (size > 0x2000) {
                        size = 0x2000;
                    }
                    SetEffectUniformScale(&line->mMizuEffect, size);
                } else {
                    RequestEffectFinish(&line->mMizuEffect);
                    StoreEffectHandle(&line->mMizuEffect, NULL);
                }
            }
        } else {
            SpawnMizuBurst(line, &effectPos, &line->mMizuVelocity);
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    } else {
        SpawnMizuBurst(line, &effectPos, &line->mMizuVelocity);
    }
    IncrementAgedEffectFrames(line, line->mMizuBursts, 6);
}

void SpawnMizuBurst(CaptureLine *line, Vec3 *pos, Vec3 *velocity) {
    s32 scale;
    EffectHandle burst;
    if (IsEffectAlive(&line->mMizuEffect)) {
        if (IsEffectFinishing(&line->mMizuEffect)) {
            StoreEffectHandle(&line->mMizuEffect, NULL);
        } else {
            scale = GetEffectScaleX(&line->mMizuEffect);
            StopEffectBySerial(&gMapMgr->mCurrentMap->mEffectMgr, &line->mMizuEffect);
            StoreEffectHandle(&line->mMizuEffect, NULL);
            pos->y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x157);
            SpawnAgedEffect(&burst, line, 0x157, pos, line->mMizuBursts, 6, velocity, 0x44);
            if (IsEffectAlive(&burst)) {
                SetEffectUniformScale(&burst, scale);
            }
        }
    }
}

// Iwa: rock type line.
void UpdateIwaLine(CaptureLine *line) {
    s32 i;
    s32 length;
    EffectHandle spawned;
    Vec3 direction;
    Vec3 spawnPos;
    Vec3 touchPos;
    s32 x = line->mTouchX;
    s32 y = line->mTouchY;
    if (line->mType == LINE_TYPE_IWA) {
        if (line->mTouchDown != FALSE && line->mHeadIndex >= 1) {
            if (line->mPrevHeadIndex != line->mHeadIndex) {
                SetVec(&direction, (x - line->mPoints[line->mHeadIndex - 1].mSignedX) << 9, 0,
                       (y - line->mPoints[line->mHeadIndex - 1].mSignedY) << 9);
                length = VEC_Mag(&direction);
                if (length > 0) {
                    line->mIwaCharge += length;
                    if (line->mIwaCharge > 0x5000) {
                        line->mIwaCharge = 0x4000;
                    }
                    if (length > 0x1000) {
                        length = 0x1000;
                    }
                    if (length < 0x800) {
                        length = 0x800;
                    }
                    ResizeVec(&direction, length);
                    CopyVec(&line->mIwaVelocity, &direction);
                }
            } else {
                line->mIwaCharge -= 0x1000;
                if (line->mIwaCharge < 0) {
                    line->mIwaCharge = 0;
                }
            }
        } else {
            if (line->mTouchReleased != FALSE && line->mIwaCharge >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&line->mIwaEffects[i]) == FALSE) {
                        touchPos = GetLineTouchMapPos(line);
                        spawnPos.x = touchPos.x;
                        spawnPos.y = touchPos.y;
                        spawnPos.z = touchPos.z;
                        spawnPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x86);
                        SetEffectHandle(&spawned, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x86, NULL, &spawnPos,
                                                              &line->mIwaVelocity, NULL, 0xffff,
                                                              HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
                        line->mIwaEffects[i].mEmitter = spawned.mEmitter;
                        line->mIwaEffects[i].mSerial = spawned.mSerial;
                        break;
                    }
                }
            }
            line->mIwaCharge = 0;
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    } else {
        line->mIwaCharge = 0;
    }
}

// Musi: bug type line.
void UpdateMusiLine(CaptureLine *line) {
    s32 i;
    s32 length;
    EffectHandle spawned;
    Vec3 direction;
    Vec3 spawnPos;
    Vec3 touchPos;
    s32 x = line->mTouchX;
    s32 y = line->mTouchY;
    if (line->mType == LINE_TYPE_MUSI) {
        if (line->mTouchDown != FALSE && line->mHeadIndex >= 1) {
            if (line->mPrevHeadIndex != line->mHeadIndex) {
                SetVec(&direction, (x - line->mPoints[line->mHeadIndex - 1].mSignedX) << 9, 0,
                       (y - line->mPoints[line->mHeadIndex - 1].mSignedY) << 9);
                length = VEC_Mag(&direction);
                if (length > 0) {
                    line->mMusiCharge += length;
                    if (line->mMusiCharge > 0x5000) {
                        line->mMusiCharge = 0x4000;
                    }
                    if (length > 0x1000) {
                        length = 0x1000;
                    }
                    if (length < 0x800) {
                        length = 0x800;
                    }
                    ResizeVec(&direction, length);
                    CopyVec(&line->mMusiVelocity, &direction);
                }
            } else {
                line->mMusiCharge -= 0x1000;
                if (line->mMusiCharge < 0) {
                    line->mMusiCharge = 0;
                }
            }
        } else {
            if (line->mTouchReleased != FALSE && line->mMusiCharge >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&line->mMusiEffects[i]) == FALSE) {
                        touchPos = GetLineTouchMapPos(line);
                        spawnPos.x = touchPos.x;
                        spawnPos.y = touchPos.y;
                        spawnPos.z = touchPos.z;
                        spawnPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x85);
                        SetEffectHandle(&spawned, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x85, NULL, &spawnPos,
                                                              &line->mMusiVelocity, NULL, 0xffff,
                                                              HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
                        line->mMusiEffects[i].mEmitter = spawned.mEmitter;
                        line->mMusiEffects[i].mSerial = spawned.mSerial;
                        break;
                    }
                }
            }
            line->mMusiCharge = 0;
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    } else {
        line->mMusiCharge = 0;
    }
}

void SpawnGhostEffect(CaptureLine *line, Vec3 *pos) {
    s32 i;
    Vec3 spawnPos;
    EffectHandle spawned;
    spawnPos.x = pos->x;
    spawnPos.y = pos->y;
    spawnPos.z = pos->z;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&line->mGhostEffects[i].mEffect) == FALSE) {
            spawnPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x87);
            SetEffectHandle(&spawned, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x87, NULL, &spawnPos, NULL, NULL,
                                                  0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
            line->mGhostEffects[i].mEffect.mEmitter = spawned.mEmitter;
            line->mGhostEffects[i].mEffect.mSerial = spawned.mSerial;
            if (IsEffectAlive(&line->mGhostEffects[i].mEffect)) {
                CopyVec(&line->mGhostEffects[i].mWanderPos, &spawnPos);
                line->mGhostEffects[i].mTimer = 600;
                line->mGhostEffects[i].mUnk_00 = 0;
                break;
            }
        }
    }
}

static inline s32 GetGhostWanderDistance(const Vec3 *wanderPos, const Vec3 *pos) {
    s32 x = wanderPos->x - pos->x;
    s32 z = wanderPos->z - pos->z;
    return FX_Sqrt(MUL_FIXED12_NO_ROUND(x, x) + MUL_FIXED12_NO_ROUND(z, z));
}
// Ghost effects wander toward random points of the screen.
void UpdateGhostLine(CaptureLine *line) {
    s32 i;
    BOOL expired;
    s32 value;
    s32 angle;
    Vec3 *effectPos;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&line->mGhostEffects[i].mEffect)) {
            expired = FALSE;
            effectPos = GetEffectPos(&line->mGhostEffects[i].mEffect);
            if (effectPos) {
                Vec3 pos = *effectPos;
                Vec3 wanderPos;
                line->mGhostEffects[i].mTimer--;
                if (line->mGhostEffects[i].mTimer <= 0) {
                    expired = TRUE;
                } else {
                    if (GetGhostWanderDistance(&line->mGhostEffects[i].mWanderPos, &pos) < 0x800) {
                        Vec3 origin;
                        origin = GetViewOrigin();
                        s32 x = RandomBelow(&gMapMgr->mRandom, 256);
                        value = RandomBelow(&gMapMgr->mRandom, 192);
                        SetVec(&wanderPos, origin.x + ((x + 8) << 9), 0, origin.z + ((value + 3) << 9));
                        CopyVec(&line->mGhostEffects[i].mWanderPos, &wanderPos);
                    }
                    angle = FX_Atan2(pos.x - line->mGhostEffects[i].mWanderPos.x,
                                     pos.z - line->mGhostEffects[i].mWanderPos.z);
                    value = LookupSin(angle);
                    pos.x += -(value << 8) >> 12;
                    pos.z += -(LookupCos(angle) << 8) >> 12;
                    SetEffectPos(&line->mGhostEffects[i].mEffect, &pos);
                }
            }
            if (expired != FALSE) {
                if (IsEffectAlive(&line->mGhostEffects[i].mEffect)) {
                    StopEffectBySerial(&gMapMgr->mCurrentMap->mEffectMgr, &line->mGhostEffects[i].mEffect);
                }
                StoreEffectHandle(&line->mGhostEffects[i].mEffect, NULL);
            }
        }
    }
    if (line->mType == LINE_TYPE_GHOST) {
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
}

// Spawns an effect into a list, stopping the oldest one when the list is full.
void SpawnAgedEffect(EffectHandle *handle, CaptureLine *line, s32 effectId, Vec3 *pos, AgedEffect *effects, s32 count,
                     Vec3 *direction, u16 targetMask) {
    s32 i;
    s32 oldest;
    s32 oldestFrames;
    EffectHandle spawned;
    SetEffectHandle(handle, 0);
    oldest = -1;
    oldestFrames = -1;
    for (i = 0; i < count; i++) {
        if (IsEffectAlive(&effects[i].mEffect) == FALSE) {
            break;
        }
        if (effects[i].mFrames > oldestFrames) {
            oldest = i;
            oldestFrames = effects[i].mFrames;
        }
    }
    if (i >= count && oldest >= 0) {
        StopEffectBySerial(&gMapMgr->mCurrentMap->mEffectMgr, &effects[oldest].mEffect);
        i = oldest;
    }
    if (i < count) {
        SetEffectHandle(&spawned, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, effectId, NULL, pos, direction, NULL,
                                              0xffff, targetMask, 0, 6));
        handle->mEmitter = spawned.mEmitter;
        handle->mSerial = spawned.mSerial;
        effects[i].mEffect.mEmitter = handle->mEmitter;
        effects[i].mEffect.mSerial = handle->mSerial;
        effects[i].mFrames = 0;
    }
}

void IncrementAgedEffectFrames(CaptureLine *line, AgedEffect *effects, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (IsEffectAlive(&effects[i].mEffect)) {
            effects[i].mFrames++;
        }
    }
}

// Kusa: grass type line.
void UpdateKusaLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_KUSA) {
        if (line->mTouchDown != FALSE && line->mPrevHeadIndex != line->mHeadIndex) {
            s16 x = line->mTouchX;
            s16 y = line->mTouchY;
            s32 deltaY = line->mLastEffectPos.y - y;
            s32 deltaX = line->mLastEffectPos.x - x;
            if (FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >= 0x10000) {
                Vec3 effectPos;
                Vec3 touchPos;
                EffectHandle effect;
                line->mLastEffectPos.x = x;
                line->mLastEffectPos.y = y;
                touchPos = GetLineTouchMapPos(line);
                effectPos = touchPos;
                SpawnAgedEffect(&effect, line, 0x8c, &effectPos, line->mKusaEffects, 8, NULL, 4);
            }
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
    IncrementAgedEffectFrames(line, line->mKusaEffects, 8);
}

// Jimen: ground type line.
void UpdateJimenLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_JIMEN) {
        if (line->mTouchDown != FALSE && line->mPrevHeadIndex != line->mHeadIndex) {
            s16 x = line->mTouchX;
            s16 y = line->mTouchY;
            s32 deltaY = line->mLastEffectPos.y - y;
            s32 deltaX = line->mLastEffectPos.x - x;
            if (FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >= 0x10000) {
                Vec3 effectPos;
                Vec3 touchPos;
                EffectHandle effect;
                line->mLastEffectPos.x = x;
                line->mLastEffectPos.y = y;
                touchPos = GetLineTouchMapPos(line);
                effectPos = touchPos;
                SpawnAgedEffect(&effect, line, 0x83, &effectPos, line->mJimenEffects, 10, NULL, 4);
            }
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
    IncrementAgedEffectFrames(line, line->mJimenEffects, 10);
}

// Doku: poison type line.
void UpdateDokuLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_DOKU) {
        if (line->mTouchDown != FALSE && line->mPrevHeadIndex != line->mHeadIndex) {
            s16 x = line->mTouchX;
            s16 y = line->mTouchY;
            s32 deltaY = line->mLastEffectPos.y - y;
            s32 deltaX = line->mLastEffectPos.x - x;
            if (FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >= 0x10000) {
                Vec3 effectPos;
                Vec3 touchPos;
                EffectHandle effect;
                line->mLastEffectPos.x = x;
                line->mLastEffectPos.y = y;
                touchPos = GetLineTouchMapPos(line);
                effectPos = touchPos;
                effectPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x151);
                SpawnAgedEffect(&effect, line, 0x151, &effectPos, line->mDokuEffects, 8, NULL, 4);
            }
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
    IncrementAgedEffectFrames(line, line->mDokuEffects, 8);
}

// Hikou: flying type line.
void UpdateHikouLine(CaptureLine *line) {
    s16 x = line->mTouchX;
    s16 y = line->mTouchY;
    if (line->mType == LINE_TYPE_HIKOU) {
        if (line->mTouchDown != FALSE && line->mHeadIndex >= 1) {
            if (line->mPrevHeadIndex != line->mHeadIndex) {
                line->mHikouPointCount++;
            }
            if (line->mHikouPointCount >= 4) {
                LinePoint *prevPoint;
                Vec3 direction;
                s32 length;
                line->mHikouPointCount = 0;
                prevPoint = (LinePoint *) ((u8 *) &((LinePoint *) line)[line->mHeadIndex - 1] + 0x400);
                SetVec(&direction, (x - prevPoint->mSignedX) << 9, 0, (y - prevPoint->mSignedY) << 9);
                length = VEC_Mag(&direction);
                if (length > 0) {
                    EffectControl *steered;
                    s32 i;
                    line->mLastEffectPos.x = x;
                    line->mLastEffectPos.y = y;
                    if (length > 0x1000) {
                        length = 0x1000;
                    }
                    if (length < 0x800) {
                        length = 0x800;
                    }
                    ResizeVec(&direction, length);
                    steered = FindFirstEffectByIdOwner(&gMapMgr->mCurrentMap->mEffectMgr, 0x84, 0);
                    while (steered != NULL) {
                        SetEffectSteerDirection(steered, &direction, 0x1000U / ((steered->mAliveFrames + 1) << 4));
                        steered = FindNextEffectByIdOwner(&gMapMgr->mCurrentMap->mEffectMgr, 0x84, 0);
                    }
                    for (i = 0; i < 6; i++) {
                        if (IsEffectAlive(&line->mHikouEffects[i]) == FALSE) {
                            Vec3 spawnPos;
                            Vec3 touchPos;
                            EffectHandle spawned;
                            touchPos = GetLineTouchMapPos(line);
                            spawnPos = touchPos;
                            spawnPos.y += GetEffectBaseHitExtent(&gMapMgr->mCurrentMap->mEffectMgr, 0x84);
                            SetEffectHandle(&spawned,
                                            SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x84, NULL, &spawnPos,
                                                        &direction, NULL, 0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
                            line->mHikouEffects[i].mEmitter = spawned.mEmitter;
                            line->mHikouEffects[i].mSerial = spawned.mSerial;
                            break;
                        }
                    }
                }
            }
        } else {
            line->mHikouPointCount = 0;
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    } else {
        line->mHikouPointCount = 0;
    }
}

// Kakutou: fighting type line.
void UpdateKakutouLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_KAKUTOU) {
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
}

// Dragon type line: hits on the line are ignored.
void UpdateDragonLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_DRAGON) {
        line->mNoHitTimer = 10;
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
}

// Denki: electric type line.
void UpdateDenkiLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_DENKI) {
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
}

// Honoo: fire type line.
void UpdateHonooLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_HONOO) {
        if (line->mTouchDown != FALSE && line->mPrevHeadIndex != line->mHeadIndex) {
            s32 deltaX = line->mLastEffectPos.x - line->mTouchX;
            s32 deltaY = line->mLastEffectPos.y - line->mTouchY;
            if (FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >= 0x18000) {
                Vec3 effectPos;
                Vec3 touchPos;
                EffectHandle effect;
                touchPos = GetLineTouchMapPos(line);
                effectPos = touchPos;
                SpawnAgedEffect(&effect, line, 0x162, &effectPos, line->mHonooEffects, 10, NULL, 4);
            }
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
    IncrementAgedEffectFrames(line, line->mHonooEffects, 10);
}

// Koori: ice type line.
void UpdateKooriLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_KOORI) {
        s16 x = line->mTouchX;
        s16 y = line->mTouchY;
        BOOL spawn = FALSE;
        if (line->mTouchDown != FALSE) {
            if (line->mPrevHeadIndex != line->mHeadIndex) {
                s32 deltaX = line->mLastEffectPos.x - x;
                s32 deltaY = line->mLastEffectPos.y - y;
                if (FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >= 0x10000) {
                    line->mLastEffectPos.x = x;
                    line->mLastEffectPos.y = y;
                    spawn = TRUE;
                }
            }
            if ((line->mTouchFrames & 0x3f) == 0) {
                spawn = TRUE;
            }
        }
        if (spawn) {
            Vec3 effectPos;
            Vec3 touchPos;
            EffectHandle effect;
            touchPos = GetLineTouchMapPos(line);
            effectPos = touchPos;
            SetEffectHandle(&effect,
                            SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x15e, NULL, &effectPos, NULL, NULL, 0xffff,
                                        HIT_AREA_TARGET_OTHER_POKEMON | HIT_AREA_TARGET_HIT_AREA, 0, 6));
        }
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
    UpdateKooriPoints(line);
}

// Each point steps toward its end with a jittered heading, leaving effects; once near, it is dropped.
void UpdateKooriPoints(CaptureLine *line) {
    s32 i;
    for (i = 0; i < 10; i++) {
        Vec3 effectPos;
        s32 x;
        s32 z;
        const Vec3 &viewOrigin = GetViewOrigin();
        x = viewOrigin.x;
        z = viewOrigin.z;
        if (line->mKooriPoints[i].mPresent != FALSE) {
            line->mKooriPoints[i].mTimer--;
            if (line->mKooriPoints[i].mTimer <= 0) {
                s32 deltaX;
                s32 deltaY;
                line->mKooriPoints[i].mTimer = 6;
                deltaX = line->mKooriPoints[i].mEndX - line->mKooriPoints[i].mX;
                deltaY = line->mKooriPoints[i].mEndY - line->mKooriPoints[i].mY;
                if (deltaX * deltaX + deltaY * deltaY >= 0x900) {
                    EffectHandle effect;
                    s32 angle = FX_Atan2Idx(deltaX << 12, deltaY << 12);
                    s32 angleIndex = (u16) (angle + RandomSigned(&gMapMgr->mRandom, 0x4000)) >> 4;
                    line->mKooriPoints[i].mX += (s16) ((gSinCosTable[angleIndex * 2] * 16) >> 12);
                    line->mKooriPoints[i].mY += (s16) ((gSinCosTable[angleIndex * 2 + 1] * 16) >> 12);
                    SetVec(&effectPos, x + ((line->mKooriPoints[i].mX + 8) << 9), 0,
                           z + ((line->mKooriPoints[i].mY + 3) << 9));
                    SetEffectHandle(&effect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x8d, NULL, &effectPos,
                                                         NULL, NULL, 0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
                    if (IsEffectAlive(&effect)) {
                        SetEffectUniformScale(&effect, GetEffectScaleX(&effect) >> 1);
                    }
                } else {
                    line->mKooriPoints[i].mPresent = FALSE;
                }
            }
        }
    }
}

// Starts points that walk from a position toward points of the latest loop.
void SpawnKooriPoints(CaptureLine *line, s32 startX, s32 startY) {
    s32 loopIndex = line->mLoopIndex;
    s32 pointCount = line->mLoops[loopIndex].mPointCount;
    s32 halfCount;
    s32 slot = 0;
    s32 lastIndex = pointCount >> 6;
    s32 i;
    s32 first = 0;
    s32 divisor;
    if (lastIndex == 0) {
        lastIndex = 1;
    }
    halfCount = pointCount >> 1;
    divisor = lastIndex + 2;
    for (i = 0; i <= lastIndex; i++) {
        s32 pointIndex;
        s16 x;
        s16 y;
        if (lastIndex <= 1) {
            pointIndex = (i == 0) ? first : halfCount;
        } else {
            pointIndex = FX_DivS32(pointCount * i, divisor);
        }
        x = line->mLoopPoints[loopIndex][pointIndex].mSignedX;
        y = line->mLoopPoints[loopIndex][pointIndex].mSignedY;
        for (; slot < 10; slot++) {
            if (line->mKooriPoints[slot].mPresent == FALSE) {
                line->mKooriPoints[slot].mPresent = TRUE;
                line->mKooriPoints[slot].mTimer = 1;
                line->mKooriPoints[slot].mX = startX;
                line->mKooriPoints[slot].mY = startY;
                line->mKooriPoints[slot].mStartX = startX;
                line->mKooriPoints[slot].mStartY = startY;
                line->mKooriPoints[slot].mEndX = x;
                line->mKooriPoints[slot].mEndY = y;
                break;
            }
        }
    }
}

struct EffectScreenPoint {
    s32 mX;
    s32 mY;
};

static inline EffectScreenPoint MapVecToScreenPoint(Map *map, Vec3 *pos) {
    EffectScreenPoint point;
    EnumInt screenY = (EnumInt) (((pos->z - map->mLookAtInMap.z - map->mOrigin.z) >> 9) -
                                 ((pos->y - map->mLookAtInMap.y - map->mOrigin.y) >> 9));
    s32 screenX = (pos->x - map->mLookAtInMap.x - map->mOrigin.x) >> 9;
    point.mX = screenX + 128;
    point.mY = screenY + 96;
    return point;
}

static inline EffectScreenPoint MapVecToScreenPointOrZeroX(Map *map, Vec3 *pos) {
    EffectScreenPoint point;
    if (map != NULL) {
        point = MapVecToScreenPoint(map, pos);
    } else {
        point.mX = 0;
        point.mX = 0;
    }
    return point;
}

// Flies the thrown effects: one with a line type squashes on landing, rises and gives it; others bounce.
void UpdateLineTypeEffects(CaptureLine *line) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Vec3 *effectPos;
        s32 state;
        s32 angle;
        s32 velocityY;
        s32 timer;
        if (IsEffectAlive(&line->mTypeEffects[i].mEffect) == FALSE) {
            continue;
        }
        effectPos = GetEffectPos(&line->mTypeEffects[i].mEffect);
        if (effectPos == NULL) {
            continue;
        }
        Vec3 pos = *effectPos;
        Vec3 scale;
        EffectScreenPoint screenPoint = MapVecToScreenPointOrZeroX(gMapMgr->mCurrentMap, &pos);
        state = line->mTypeEffects[i].mState;
        angle = line->mTypeEffects[i].mAngle;
        velocityY = line->mTypeEffects[i].mVelocityY;
        timer = line->mTypeEffects[i].mTimer;
        scale.x = GetEffectScaleX(&line->mTypeEffects[i].mEffect);
        scale.y = GetEffectScaleY(&line->mTypeEffects[i].mEffect);
        scale.z = GetEffectScaleZ(&line->mTypeEffects[i].mEffect);
        switch (state) {
            case LINE_TYPE_EFFECT_STATE_LAUNCH: {
                s32 baseAngle = (screenPoint.mX < 0x80) ? -RADIANS_QUARTER_TURN : RADIANS_QUARTER_TURN;
                angle = baseAngle + RandomSigned(&gMapMgr->mRandom, 0x648);
                velocityY = 0x1000;
                state = LINE_TYPE_EFFECT_STATE_FLY;
            }
            case LINE_TYPE_EFFECT_STATE_FLY: {
                s32 sine;
                sine = LookupSin(angle);
                s32 deltaX = -(sine << 9) >> 12;
                s32 deltaZ = FROM_FIXED12(-(gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1] << 9));
                pos.x += deltaX;
                pos.z += deltaZ;
                pos.y += velocityY;
                velocityY -= 0x100;
                if (pos.y <= 0) {
                    pos.y = 0;
                    if (line->mTypeEffects[i].mType == LINE_TYPE_NORMAL) {
                        velocityY = (-velocityY * 0xb2f) >> 12;
                    } else {
                        timer = 7;
                        velocityY = 0x1000;
                        state = LINE_TYPE_EFFECT_STATE_SQUASH;
                    }
                }
                break;
            }
            case LINE_TYPE_EFFECT_STATE_SQUASH:
                timer--;
                if (timer <= 0) {
                    state = LINE_TYPE_EFFECT_STATE_STRETCH;
                } else {
                    scale.x = (scale.x * 0x69) / 100;
                    scale.y = (scale.y * 0x4b) / 100;
                }
                break;
            case LINE_TYPE_EFFECT_STATE_STRETCH: {
                s32 limit;
                scale.x = (scale.x * 0x5f) / 100;
                limit = (scale.z * 0x32) / 100;
                if (limit > scale.x) {
                    scale.x = limit;
                }
                scale.y = (scale.y * 0x78) / 100;
                limit = (scale.z * 0x96) / 100;
                if (limit < scale.y) {
                    scale.y = limit;
                }
                pos.y += velocityY;
                if (pos.y > 0x18000) {
                    s32 type = line->mTypeEffects[i].mType;
                    if (type != LINE_TYPE_NORMAL) {
                        SetLineType(line, type, line->mTypeEffects[i].mDuration, 0);
                        IsCharacterHandleValid(&line->mTypeEffects[i].mCharacterHandle);
                    }
                    StopEffectBySerial(&gMapMgr->mCurrentMap->mEffectMgr, &line->mTypeEffects[i].mEffect);
                    StoreEffectHandle(&line->mTypeEffects[i].mEffect, NULL);
                }
                break;
            }
        }
        if (IsEffectAlive(&line->mTypeEffects[i].mEffect)) {
            line->mTypeEffects[i].mState = state;
            line->mTypeEffects[i].mAngle = angle;
            line->mTypeEffects[i].mVelocityY = velocityY;
            line->mTypeEffects[i].mTimer = timer;
            SetEffectPos(&line->mTypeEffects[i].mEffect, &pos);
            SetEffectScale(&line->mTypeEffects[i].mEffect, &scale);
        }
    }
}

// Only the first free slot is tried: a failed spawn is not retried in the next one.
void SpawnLineTypeEffect(CaptureLine *line, Character *character, s32 effectId, Vec3 *pos, s32 lineType, s32 duration) {
    Vec3 spawnPos = *pos;
    EffectHandle effect;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&line->mTypeEffects[i].mEffect) == FALSE) {
            SetEffectHandle(&effect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, effectId, NULL, &spawnPos, NULL,
                                                 NULL, 0xffff, 0, 0, 6));
            if (IsEffectAlive(&effect) != FALSE) {
                line->mTypeEffects[i].mEffect.mEmitter = effect.mEmitter;
                line->mTypeEffects[i].mEffect.mSerial = effect.mSerial;
                line->mTypeEffects[i].mState = LINE_TYPE_EFFECT_STATE_LAUNCH;
                line->mTypeEffects[i].mType = lineType;
                line->mTypeEffects[i].mDuration = duration;
                SetCharacterHandle(&line->mTypeEffects[i].mCharacterHandle, character);
                SetEffectViewCull(&effect, FALSE);
            }
            break;
        }
    }
}

// Per-frame step for the aku line type (akuObjDesc): runs its type timer and timer sounds.
void UpdateAkuLine(CaptureLine *line) {
    if (line->mType == LINE_TYPE_AKU) {
        AdvanceCaptureLineType(line);
        UpdateLineTypeTimerFgm(line);
    }
}

void UpdateLineTypeTimerFgm(CaptureLine *line) {
    u32 typeTimer = line->mTypeTimer;
    switch (typeTimer) {
        case 60:
        case 120:
        case 180:
            line->mFgmHandles[1].Play(SE_COUNTDOWN_B);
            break;
        case 0:
            line->mFgmHandles[1].Play(SE_TIMEUP);
            break;
    }
}

// Only types 7, 9, 11 and 13 act; 9 uses another effect for long loops, 13 restarts the Koori points.
void SpawnLineLoopTypeEffect(CaptureLine *line, s32 centerX, s32 centerY, s32 loopLength) {
    Vec3 effectPos;
    Vec3 viewOrigin;
    EffectHandle longLoopHonooEffect;
    EffectHandle honooEffect;
    EffectHandle denkiEffect;
    EffectHandle kooriEffect;
    s32 i;
    viewOrigin = GetViewOrigin();
    SetVec(&effectPos, viewOrigin.x + ((centerX + 8) << 9), 0, viewOrigin.z + ((centerY + 3) << 9));
    switch (line->mType) {
        case LINE_TYPE_HONOO:
            if (loopLength > 0x100000) {
                SetEffectHandle(&longLoopHonooEffect,
                                SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x160, NULL, &effectPos, NULL, NULL,
                                            0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
            } else {
                SetEffectHandle(&honooEffect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x89, NULL, &effectPos,
                                                          NULL, NULL, 0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
            }
            break;
        case LINE_TYPE_DENKI:
            SetEffectHandle(&denkiEffect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x8b, NULL, &effectPos, NULL,
                                                      NULL, 0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
            break;
        case LINE_TYPE_KOORI:
            RequestEffectFinishByIdOwner(&gMapMgr->mCurrentMap->mEffectMgr, 0x8d, 0);
            for (i = 0; i < 10; i++) {
                line->mKooriPoints[i].mPresent = 0;
            }
            SetEffectHandle(&kooriEffect, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x8d, NULL, &effectPos, NULL,
                                                      NULL, 0xffff, HIT_AREA_TARGET_OTHER_POKEMON, 0, 6));
            SpawnKooriPoints(line, centerX, centerY);
            break;
        case LINE_TYPE_GHOST:
            SpawnGhostEffect(line, &effectPos);
            break;
    }
}

// While touching, the anchor follows the touch point and the flash stays where the touch began.
void UpdateLineBillboards(CaptureLine *line) {
    s32 x = line->mTouchX;
    s32 y = line->mTouchY;
    if (line->mTouchDown != 0 && line->mHeadIndex >= 0) {
        if (line->mTouchPressed != 0) {
            line->mTailPos.x = (x - 128) << 5;
            line->mTailPos.y = (y - 96) << 5;
            line->mAnchor.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            SetBillboardPosition(line->mAnchor, line->mTailPos);
            SetBillboardDataAndRestart(line->mAnchor, line->mAnchor.mStandDesc);
            line->mAnchor.mAngle = -0x8000;
            line->mLineFlash.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            SetBillboardPosition(line->mLineFlash, line->mTailPos);
            SetBillboardDataAndRestart(line->mLineFlash, line->mLineFlash.mStandDesc);
            line->mLineFlash.mAngle = -0x8000;
        }
        Vec3 touchPos;
        SetVec(&touchPos, (x - 128) << 5, (y - 96) << 5, 0x400);
        SetBillboardPosition(line->mAnchor, touchPos);
        SetBillboardPosition(line->mLineFlash, line->mTailPos);
    } else if (line->mTouchReleased != 0) {
        line->mAnchor.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        line->mLineFlash.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    }
}

#pragma thumb on

void Map::StartLineDrawing() {}

void Map::StopLineDrawing() {}

#pragma thumb off

void UpdateLineTouch(CaptureLine *line) {
    if (line->mTouchDown != 0) {
        if (line->mTouchPressed != 0) {
            StartLinePressOrEmptyLoopFgm(line);
            Map *pressMap = gMapMgr->mCurrentMap;
            if (pressMap != NULL) {
                pressMap->StartLineDrawing();
            }
            line->mPrevTouchX = line->mTouchX;
            line->mPrevTouchY = line->mTouchY;
            line->mTouchMoveLevel = 0;
        }
        if (line->mHeadIndex >= 0) {
            UpdateLineDrawFgm(line, line->mTouchX, line->mTouchY);
        }
    } else if (line->mTouchReleased != 0) {
        Map *releaseMap = gMapMgr->mCurrentMap;
        if (releaseMap != NULL) {
            releaseMap->StopLineDrawing();
        }
        if (line->mLineDropped != 0) {
            StartLineReleaseFgm(line);
        }
        StopLineDrawFgm(line);
    }
    if (line->mHeadIndex >= 0) {
        gMenuMgr->mHpGauge.mSlideState = HP_GAUGE_SLIDE_PART_OUT;
        if (gMenuMgr->mCompeTimer.mShowMode != -1) {
            gMenuMgr->mCompeTimer.mState = MENU_COMPE_TIMER_STATE_SLIDE_OUT;
        }
    } else {
        gMenuMgr->mHpGauge.mSlideState = HP_GAUGE_SLIDE_BACK;
        if (gMenuMgr->mCompeTimer.mShowMode != -1) {
            gMenuMgr->mCompeTimer.mState = MENU_COMPE_TIMER_STATE_SLIDE_BACK;
        }
    }
}

// Fades out a mosaic; nothing sets the count above zero.
void UpdateLineMosaic(CaptureLine *line) {
    if (line->mMosaicTimer != 0) {
        line->mMosaicTimer = line->mMosaicTimer - 1;
        s32 level = line->mMosaicTimer >> 2;
        gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE, level, level);
    } else {
        gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE, 0, 0);
    }
}

// Where the line crosses itself, stores the closed part as a loop and cuts it off.
void AddLineLoopAtCrossing(CaptureLine *line) {
    s32 newestIndex = line->mHeadIndex;
    if (newestIndex >= 2) {
        s32 x = line->mPoints[newestIndex].mSignedX;
        s32 y = line->mPoints[newestIndex].mSignedY;
        s32 prevX = line->mPoints[newestIndex - 1].mSignedX;
        s32 prevY = line->mPoints[newestIndex - 1].mSignedY;
        s32 deltaX = x - prevX;
        s32 deltaY = y - prevY;
        s32 length = FX_Sqrt((deltaX * deltaX + deltaY * deltaY) << 12) >> 12;
        s32 i;
        if (length != 0) {
            s32 unitX = FX_DivS32(deltaX << 12, length);
            s32 unitY = FX_DivS32(deltaY << 12, length);
            x += (unitX << 2) >> 12;
            y += (unitY << 2) >> 12;
        }
        for (i = 0; i < line->mHeadIndex - 2; i++) {
            s32 startX = line->mPoints[i].mSignedX;
            s32 startY = line->mPoints[i].mSignedY;
            s32 endX = line->mPoints[i + 1].mSignedX;
            s32 endY = line->mPoints[i + 1].mSignedY;
            if (DoesSegmentCross(startX, startY, endX, endY, x, y, prevX, prevY)) {
                s32 k = line->mHeadIndex - i;
                line->mLoops[line->mLoopIndex].mPointCount = k;
                line->mLoops[line->mLoopIndex].mState = LINE_LOOP_STATE_NEW;
                line->mLoops[line->mLoopIndex].mHalfWidth = 0x4000;
                line->mLoops[line->mLoopIndex].mBrightness = 0x1f0000;
                RefreshLineLoopDepths(line);
                s32 sumX = 0;
                s32 sumY = 0;
                s32 pointCount = 0;
                s32 j = i;
                while (j <= line->mHeadIndex) {
                    line->mLoopPoints[line->mLoopIndex][pointCount] = line->mPoints[j];
                    sumX += line->mPoints[j].mSignedX;
                    sumY += line->mPoints[j].mSignedY;
                    j++;
                    pointCount++;
                }
                if (pointCount > 0) {
                    sumX = FX_DivS32(sumX, pointCount);
                    sumY = FX_DivS32(sumY, pointCount);
                }
                s32 crossX;
                s32 crossY;
                s32 pointIndex;
                ComputeLineCrossPoint(startX, startY, endX, endY, x, y, prevX, prevY, &crossX, &crossY);
                line->mLoopPoints[line->mLoopIndex][k].mX = crossX;
                line->mLoopPoints[line->mLoopIndex][0].mSignedX = line->mLoopPoints[line->mLoopIndex][k].mSignedX;
                line->mLoopPoints[line->mLoopIndex][k].mY = crossY;
                line->mLoopPoints[line->mLoopIndex][0].mSignedY = line->mLoopPoints[line->mLoopIndex][k].mSignedY;
                for (pointIndex = 0; pointIndex <= k; pointIndex++) {
                    SetLineEdgePoints(line, line->mLoopPoints[line->mLoopIndex], pointIndex, 0x4000);
                }
                line->mLoopPoints[line->mLoopIndex][k] = line->mLoopPoints[line->mLoopIndex][0];
                s32 perimeter = 0;
                line->mLoopPoints[line->mLoopIndex][0].mLength = 0;
                for (pointIndex = 1; pointIndex <= k; pointIndex++) {
                    s32 segmentX = line->mLoopPoints[line->mLoopIndex][pointIndex - 1].mSignedX -
                                   line->mLoopPoints[line->mLoopIndex][pointIndex].mSignedX;
                    s32 segmentY = line->mLoopPoints[line->mLoopIndex][pointIndex - 1].mSignedY -
                                   line->mLoopPoints[line->mLoopIndex][pointIndex].mSignedY;
                    s32 segmentLength = FX_Sqrt((segmentX * segmentX + segmentY * segmentY) << 12);
                    line->mLoopPoints[line->mLoopIndex][pointIndex].mLength = segmentLength;
                    perimeter += segmentLength;
                }
                if (pointCount > 0) {
                    SpawnLineLoopTypeEffect(line, sumX, sumY, perimeter);
                }
                if (!AddLoopAroundCharacters(line, line->mLoopPoints[line->mLoopIndex], k + 1)) {
                    StartLinePressOrEmptyLoopFgm(line);
                }
                line->mLoopIndex++;
                if (line->mLoopIndex >= line->mLoopCount) {
                    line->mLoopIndex = 0;
                }
                {
                    s32 newestX = line->mPoints[line->mHeadIndex].mSignedX;
                    s32 newestY = line->mPoints[line->mHeadIndex].mSignedY;
                    s32 oldX = line->mPoints[i].mSignedX;
                    s32 oldY = line->mPoints[i].mSignedY;
                    s16 crossCoord = crossX;
                    s32 oldToEnd =
                        FX_Sqrt(((oldX - newestX) * (oldX - newestX) + (oldY - newestY) * (oldY - newestY)) << 12);
                    s32 crossToEnd = FX_Sqrt(((crossCoord - newestX) * (crossCoord - newestX) +
                                              (crossCoord - newestY) * (crossCoord - newestY))
                                             << 12);
                    s32 oldToCross = FX_Sqrt(
                        ((oldX - crossCoord) * (oldX - crossCoord) + (oldY - crossCoord) * (oldY - crossCoord)) << 12);
                    if (oldToEnd < 0x4000) {
                        line->mPoints[i].mSignedX = line->mPoints[line->mHeadIndex].mSignedX;
                        line->mPoints[i].mSignedY = line->mPoints[line->mHeadIndex].mSignedY;
                        SetLineEdgePoints(line, line->mPoints, i, 0x4000);
                        line->mHeadIndex = i;
                    } else if (crossToEnd < 0x4000 || oldToCross < 0x4000) {
                        line->mPoints[i + 1].mSignedX = line->mPoints[line->mHeadIndex].mSignedX;
                        line->mPoints[i + 1].mSignedY = line->mPoints[line->mHeadIndex].mSignedY;
                        SetLineEdgePoints(line, line->mPoints, i + 1, 0x4000);
                        line->mHeadIndex = i + 1;
                    } else {
                        line->mPoints[i + 2].mSignedX = line->mPoints[line->mHeadIndex].mSignedX;
                        line->mPoints[i + 2].mSignedY = line->mPoints[line->mHeadIndex].mSignedY;
                        line->mPoints[i + 1].mX = crossX;
                        line->mPoints[i + 1].mY = crossY;
                        SetLineEdgePoints(line, line->mPoints, i + 1, 0x4000);
                        SetLineEdgePoints(line, line->mPoints, i + 2, 0x4000);
                        line->mHeadIndex = i + 2;
                    }
                }
                line->mLength = 0;
                line->mPoints[0].mLength = 0;
                for (pointIndex = 1; pointIndex <= line->mHeadIndex; pointIndex++) {
                    s32 segmentX = line->mPoints[pointIndex - 1].mSignedX - line->mPoints[pointIndex].mSignedX;
                    s32 segmentY = line->mPoints[pointIndex - 1].mSignedY - line->mPoints[pointIndex].mSignedY;
                    line->mPoints[pointIndex].mLength = FX_Sqrt((segmentX * segmentX + segmentY * segmentY) << 12);
                    line->mLength += line->mPoints[pointIndex].mLength;
                }
                break;
            }
        }
    }
}

// Drops the oldest points once the line is longer than allowed or its point buffer is nearly full.
void TrimLineToLimit(CaptureLine *line) {
    s32 length;
    s32 limit;
    s32 i;
    s32 j;
    s32 dropCount;
    s32 room;
    s32 shift;
    s32 source;
    if (line->mHeadIndex < 0) {
        return;
    }
    length = FX_DivS32(line->mLength, line->mLengthUnit);
    limit = GetLineLengthLimit(line);
    room = limit - length;
    if (room >= 0) {
        if (line->mHeadIndex < 127) {
            return;
        }
        s32 firstLength = line->mPoints[0].mLength;
        line->mLength -= firstLength;
        // The scroll takes up what was dropped, so the texture of the line stays where it was.
        line->mTextureScroll += firstLength;
        FX_DivS32(line->mLength, line->mLengthUnit);
        for (i = 1; i <= line->mHeadIndex; i++) {
            line->mPoints[i - 1].mX = line->mPoints[i].mX;
            line->mPoints[i - 1].mY = line->mPoints[i].mY;
            line->mPoints[i - 1].mEdge = line->mPoints[i].mEdge;
            line->mPoints[i - 1].mLength = line->mPoints[i].mLength;
        }

        line->mPoints[0].mLength = 0;
        line->mTailPos.x = line->mPoints[0].mSignedX - 128 << 5;
        line->mTailPos.y = line->mPoints[0].mSignedY - 96 << 5;
        SetBillboardPosition(line->mLineFlash, line->mTailPos);
        line->mHeadIndex--;
    } else {
        dropCount = 0;
        while (room < 0) {
            dropCount++;
            s32 droppedLength = line->mPoints[dropCount].mLength;
            line->mLength -= droppedLength;
            line->mTextureScroll += droppedLength;
            room = limit - FX_DivS32(line->mLength, line->mLengthUnit);
        }

        shift = dropCount;
        shift -= 1;
        for (j = 1; j <= line->mHeadIndex - shift; j++) {
            line->mPoints[j - 1].mX = line->mPoints[j + shift].mX;
            line->mPoints[j - 1].mY = line->mPoints[j + shift].mY;
            source = j;
            source += shift;
            line->mPoints[j - 1].mEdge = line->mPoints[source].mEdge;
            line->mPoints[j - 1].mLength = line->mPoints[j + shift].mLength;
        }

        line->mPoints[0].mLength = 0;
        line->mTailPos.x = line->mPoints[0].mSignedX - 128 << 5;
        line->mTailPos.y = line->mPoints[0].mSignedY - 96 << 5;
        SetBillboardPosition(line->mLineFlash, line->mTailPos);
        line->mHeadIndex -= dropCount;
    }
}

// Stylus lifted: rolls each looped Pokemon against its capture percent.
void FinishLineCaptures(CaptureLine *line) {
    Pokemon *looped[10];
    s32 loopedCount = 0;
    s32 failed = 0;
    s32 i = 0;
    Character *clearedHandle = 0;
    s32 one = 1;
    s32 rollRange = 100;
    s32 neededCount;
    s32 success;
    s32 specialPending;
    s32 capturedCount;
    s32 order;
    s32 noSuccess = 0;
    s32 notHandled = 0;
    s32 noSpecial = 0;
    s32 failRoll = 255;
    Pokemon *other;
    Pokemon *character;
    s32 index;
    for (i = 0; i < 10; i++) {
        LineCharacter *entry = &line->mLoopedCharacters[i];
        if (IsCharacterHandleValid(entry) != FALSE) {
            character = entry->mCharacter.GetPokemon();
            if ((character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) && (character->mFlags & COLLISION_FLAG_ENABLED) &&
                character->mCaptureStarted == 0 && character->mCaptureOrder == 0 && character->mCaptureCount != 0 &&
                character->IsIgnoringHits() == FALSE) {
                looped[loopedCount] = character;
                loopedCount++;
                character->SetCaptureRoll(RandomBelow(&gMapMgr->mRandom, rollRange));
                if (line->mNeedsAllAtOnce != 0) {
                    if (character->IsCaptureRollWon() == FALSE) {
                        failed = one;
                    }
                }
                SetCharacterHandle(&entry->mCharacter, clearedHandle);
            } else {
                character->ResetCaptureCount();
            }
        }
    }
    if (line->mNeedsAllAtOnce != 0) {
        neededCount = 0;
        other = gMapMgr->mCurrentMap->GetPokemonList()->mFirst;
        while (other != NULL) {
            if ((other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) && other->mKind == POKEMON_KIND_CAPTURE) {
                neededCount++;
            }
            other = other->mNext;
        }
        if (loopedCount < neededCount) {
            failed = 1;
        }
    }
    specialPending = line->mType == LINE_TYPE_ESP;
    capturedCount = 0;
    for (order = 0; order < loopedCount; order++) {
        success = noSuccess;
        character = looped[order];
        if (failed != 0) {
            character->SetCaptureRoll(failRoll);
        } else if (character->IsCaptureRollWon() != FALSE) {
            success = one;
            capturedCount++;
        }
        s32 handled = notHandled;
        if (success == 0 && specialPending != 0) {
            character->SetShrinkRingState();
            specialPending = noSpecial;
            handled = one;
            AdvanceCaptureLineType(line);
        }
        if (handled == 0) {
            character->mCaptureOrder = order + 1;
            if (character->IsCaptureRollWon() != FALSE) {
                ShowCaptureOk(&line->mNumberMgr, character);
            }
        }
    }
    if (failed == 0) {
        for (index = 0; index < loopedCount; index++) {
            character = looped[index];
            if (character->IsCaptureRollWon() != FALSE) {
                character->mJointCaptureCount = capturedCount;
                gMapMgr->mCurrentMap->AddCapture(character, capturedCount);
            }
        }
    }
    if (line->mMaxCapturedAtOnce < capturedCount) {
        line->mMaxCapturedAtOnce = capturedCount;
    }
    if (capturedCount >= 2) {
        line->mMultiCaptureCount++;
    }
}

// The per-frame update of the line: pen input, points and loops, captures, hits, then each type's own effect.
void UpdateCaptureLine(CaptureLine *line) {
    BOOL hitCharacter;
    BOOL hitArea;
    line->mPrevHeadIndex = line->mHeadIndex;
    line->mParticleSearchStartIndex = 0;
    line->mLineDropped = 0;
    if (line->mNoHitTimer != 0) {
        line->mNoHitTimer--;
    }
    ReadLineTouchInput(line);
    UpdateLineLoops(line);
    line->mAddedLength = 0;
    UpdateLinePoints(line, line->mTouchX, line->mTouchY, 0x4000);
    if (line->mTouchDown != 0) {
        if (line->mPrevHeadIndex != line->mHeadIndex && line->mHeadIndex >= 0) {
            AddLineLoopAtCrossing(line);
            TrimLineToLimit(line);
        }
    }
    if (line->mTouchReleased != 0) {
        FinishLineCaptures(line);
        line->mLastEffectPos.y = -100;
        line->mLastEffectPos.x = line->mLastEffectPos.y;
    }
    line->mHitStrength = 0;
    hitCharacter = CollideLineWithCharacters(line);
    hitArea = CollideLineWithHitAreas(line);
    if (hitCharacter != 0 || hitArea != 0) {
        BreakCaptureLine(line);
    }
    UpdateRepeatLoops(line);
    UpdateMizuLine(line);
    UpdateIwaLine(line);
    UpdateMusiLine(line);
    UpdateGhostLine(line);
    UpdateKusaLine(line);
    UpdateHikouLine(line);
    UpdateJimenLine(line);
    UpdateKakutouLine(line);
    UpdateDragonLine(line);
    UpdateDokuLine(line);
    UpdateDenkiLine(line);
    UpdateHonooLine(line);
    UpdateKooriLine(line);
    // This one runs twice every frame.
    UpdateLineTypeEffects(line);
    UpdateLineTypeEffects(line);
    UpdateAkuLine(line);
    UpdateLineBillboards(line);
    UpdateLineTouch(line);
    UpdateLineParticles(line->mParticles, 0x80);
    UpdateLineMosaic(line);
    UpdateFlyingEffects(&line->mFlyingEffects);
    if (TryTakeArrivedEffect(&line->mFlyingEffects) != FALSE) {
        AddMenuHpGaugePartnerFraction(gMenuMgr, 5);
    }
    MenuBase *menu = gMenuMgr->mMenu;
    s32 typeTimer = line->mTypeTimer;
    if (menu != NULL) {
        menu->SetMenuShownTime(typeTimer);
    }
    line->mUpdateFrames++;
}

// mAddedLength grows by the distance to the newest point on every call, even when no point is added.
void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance) {
    s32 segmentLength = 0;
    s32 previousHead = line->mHeadIndex;
    if (line->mTouchDown != 0) {
        if (line->mTouchPressed != 0) {
            line->mHeadIndex = segmentLength;
        } else if (previousHead >= 0) {
            s32 x = line->mPoints[previousHead].mSignedX;
            s32 y = line->mPoints[previousHead].mSignedY;
            s32 deltaX = touchX - x;
            s32 deltaY = touchY - y;
            segmentLength = FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12);
            if (segmentLength >= minDistance) {
                if (line->mHeadIndex < 127) {
                    line->mHeadIndex++;
                }
            }
        }
        if (previousHead != line->mHeadIndex) {
            line->mPoints[line->mHeadIndex].mX = touchX;
            line->mPoints[line->mHeadIndex].mY = touchY;
            line->mPoints[line->mHeadIndex].mLength = segmentLength;
            line->mLength += segmentLength;
            line->mTotalLength += segmentLength;
            SetLineEdgePoints(line, line->mPoints, line->mHeadIndex, 0x4000);
        }
    }
    if (line->mTouchReleased != 0) {
        if (line->mHeadIndex >= 0) {
            line->mLineDropped = 1;
            line->mHeadIndex = -1;
        }
        line->mLength = 0;
    }
    line->mAddedLength += segmentLength;
}

void DrawScreenFlash(CaptureLine *line) {
    if (line->mFlashTimer != 0) {
        line->mFlashTimer = line->mFlashTimer - 1;
        if ((line->mFlashTimer & 3) != 0) {
            reg_G3_COLOR = 0x7fff;
        } else {
            reg_G3_COLOR = 31;
        }
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x1f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0x9000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    } else {
        gModeMgr->SetMainVisiblePlanes(line->mSavedVisiblePlanes);
    }
}

void CaptureLine::Draw() {
    NopCaptureLine();
    if (mCamera.SetupView() == FALSE) {
        return;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    DrawCaptureNumbers(&mNumberMgr);
    s32 anchorAlpha = GetEffectBaseAlpha(&mAnchor);
    if (anchorAlpha != 0) {
        reg_G3_POLYGON_ATTR = (GetEffectBasePolygonId(&mAnchor) << 24) | 0xc0 | ((anchorAlpha & 0xff) << 16);
        mAnchor.Draw();
    }
    s32 flashAlpha = GetEffectBaseAlpha(&mLineFlash);
    if (flashAlpha != 0) {
        reg_G3_POLYGON_ATTR = (GetEffectBasePolygonId(&mLineFlash) << 24) | 0xc0 | ((flashAlpha & 0xff) << 16);
        mLineFlash.Draw();
    }
    DrawFlashAndLine(this);
    DrawLineParticles(mParticles, 0x80, mUpdateFrames);
    mCamera.ReleaseView();
}

void HSN::CameraStd::ReleaseView() {
    reg_G3_MTX_POP = 1;
}

void CaptureLine::DrawLoops() {
    if (mCamera.SetupView() == FALSE) {
        return;
    }
    DrawLineLoops(this);
    mCamera.ReleaseView();
}

void NopCaptureLine() {}

void SetupLineDraw(CaptureLine *line) {
    TextureVram *texture;
    s32 type;
    s32 enabled = line->mUseAntiAlias != 0;
    if (enabled != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 0x10;
    } else {
        reg_G3X_DISP3DCNT = reg_G3X_DISP3DCNT & 0xcfef;
    }
    reg_G3_LIGHT_VECTOR = 0x7fc00;
    reg_G3_COLOR = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    type = line->mType;
    if (line->mTypeDescs[type] == 0) {
        type = LINE_TYPE_NORMAL;
    }
    texture = &line->mTextures[type];
    reg_G3_TEXIMAGE_PARAM = 0x4c920000 | (GetVramTextureOffset(texture) >> 3);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(texture) >> 4;
}

// Passes straight on to the strip draw; the demo pen path tests the points first.
void DrawLineStripWrapper(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    DrawLineStrip(line, points, segmentCount, depth, scrolls);
}

void DrawLineStripIfPoints(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    if (points != NULL) {
        DrawLineStrip(line, points, segmentCount, depth, scrolls);
    }
}

// Draws a line as a chain of textured quads between the left and right edge points.
void DrawLineStrip(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls) {
    s32 texturePosition = 0xf800;
    s32 polygonId;
    s32 previousLeftX;
    s32 previousLeftY;
    s32 previousRightX;
    s32 previousRightY;
    s32 point;
    LineEdge *edge;
    // A scrolling line shifts its texture every frame, though two line types keep it still.
    if (scrolls != 0) {
        if (line->mType != LINE_TYPE_JIMEN && line->mType != LINE_TYPE_IWA) {
            texturePosition = ((line->mTextureScroll >> 12 & 15) << 12) - 0x800;
        }
        line->mTextureScroll = line->mTextureScroll - 0x1000;
    }
    previousLeftX = ((points->mEdge.mCoords[0] - 0x80000) << 9) >> 16;
    previousLeftY = (s16) (points->mEdge.mCoords[1] - 0x60000 >> 7);
    previousRightX = (s16) (points->mEdge.mCoords[2] - 0x80000 >> 7);
    previousRightY = ((points->mEdge.mCoords[3] - 0x60000) << 9) >> 16;
    polygonId = 4;
    for (point = 1; point <= segmentCount; point++) {
        s32 leftX;
        s32 leftY;
        s32 rightX;
        s32 rightY;
        s32 textureCoord;
        s32 startCoord;
        reg_G3_POLYGON_ATTR = 0x1f00c0 | (polygonId << 24);
        if (texturePosition > 0x20000) {
            texturePosition -= 0x20000;
        }
        edge = &points[point].mEdge;
        leftX = edge->mCoords[0] - 0x80000 >> 7;
        leftX = (s16) leftX;
        leftY = points[point].mEdge.mCoords[1] - 0x60000 << 9 >> 16;
        rightX = (s16) (points[point].mEdge.mCoords[2] - 0x80000 >> 7);
        rightY = points[point].mEdge.mCoords[3] - 0x60000 << 9 >> 16;
        textureCoord = texturePosition;
        texturePosition += points[point].mLength;
        startCoord = (u16) ((textureCoord << 8) >> 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0xfff8 | (startCoord << 16);
        reg_G3_VTX_16 = PACK_HALFWORDS(previousLeftX, previousLeftY);
        reg_G3_VTX_16 = (u16) depth;
        textureCoord = (u16) ((texturePosition << 8) >> 16);
        reg_G3_TEXCOORD = 0xfff8 | (textureCoord << 16);
        reg_G3_VTX_XY = PACK_HALFWORDS(leftX, leftY);
        reg_G3_TEXCOORD = (textureCoord << 16) | 0xf8;
        reg_G3_VTX_XY = PACK_HALFWORDS(rightX, rightY);
        reg_G3_TEXCOORD = (startCoord << 16) | 0xf8;
        reg_G3_VTX_XY = PACK_HALFWORDS(previousRightX, previousRightY);
        previousLeftX = leftX;
        previousLeftY = leftY;
        previousRightX = rightX;
        previousRightY = rightY;
        reg_G3_END_VTXS = 0;
        if (line->mUsePolygonIds != 0) {
            polygonId++;
            if (polygonId > 15) {
                polygonId = 4;
            }
        }
    }
}

void DrawFlashAndLine(CaptureLine *line) {
    DrawScreenFlash(line);
    SetupLineDraw(line);
    if (line->mHeadIndex >= 1) {
        if (gInputMgr->mUseDemoPen == 0) {
            DrawLineStripWrapper(line, line->mPoints, line->mHeadIndex, 0, 1);
        } else {
            DrawLineStripIfPoints(line, line->mPoints, line->mHeadIndex, 0, 1);
        }
    }
}

void DrawLineLoops(CaptureLine *line) {
    s32 i;
    s32 pointCount;
    s32 demoNoScroll = 0;
    s32 touchNoScroll = 0;
    SetupLineDraw(line);
    reg_G3_TEXPLTT_BASE = GetVramPaletteOffset(&line->mTextures[18]) >> 4;
    for (i = 0; i < line->mLoopCount; i++) {
        pointCount = line->mLoops[i].mPointCount;
        if (pointCount >= 1) {
            s32 brightness = line->mLoops[i].mBrightness >> 16;
            reg_G3_COLOR = (u16) (brightness | (brightness << 5) | (brightness << 10));
            if (gInputMgr->mUseDemoPen == 0) {
                DrawLineStripWrapper(line, line->mLoopPoints[i], pointCount, line->mLoops[i].mDepth, touchNoScroll);
            } else {
                DrawLineStripIfPoints(line, line->mLoopPoints[i], pointCount, line->mLoops[i].mDepth, demoNoScroll);
            }
        }
    }
}

// Counts a loop for every capturable Pokemon the drawn loop surrounds; TRUE when there is one.
BOOL AddLoopAroundCharacters(CaptureLine *line, LinePoint *points, s32 pointCount) {
    Vec3 viewOrigin;
    Pokemon *inside[10];
    Pokemon *character;
    s32 insideCount;
    s32 loopFgm;
    s32 i;
    s32 k;
    LinePoint *point;
    viewOrigin = GetViewOrigin();
    insideCount = 0;
    for (character = ((const MapMgr *) gMapMgr)->mCurrentMap->GetPokemonList()->mFirst; character != NULL;
         character = character->mNext) {
        if ((character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            (character->mFlags & COLLISION_FLAG_ENABLED) != 0 && character->mCaptureStarted == 0 &&
            character->mCaptureOrder == 0 && character->IsCapturableNow() != FALSE) {
            Vec3 *worldPos = character->GetShapePosition();
            s32 x = worldPos->x - viewOrigin.x - 0x1000 >> 9;
            s32 z = worldPos->z - worldPos->y - viewOrigin.z - 0x600 >> 9;
            s32 crossings = 0;
            s32 isInside;
            s32 segment;
            // Inside means that rays to the left and upward both cross the loop an odd number of times.
            for (segment = 0; segment < pointCount - 1; segment++) {
                point = &points[segment];
                if (DoesSegmentCross(x, z, -100, z, point->mSignedX, point->mSignedY, points[segment + 1].mSignedX,
                                     points[segment + 1].mSignedY)) {
                    crossings++;
                }
            }

            if ((crossings & 1) == 0) {
                isInside = 0;
            } else {
                crossings = 0;
                for (segment = 0; segment < pointCount - 1; segment++) {
                    point = &points[segment];
                    if (DoesSegmentCross(x, z, x, -100, point->mSignedX, point->mSignedY, points[segment + 1].mSignedX,
                                         points[segment + 1].mSignedY)) {
                        crossings++;
                    }
                }

                if ((crossings & 1) != 0) {
                    isInside = 1;
                } else {
                    isInside = 0;
                }
            }
            if (isInside != 0) {
                inside[insideCount] = character;
                insideCount++;
            }
        }
    }

    loopFgm = -1;
    for (i = 0; i < insideCount; i++) {
        Pokemon *looped = inside[i];
        AddCharacterLoop(line, TRUE, looped, &loopFgm, insideCount);
        if (line->mType == LINE_TYPE_KAKUTOU) {
            AddRepeatLoops(line, looped, insideCount);
        }
    }

    if (insideCount <= 0) {
        return FALSE;
    }
    line->mFgmHandles[1].Play(loopFgm);
    return TRUE;
}
