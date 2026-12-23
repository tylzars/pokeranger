#include "Distselect/distselect_mode.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sprite/billboard_position_colors.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Graphics/color_fade_class.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Math/vector_arithmetic.h"
#include "Graphics/vblank_interrupt.h"
#include "Memory/new_and_delete.h"
#include "Input/input_key_getters.h"
#include "Menu/menu_screens.h"
#include "Graphics/screen_fade.h"
#include "Message/message_window_show_close.h"
#include "Message/message_window.h"
#include "Save/game_data.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/call_queue.h"
#include "Memory/region_ranges.h"
#include "Memory/range_allocator_global.h"
#include "Graphics/texture_vram_mgr.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "display_mode_and_brightness.h"
#include "Camera/camera.h"
#include "File/data_file_cache_instance.h"
#include "File/data_file_cache_sweep.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Graphics/bg_sizes_set.h"
#include "Graphics/bg_external_screen_map.h"
#include "Graphics/bg_init.h"
#include "Graphics/bg_setup.h"
#include "Memory/new_and_block_alloc.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "Map/map.h"
#include "Message/msg_window_and_mgr.h"
#include "Memory/range_allocator.h"
#include "File/data_file_cache_release.h"
#include "Message/message_bitmap_class.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Memory/region_allocator_global.h"
#include "Mode/sound_mgr_and_game.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Sound/sound_mgr.h"
// The moves of a Distselect icon: back to its side, fading in there, fading out, or to the middle
#define DISTSELECT_MOVE_BACK 1
#define DISTSELECT_MOVE_FADE_IN 2
#define DISTSELECT_MOVE_FADE_OUT 3
#define DISTSELECT_MOVE_TO_CENTER 4

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}

#pragma thumb on

static const Vec4 gDistselectOrthoBounds = {0xc00, -0xc00, -0x1000, 0x1000};
static Vec3 gHeroIconPositions[] = {{-0x500, -0x3e0, 0x400}, {0, -0x3e0, 0x400}};
static Vec3 gHeroineIconPositions[] = {{0x480, -0x3e0, 0x400}, {0, -0x3e0, 0x400}};
static Vec3 *gDistselectIconPositions[] = {gHeroIconPositions, gHeroineIconPositions};

inline EffectFadeBase::EffectFadeBase() {
    mFadeTimer = 0;
    mFadeFrameCount = 0;
}

inline EffectFadeBase::~EffectFadeBase() {}

inline DistselectPlayer::~DistselectPlayer() {}

inline void EffectFadeBase::DrawEffect() {
    DrawEffectBase(this);
}

static inline void UpdateFadeAlpha(EffectFadeBase *effect) {
    if (effect->mFadeTimer != 0) {
        effect->mFadeTimer--;
        s32 alpha = effect->mFadeTimer * 30 / effect->mFadeFrameCount;
        if (effect->mFadeIn != 0) {
            alpha = 30 - alpha;
        }
        SetEffectBaseAlpha(effect, alpha);
    }
}

inline void EffectFadeBase::Update() {
    UpdateFadeAlpha(this);
}

DistselectPlayer::DistselectPlayer(BOOL isHeroine) {
    ConstructColorFadeEx(&mColorFade, 0, 0);
    mTargetPos.z = 0;
    mTargetPos.y = mTargetPos.z;
    mTargetPos.x = mTargetPos.y;
    mMoveTimer = 0;
    mIsHeroine = isHeroine;
    mShrinkPerFrame = 0x1000;
    mShrinking = FALSE;
    mShrinkTimer = 0;
    SetEffectBasePolygonId(this, 0x15);
    SetEffectBaseAlpha(this, 0x1e);
    if (isHeroine == FALSE) {
        LoadEffectBaseFile(this, "mainmenu/icon_hero.dat");
    } else {
        LoadEffectBaseFile(this, "mainmenu/icon_heroine.dat");
    }
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(*this, mStandDesc);
    mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    SetBillboardPosition(*this, *gDistselectIconPositions[mIsHeroine]);
    mDrawFlags |= BILLBOARD_FLAG_REVERSE_PARTS;
}

void DistselectPlayer::Update() {
    UpdateMove();
    UpdateShrink();
    UpdateColorFade();
    UpdateFadeAlpha(this);
}

