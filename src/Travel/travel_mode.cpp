#include "Travel/travel_mode.h"
#include "Mode/sound_mgr_and_game.h"
#include "Mode/mode_mgr_classes.h"
#include "Mode/mode_bank.h"
#include "Save/game_data.h"
#include "Graphics/screen_fade.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Trial/trial.h"
#include "Graphics/vblank_interrupt.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file.h"
#include "File/file_init_and_open.h"
#include "Graphics/call_queue.h"
#include "Sound/sound_mgr.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_set_desc.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Sprite/obj.h"
#include "File/file_system_and_microphone.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "texture_and_clear_image_loading.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "Player/player_data.h"
#include "Mission/mission_data_and_triggers.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Script/script_commands.h"
#include "Player/player_states_and_movement.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "highest_bit.h"
#include "Capture/flash_palette_and_table_includes.h"

static const u16 gTravelShinePalette[2] = {0x7fff, 0x7fff};
static const u8 gTravelShineTexels[128] = {
    0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10,
    0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40,
    0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81,
    0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9,
    0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9,
    0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08,
    0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1,
};
static TravelTitleVramOffsets *gTravelTitleVramOffsets;

inline TravelTitleVramOffsets::TravelTitleVramOffsets() {
    mNextTexOffset = 0;
    mNextPlttOffset = 0;
    gTravelTitleVramOffsets = this;
}

inline TravelTitleVramOffsets::~TravelTitleVramOffsets() {
    gTravelTitleVramOffsets = NULL;
}

// Copies a billboard's texture and palette from memory to the next free video memory.
TravelTitleUploadedBillboard::TravelTitleUploadedBillboard(TravelTitleTexFormat format, const u8 *texels, s32 width,
                                                           s32 height, const u16 *palette, s32 paletteSize) {
    u32 texSize;
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mTexOffset = gTravelTitleVramOffsets->mNextTexOffset;
    mPlttOffset = palette != NULL ? gTravelTitleVramOffsets->mNextPlttOffset : -1;
    VBlankIntrWait();
    // The table holds half the bits per texel of each format.
    u32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(texels, gTravelTitleVramOffsets->mNextTexOffset, texSize);
    GX_EndLoadTex();
    if (palette != NULL) {
        GX_BeginLoadTexPltt();
        LoadTexPltt(palette, gTravelTitleVramOffsets->mNextPlttOffset, paletteSize);
        EndLoadTexPltt();
        gTravelTitleVramOffsets->mNextPlttOffset += paletteSize;
    }
    gTravelTitleVramOffsets->mNextTexOffset += texSize;
}

// Loads a billboard's texture and palette files into the next free video memory.
TravelTitleLoadedBillboard::TravelTitleLoadedBillboard(TravelTitleTexFormat format, const char *texPath, s32 width,
                                                       s32 height, const char *plttPath, s32 plttSize) {
    u32 texSize;
    CompressibleFile texFile;
    void *buffer;
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mTexOffset = gTravelTitleVramOffsets->mNextTexOffset;
    mPlttOffset = plttPath != NULL ? gTravelTitleVramOffsets->mNextPlttOffset : -1;
    VBlankIntrWait();
    u32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    InitAndOpenFile(&texFile, texPath);
    buffer = AllocBlock(((GetFileDataSize(&texFile) >> 2) + 1) << 2);
    ReadFileData(&texFile, buffer, 0);
    DC_FlushRange(buffer, GetFileDataSize(&texFile));
    GX_BeginLoadTex();
    GX_LoadTex(buffer, gTravelTitleVramOffsets->mNextTexOffset, texSize);
    GX_EndLoadTex();
    ::operator delete(buffer);
    if (plttPath != NULL) {
        CompressibleFile plttFile;
        InitAndOpenFile(&plttFile, plttPath);
        buffer = AllocBlock(((GetFileDataSize(&plttFile) >> 2) + 1) << 2);
        ReadFileData(&plttFile, buffer, 0);
        DC_FlushRange(buffer, GetFileDataSize(&plttFile));
        GX_BeginLoadTexPltt();
        LoadTexPltt(buffer, gTravelTitleVramOffsets->mNextPlttOffset, plttSize);
        EndLoadTexPltt();
        gTravelTitleVramOffsets->mNextPlttOffset += plttSize;
        ::operator delete(buffer);
        if (IsFileOpen(&plttFile) != FALSE) {
            FS_CloseFile(&plttFile);
        }
    }
    gTravelTitleVramOffsets->mNextTexOffset += texSize;
    if (IsFileOpen(&texFile) != FALSE) {
        FS_CloseFile(&texFile);
    }
}

