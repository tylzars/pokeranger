#include "ov007/code_020fa3a0_ov007.h"
#include "main/code_01ff8000.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020075cc.h"
#include "main/code_020070c8.h"
#include "main/code_020b132c.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_02001af4.h"
#include "main/code_0206fd84.h"
#include "main/code_0201f8d4.h"
#include "main/code_0209abc0.h"
#include "main/code_02098a3c.h"
#include "main/code_020148d4.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_020b6508.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020b5504.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "main/code_020b494c.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b20e8.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_02096af4.h"
#include "main/code_0201cf54.h"
#include "main/code_0206450c.h"
#include "main/code_02097e70.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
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

DistselectPlayer::DistselectPlayer(s32 isHeroine) {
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

void DistselectPlayer::StartMove(s32 moveKind) {
    Vec3 *positions;
    u16 frames;
    mMoveTimer = 30;
    positions = gDistselectIconPositions[mIsHeroine];
    Vec3 position = *GetPosition();
    Vec3 backTarget;
    Vec3 fadeInTarget;
    Vec3 fadeOutTarget;
    Vec3 centerTarget;
    switch (moveKind) {
        // Nothing passes 0; it moves as DISTSELECT_MOVE_FADE_IN does
        case 0:
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = TRUE;
        case DISTSELECT_MOVE_BACK:
            backTarget = positions[0];
            CopyVec(&mTargetPos, &backTarget);
            break;
        case DISTSELECT_MOVE_FADE_IN:
            fadeInTarget = positions[0];
            CopyVec(&mTargetPos, &fadeInTarget);
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = TRUE;
            break;
        case DISTSELECT_MOVE_FADE_OUT:
            fadeOutTarget = positions[0];
            CopyVec(&mTargetPos, &fadeOutTarget);
            position.z = 0x800;
            SetBillboardPosition(*this, position);
            frames = mMoveTimer;
            mFadeTimer = frames;
            mFadeFrameCount = frames;
            mFadeIn = FALSE;
            break;
        case DISTSELECT_MOVE_TO_CENTER:
            centerTarget = positions[1];
            CopyVec(&mTargetPos, &centerTarget);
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
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeDistselectInit::ModeDistselectInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 1);
    SetBgBank(*this, 2);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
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
    Vec3 lookAtCopy;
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
    lookAtCopy.x = lookAt.x;
    lookAtCopy.y = lookAt.y;
    lookAtCopy.z = lookAt.z;
    CopyVec(&mCamera.mLookAt, &lookAtCopy);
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
            FadeInMainScreen(this, 0x3c);
            mState = DISTSELECT_STATE_FADE_IN;
            break;
        case DISTSELECT_STATE_FADE_IN:
            if (IsSubScreenFadeDone(this) != FALSE) {
                if (IsMainScreenFadeDone(this) != FALSE) {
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
                                    mFgmHandle.Play(0x22);
                                } else if (x >= 136 && x < 204) {
                                    mState = DISTSELECT_STATE_MOVE_WAIT;
                                    mSaveData.mPlayerKind = 1;
                                    mMessageWindow = ShowMessageWithArgs(6, 0xce0005, 0, 0, 0, 0);
                                    mHeroIcon.StartMove(DISTSELECT_MOVE_FADE_OUT);
                                    mHeroineIcon.StartMove(DISTSELECT_MOVE_TO_CENTER);
                                    mFgmHandle.Play(0x22);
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
                    case 14:
                        mFgmHandle.Play(0x22);
                        mState = DISTSELECT_STATE_CONFIRM;
                        CloseMenuIcons(&mPromptButtons, (s8) (u8) choice, MENU_ICON_STATE_RETURN_RELEASE,
                                       MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                        break;
                    case 15:
                        mFgmHandle.Play(0x20);
                        mState = DISTSELECT_STATE_CANCEL;
                        CloseMenuIcons(&mPromptButtons, (s8) (u8) choice, MENU_ICON_STATE_RETURN_RELEASE,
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
                StartMainFadeToBlack(this, 0x3c);
                StopCurrentSoundSeq(0x3c);
                mState = DISTSELECT_STATE_LEAVE;
            }
            break;
        case DISTSELECT_STATE_LEAVE:
            if (IsMainScreenFadeDone(this) != FALSE) {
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
                return 14;
            }
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_B) != 0) {
                return 15;
            }
        }
    }
    return -1;
}

inline void EffectFadeBase::AdvanceEffect() {
    AdvanceEffectBase(this);
}