void DistselectPlayer::DrawEffect() {
    s32 alpha = GetEffectBaseAlpha(this);
    s8 polygonId = GetEffectBasePolygonId(this);
    if (alpha != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, polygonId, alpha, 0);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

void DistselectPlayer::UpdateMove() {
    Vec3 position;
    if (mMoveTimer != 0) {
        Vec3 *current = GetPosition();
        position.x = current->x;
        position.y = current->y;
        position.z = current->z;
        if (mTargetPos.x > position.x) {
            position.x += (mTargetPos.x - position.x) / mMoveTimer;
        } else if (mTargetPos.x < position.x) {
            position.x -= (position.x - mTargetPos.x) / mMoveTimer;
        }
        if (mTargetPos.y > position.y) {
            position.y += (mTargetPos.y - position.y) / mMoveTimer;
        } else if (mTargetPos.y < position.y) {
            position.y -= (position.y - mTargetPos.y) / mMoveTimer;
        }
        mMoveTimer--;
        SetBillboardPosition(*this, position);
    }
}

// Only the center move ends at the second position; the other kinds differ in fade and start depth.
void DistselectPlayer::StartMove(s32 moveKind) {
    Vec3 *positions;
    u16 frames;
    mMoveTimer = 30;
    positions = gDistselectIconPositions[mIsHeroine];
    Vec3 position = *GetPosition();
    switch (moveKind) {
        // Nothing passes 0; it moves as DISTSELECT_MOVE_FADE_IN does
        case 0:
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = TRUE;
        case DISTSELECT_MOVE_BACK:
            CopyPosition(&mTargetPos, &positions[0]);
            break;
        case DISTSELECT_MOVE_FADE_IN:
            CopyPosition(&mTargetPos, &positions[0]);
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = TRUE;
            break;
        case DISTSELECT_MOVE_FADE_OUT:
            CopyPosition(&mTargetPos, &positions[0]);
            position.z = 0x800;
            SetBillboardPosition(*this, position);
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = FALSE;
            break;
        case DISTSELECT_MOVE_TO_CENTER:
            CopyPosition(&mTargetPos, &positions[1]);
            position.z = 0x400;
            SetBillboardPosition(*this, position);
            break;
    }
}

void DistselectPlayer::UpdateShrink() {
    if (mShrinking != 0) {
        Vec3 scale = mScale;
        if (mShrinkTimer != 0) {
            scale.x -= mShrinkPerFrame;
            scale.y -= mShrinkPerFrame;
            scale.z -= mShrinkPerFrame;
            mScale.x = scale.x;
            mScale.y = scale.y;
            mScale.z = scale.z;
            mShrinkTimer--;
            if (mShrinkTimer == 0) {
                mShrinking = FALSE;
            }
            if (mShrinkTimer == 90) {
                StartColorFade(&mColorFade, 0x7fff, 31, 30);
            }
        }
    }
}

void DistselectPlayer::StartShrink() {
    mShrinking = TRUE;
    mShrinkTimer = 150;
    mShrinkPerFrame = 16;
    mScale.x = 0x1000;
    mScale.y = 0x1000;
    mScale.z = 0x1000;
}

void DistselectPlayer::UpdateColorFade() {
    if (AdvanceColorFade(&mColorFade) != FALSE) {
        u8 alpha = mColorFade.mAlpha;
        u16 color = mColorFade.mColor;
        mPaletteBlend.mTintColor = color;
        mPaletteBlend.mTintWeight = alpha;
        mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
    }
}

void ModeDistselectVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

ModeDistselectInit::ModeDistselectInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 1);
    SetBgBank(*this, 2);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 0x10, 0x10);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x108;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x20c;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    ResetVramHeaps(gTextureVramMgr, 0x20000, 0x10000);
    SetRegionRanges(gRegionAllocator, 0, 0, 0x4000, 0x8000, 0x8000, 0xc000, 0xc000, 0x10000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, ModeDistselectVBlank);
}