static inline void SetTravelTitleTexParam(TravelTitleTexFormat format, u32 texOffset, u32 sizeS, u32 sizeT, u32 field29,
                                          u32 lowWrapBits, u32 highWrapBits) {
    reg_G3_TEXIMAGE_PARAM = (texOffset >> 3) | (format << 26) | 0x40000000 | (sizeS << 20) | (sizeT << 23) |
                            (lowWrapBits << 16) | (highWrapBits << 18) | (field29 << 29);
}

// Binds the texture and palette for the next polygons
void TravelTitleBillboard::SetTexture(u32 field29, u32 lowWrapBits, u32 highWrapBits) {
    u32 sizeT, sizeS;
    u32 texOffset = mTexOffset;
    sizeT = GetHighestBit(mHeight - 1) - 2;
    sizeS = GetHighestBit(mWidth - 1) - 2;
    SetTravelTitleTexParam(mFormat, texOffset, sizeS, sizeT, field29, lowWrapBits, highWrapBits);
    if (mPlttOffset != -1) {
        u32 shiftReduction = 0;
        if (mFormat == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mPlttOffset >> (4 - shiftReduction);
    }
}

void TravelTitleBillboard::Draw(s32 x, s32 y, s32 z) {
    s32 centerX = (x - 0x80000) / 128;
    s32 centerY = -(y - 0x60000) / 96;
    s32 halfWidth = (mWidth << 12) >> 8;
    s32 halfHeight = (mHeight << 12) / 192;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(centerX - halfWidth, centerY + halfHeight);
    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(z);
    reg_G3_TEXCOORD = PACK_LOW_HALFWORD_S16(mWidth << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY + halfHeight);
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(mWidth << 4, mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY - halfHeight);
    reg_G3_TEXCOORD = PACK_HIGH_HALFWORD_S16(mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX - halfWidth, centerY - halfHeight);
}

ModeTravelInit::ModeTravelInit() {
    QueueClearVideoMemory(*this);
    VBlankIntrWait();
    SetTexBank(*this, 3);
    SetTexPlttBank(*this, 0x10);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1100;
    SetSubVisiblePlanes(0);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 4, 1);
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG0_PRIORITY, 0);
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    SetObjBank(*this, 0x60);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    SetIntrHandler(1, ModeTravelVBlank);
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
}

void ModeTravelVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

ModeTravel::ModeTravel()
    : mRangerLogo(TRAVEL_TITLE_TEX_FORMAT_1, "/title/ranger_logo_final_t.dat", 196, 0x66,
                  "/title/ranger_logo_final_p.dat", 0x200),
      mRangerLogoBack(TRAVEL_TITLE_TEX_FORMAT_1, "/title/ranger_logo_final_back_t.dat", 181, 0x73,
                      "/title/ranger_logo_final_back_p.dat", 0x200),
      mTitleMainBack(TRAVEL_TITLE_TEX_FORMAT_1, "/title/title_main_back_t.dat", 130, 0x5a,
                     "/title/title_main_back_p.dat", 0x40),
      mTitleMainStar(TRAVEL_TITLE_TEX_FORMAT_6, "/title/title_main_star_t.dat", 253, 0x32,
                     "/title/title_main_star_p.dat", 0x40),
      mShine(TRAVEL_TITLE_TEX_FORMAT_6, gTravelShineTexels, 16, 8, gTravelShinePalette, 16),
      mPokemonA(TRAVEL_TITLE_TEX_FORMAT_4, "/title/pokemonA_t.dat", 256, 0xc0, "/title/pokemonA_p.dat", 0x200),
      mPlayerObj(0, 0),
      mSparkObj(0, 0), mElapsedFrames(0) {
    ResetVramHeap(&gObjMainMgr->mCharsVramMgr.mVramHeap, 0x8000);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
        mPlayerObj.LoadDataFile("/travel/hero.dat");
    } else {
        mPlayerObj.LoadDataFile("/travel/heroine.dat");
    }
    SetObjDesc(&mPlayerObj, mPlayerObj.FindDesc("standObjDesc"), 8, TRUE);
    SetObjParked(&mPlayerObj, TRUE);
    mSparkObj.LoadDataFile("/travel/spark.dat");
    SetObjDesc(&mSparkObj, mSparkObj.FindDesc("standObjDesc"), 2, TRUE);
    SetObjParked(&mSparkObj, TRUE);
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
}

ModeTravel::~ModeTravel() {
    DisableBankForTex();
    DisableBankForTexPltt();
    DisableBankForOBJ();
    SetIntrHandler(1, NULL);
    StopSoundSeq(gSound, 0x50);
    SetIntrHandler(1, NULL);
}

FactoryBase *ModeTravel::UpdateMode() {
    if (mElapsedFrames == TRAVEL_FADE_IN_FRAME) {
        FadeInMainScreen(TRAVEL_FADE_FRAMES);
    } else if (mElapsedFrames == TRAVEL_FADE_OUT_FRAME) {
        StartMainScreenFadeToWhite(TRAVEL_FADE_FRAMES);
    }
    if (mElapsedFrames == TRAVEL_SPARK_FRAME) {
        gModeMgr->LoadKind3SoundGroup(GROUP_TITLE_ARRANGE10);
        mFgmHandle.Play(SE_TITLE_STAR);
    }
    if (mElapsedFrames > TRAVEL_PLAYER_FRAME && mElapsedFrames < TRAVEL_SPARK_RETURN_FRAME) {
        if (mElapsedFrames % 49 == 20) {
            mFgmHandle.Play(SE_FLAP);
        }
    }
    if (mElapsedFrames == TRAVEL_SPARK_RETURN_FRAME) {
        mFgmHandle.Play(SE_OP_EFFECT);
    }
    mElapsedFrames++;
    if (mElapsedFrames >= TRAVEL_END_FRAME) {
        SetupStartAtMission1011(gGameData);
        return gFactoryModeField;
    }
    return NULL;
}