// Sets up district selection: fresh save data, the camera, the background and both icons.
ModeDistselect::ModeDistselect()
    : mHeroIcon(0), mHeroineIcon(1), mPromptButtons(0, 2), mMessageWindow(0), mCharmakeBackFile(0), mCharmakeBackBg(0) {
    Vec3 cameraPosition;
    Vec3 lookAt;
    DataFile pack;
    CompressibleFile file;
    BgDesc *bgDesc;
    mBrightness = 0;
    mState = DISTSELECT_STATE_START;
    InitSaveData(&mSaveData);
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = gDistselectOrthoBounds.x;
    mCamera.mBottom = gDistselectOrthoBounds.y;
    mCamera.mFovSinOrLeft = gDistselectOrthoBounds.z;
    mCamera.mFovCosOrRight = gDistselectOrthoBounds.wComponent;
    SetVec(&cameraPosition, 0, 0, 0x1000);
    SetCameraPosition(&mCamera, &cameraPosition);
    SetVec(&lookAt, 0, 0, 0);
    CopyPosition(&mCamera.mLookAt, &lookAt);
    ClearDataFile(&pack);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/charmake_back.dat");
    mCharmakeBackFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mCharmakeBackFile, 0);
    DC_FlushRange(mCharmakeBackFile, GetFileDataSize(&file));
    LoadDataFileData(&pack, mCharmakeBackFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&pack, "charmake_backDesc");
    SetBgScreenEntryCount(&mCharmakeBackBg, 0x400);
    SetBgScreenMap(&mCharmakeBackBg, &mScreenMap);
    InitBg(&mCharmakeBackBg, 3, 0x4000, 0xa0, 0x400);
    SetupBg(&mCharmakeBackBg, bgDesc, 3, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
    mHeroIcon.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    mHeroineIcon.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
}

ModeDistselect::~ModeDistselect() {
    if (mCharmakeBackFile != NULL) {
        FreeBlock(mCharmakeBackFile);
        mCharmakeBackFile = NULL;
    }
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
        delete mMessageWindow;
    }
    RemoveUnusedDataFiles(GetDataFileCache());
    SetIntrHandler(1, NULL);
}

static inline BOOL IsDistselectPlayerMoving(DistselectPlayer *player) {
    return player->mMoveTimer != 0 ? TRUE : FALSE;
}