// Draws the travel scene: background, player, sparkle and logo, each during its own span of frames.
void ModeTravel::DrawMode() {
    u32 frame;
    s32 playerX;
    s32 shineX;
    s32 sparkX;
    s32 sparkCoord;
    s32 remaining;
    if (mElapsedFrames != 0) {
        G3X_InitMtxStack();
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        reg_G3_COLOR = 0x7fff;
        mPokemonA.SetTexture(0, 3, 3);
        reg_G3_POLYGON_ATTR = 0x1f00d0;
        reg_G3_BEGIN_VTXS = 1;
        mPokemonA.Draw(0x80000, 0x60000, 0);
        reg_G3_END_VTXS = 0;
        frame = mElapsedFrames;
        if (frame > TRAVEL_PLAYER_FRAME && frame < TRAVEL_SPARK_RETURN_FRAME) {
            // The player drifts across on a wave.
            SetObjParked(&mPlayerObj, FALSE);
            playerX = (s32) ((240 - (frame - TRAVEL_PLAYER_FRAME)) << 9) / 240;
            SetObjPosition(&mPlayerObj, playerX - 128,
                           SIN_OF_ANGLE((s32) (mElapsedFrames * 100) & 0xffff) / 0x400 + 100);
        } else {
            SetObjParked(&mPlayerObj, TRUE);
        }
        frame = mElapsedFrames;
        if (frame > TRAVEL_SPARK_FRAME && frame < TRAVEL_LOGO_FRAME) {
            if (frame > 210) {
                s32 progress;
                if (frame == 211) {
                    RewindObjAnim(&mSparkObj);
                }
                progress = ((mElapsedFrames - 210) << 12) / 60;
                SetObjParked(&mSparkObj, FALSE);
                sparkCoord = (progress << 7) / 0x1000;
                SetObjPosition(&mSparkObj, sparkCoord + 200, 120 - MUL_FIXED12_ROUNDED(progress, progress) / 100);
            } else if (frame > 174) {
                SetObjParked(&mSparkObj, TRUE);
            } else if (frame == 151) {
                RewindObjAnim(&mSparkObj);
            } else {
                SetObjPosition(&mSparkObj, 200, 120);
                SetObjParked(&mSparkObj, FALSE);
            }
        } else if (frame > TRAVEL_SPARK_RETURN_FRAME && frame < TRAVEL_FADE_OUT_FRAME) {
            // The sparkle spirals in on a shrinking circle.
            s32 i;
            s32 j;
            remaining = 0x1000 - (s32) ((frame - TRAVEL_SPARK_RETURN_FRAME) << 12) / 240;
            SetObjParked(&mSparkObj, FALSE);
            sparkX = 54;
            sparkCoord = 144;
            i = (remaining >> 4) * 2;
            sparkX += gSinCosTable[i + 1] * 256 / 0x1000 - 256;
            sparkCoord += -gSinCosTable[i] * 256 / 0x1000;
            j = (((remaining * 36) & 0xffff) >> 4) * 2;
            sparkX += MUL_FIXED12_ROUNDED_S64(-gSinCosTable[j], (remaining * 10 / 0x200));
            sparkCoord += MUL_FIXED12_ROUNDED_S64(gSinCosTable[j + 1], (remaining * 10 / 0x200));
            SetObjPosition(&mSparkObj, sparkX, sparkCoord);
        } else {
            SetObjParked(&mSparkObj, TRUE);
        }
        frame = mElapsedFrames;
        if (frame > TRAVEL_LOGO_FRAME && frame < TRAVEL_PLAYER_FRAME) {
            s32 logoFrames = frame - TRAVEL_LOGO_FRAME;
            s32 alpha;
            if (logoFrames == 60) {
                PlaySharedStream(&mStreamSoundOwner, STRM_TITLE10, TRUE);
            }
            // The logo fades in, holds and fades out.
            if (logoFrames <= 120) {
                alpha = 0;
            } else if (logoFrames > 120 && logoFrames < 240) {
                alpha = (logoFrames - 120) * 30 / 120;
            } else if (logoFrames > 0x21c) {
                alpha = (0x294 - logoFrames) * 30 / 120;
            } else {
                alpha = 30;
            }
            if (alpha != 0) {
                u32 alphaBits = alpha << 16;
                u32 polygonAttr = alphaBits | 0x210000c0;
                reg_G3_POLYGON_ATTR = polygonAttr;
                mRangerLogo.SetTexture(1, 3, 3);
                reg_G3_BEGIN_VTXS = 1;
                mRangerLogo.Draw(0x92000, 0x44000, -10);
                reg_G3_END_VTXS = 0;
                reg_G3_POLYGON_ATTR = polygonAttr;
                mRangerLogoBack.SetTexture(1, 3, 3);
                reg_G3_BEGIN_VTXS = 1;
                mRangerLogoBack.Draw(0x89000, 0x42000, -9);
                reg_G3_END_VTXS = 0;
                mShine.SetTexture(0, 1, 1);
                reg_G3_POLYGON_ATTR = alphaBits | 0x40c0;
                // The shine sweeps from side to side, in one step out of every sixteen.
                if (((logoFrames - 80) / 40) % 16 == 0) {
                    reg_G3_BEGIN_VTXS = 1;
                    logoFrames -= 80;
                    shineX = ((logoFrames % 40) * 9000) / 40 - 4500;
                    reg_G3_TEXCOORD = 0;
                    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(shineX - 0x52c);
                    reg_G3_VTX_16 = 0xfff6;
                    reg_G3_TEXCOORD = 0x200;
                    reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(shineX + 0x2d4);
                    reg_G3_TEXCOORD = 0x00800200;
                    reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(shineX + 0x52c) | 0x3e800000;
                    reg_G3_TEXCOORD = 0x800000;
                    reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(shineX - 0x2d4) | 0x3e800000;
                    reg_G3_END_VTXS = 0;
                }
            }
        }
    }
}