// Runs the screen for choosing boy or girl: fade in, pick by touch, confirm, then start the game.
FactoryBase *ModeDistselect::UpdateMode() {
    UpdateMessageWindows(&mWindowMgr);
    switch (mState) {
        case DISTSELECT_STATE_START:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
            FadeInMainScreen(0x3c);
            mState = DISTSELECT_STATE_FADE_IN;
            break;
        case DISTSELECT_STATE_FADE_IN:
            if (IsSubScreenFadeDone() != FALSE) {
                if (IsMainScreenFadeDone() != FALSE) {
                    MessageWindow *window;
                    mMessageWindow = ShowMessageWithArgs(6, 0xce0001, 0, 0, 0, 0);
                    window = mMessageWindow;
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                    mState = DISTSELECT_STATE_CHOOSE;
                }
            }
            break;
        case DISTSELECT_STATE_CHOOSE:
            if (IsDistselectPlayerMoving(&mHeroIcon) == FALSE) {
                if (IsDistselectPlayerMoving(&mHeroineIcon) == FALSE) {
                    if (IsMessageWindowBusy(6) == FALSE) {
                        if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
                            s32 x = gInputMgr->mInput.mTouchX;
                            s32 y = gInputMgr->mInput.mTouchY;
                            if (y >= 26 && y <= 126) {
                                if (x >= 48 && x < 116) {
                                    mState = DISTSELECT_STATE_MOVE_WAIT;
                                    mSaveData.mPlayerKind = 0;
                                    mMessageWindow = ShowMessageWithArgs(6, 0xce0004, 0, 0, 0, 0);
                                    mHeroIcon.StartMove(DISTSELECT_MOVE_TO_CENTER);
                                    mHeroineIcon.StartMove(DISTSELECT_MOVE_FADE_OUT);
                                    mFgmHandle.Play(SE_ENTER_B);
                                } else if (x >= 136 && x < 204) {
                                    mState = DISTSELECT_STATE_MOVE_WAIT;
                                    mSaveData.mPlayerKind = 1;
                                    mMessageWindow = ShowMessageWithArgs(6, 0xce0005, 0, 0, 0, 0);
                                    mHeroIcon.StartMove(DISTSELECT_MOVE_FADE_OUT);
                                    mHeroineIcon.StartMove(DISTSELECT_MOVE_TO_CENTER);
                                    mFgmHandle.Play(SE_ENTER_B);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case DISTSELECT_STATE_MOVE_WAIT:
            if (IsDistselectPlayerMoving(&mHeroIcon) == FALSE) {
                if (IsDistselectPlayerMoving(&mHeroineIcon) == FALSE) {
                    OpenMenuIcons(&mPromptButtons, 0x1c, 0x80, 0x60, 30, 0);
                    mState = DISTSELECT_STATE_ASK;
                }
            }
            break;
        case DISTSELECT_STATE_ASK:
            if (IsAnyMenuIconOpen(&mPromptButtons) != FALSE) {
                s32 choice = GetPromptButton(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (choice) {
                    case MENU_ICON_KIND_YES:
                        mFgmHandle.Play(SE_ENTER_B);
                        mState = DISTSELECT_STATE_CONFIRM;
                        CloseMenuIcons(&mPromptButtons, (u8) choice, MENU_ICON_STATE_RETURN_RELEASE,
                                       MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                        break;
                    case MENU_ICON_KIND_NO:
                        mFgmHandle.Play(SE_CLOSE_B);
                        mState = DISTSELECT_STATE_CANCEL;
                        CloseMenuIcons(&mPromptButtons, (u8) choice, MENU_ICON_STATE_RETURN_RELEASE,
                                       MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                        break;
                }
            }
            break;
        case DISTSELECT_STATE_CANCEL:
            // A refusal slides the two back and asks again.
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                if (mSaveData.mPlayerKind == 0) {
                    mHeroIcon.StartMove(DISTSELECT_MOVE_BACK);
                    mHeroineIcon.StartMove(DISTSELECT_MOVE_FADE_IN);
                } else {
                    mHeroIcon.StartMove(DISTSELECT_MOVE_FADE_IN);
                    mHeroineIcon.StartMove(DISTSELECT_MOVE_BACK);
                }
                mMessageWindow = ShowMessageWithArgs(6, 0xce0001, 0, 0, 0, 0);
                mState = DISTSELECT_STATE_CHOOSE;
            }
            break;
        case DISTSELECT_STATE_CONFIRM:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                CloseMessageWindow(6);
                if (mSaveData.mPlayerKind == 0) {
                    mHeroIcon.StartShrink();
                } else {
                    mHeroineIcon.StartShrink();
                }
                mState = DISTSELECT_STATE_FADE_OUT;
            }
            break;
        case DISTSELECT_STATE_FADE_OUT:
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                delete mMessageWindow;
            }
            // Darken the background while the chosen character shrinks, then fade out.
            if (mBrightness > -0x10000) {
                mBrightness -= 0x222;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 30, mBrightness >> 12);
            } else if (mHeroIcon.mShrinking == 0 && mHeroineIcon.mShrinking == 0) {
                StartMainFadeToBlack(0x3c);
                StopCurrentSoundSeq(0x3c);
                mState = DISTSELECT_STATE_LEAVE;
            }
            break;
        case DISTSELECT_STATE_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                ApplySaveData(gGameData, &mSaveData);
                SetupStartAtMission1010(gGameData);
                return gFactoryModeField;
            }
            break;
    }
    mHeroIcon.Update();
    mHeroineIcon.Update();
    UpdateMenuIcons(&mPromptButtons);
    return NULL;
}

void ModeDistselect::DrawMode() {
    if (mCamera.SetupView() != FALSE) {
        mHeroIcon.DrawEffect();
        mHeroineIcon.DrawEffect();
        mCamera.ReleaseView();
    }
}

s32 ModeDistselect::GetPromptButton(s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&mPromptButtons) != FALSE) {
        if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
            u8 button = GetTouchedMenuIcon(&mPromptButtons, x, y);
            if (button != 0) {
                return button;
            }
        }
        if (gMenuKeysEnabled == 1 && mPromptButtons.mOpenTimer == 0) {
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_A) != 0) {
                return MENU_ICON_KIND_YES;
            }
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_B) != 0) {
                return MENU_ICON_KIND_NO;
            }
        }
    }
    return -1;
}

inline void EffectFadeBase::AdvanceEffect() {
    AdvanceEffectBase(this);
}
