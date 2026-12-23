#include "ov000/code_020fa3a0.h"
#include "main/code_020b7ce0.h"
#include "main/code_020dc684.h"
#include "main/code_020b1064.h"
#include "main/code_02006e80.h"
#include "main/code_0202c370.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_0201f150.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201f8d4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02096af4.h"
#include "main/code_02098a3c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_02000dd8.h"
#include "main/code_020b46fc.h"
#include "main/code_020b6508.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201cf54.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_020621d8.h"
#include "main/code_0201ce4c.h"
#include "main/code_020295fc.h"
#include "main/code_02096248.h"
#include "main/code_0201c968.h"
#include "main/code_02001afc.h"
#include "main/code_0200140c.h"
#include "main/code_020a9470.h"
#include "code_020c833c.h"
#include "cpu_copy_fill_2.h"
#include "main/code_02001418.h"
#include "main/code_02001af4.h"
#include "main/code_02029e68.h"
#include "main/code_02097f4c.h"
#include "main/code_0209abc0.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "code_020c4954.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02001650.h"
#define FILE_SELECT_STATE_LOAD_WAIT 1
#define FILE_SELECT_STATE_ERROR_FADE 2
#define FILE_SELECT_STATE_ERROR_SHOW 3
#define FILE_SELECT_STATE_ERROR_WAIT 4
#define FILE_SELECT_STATE_ENTER 5
#define FILE_SELECT_STATE_TITLE 6
#define FILE_SELECT_STATE_MENU_OPEN 7
#define FILE_SELECT_STATE_MENU 8
#define FILE_SELECT_STATE_MENU_CLOSE 9
#define FILE_SELECT_STATE_LEAVE 10
#define FILE_SELECT_STATE_RESUME_FADE 11
#define FILE_SELECT_STATE_RESUME_ASK 12
#define FILE_SELECT_STATE_RESUME_ASK_WAIT 13
#define FILE_SELECT_STATE_RESUME_ANSWER 14
#define FILE_SELECT_STATE_RESUME_YES_FADE 15
#define FILE_SELECT_STATE_RESUME_LOAD 16
#define FILE_SELECT_STATE_DISCARD_ASK 17
#define FILE_SELECT_STATE_DISCARD_ASK_WAIT 18
#define FILE_SELECT_STATE_DISCARD_ANSWER 19
#define FILE_SELECT_STATE_DISCARD 20
#define FILE_SELECT_STATE_NEW_GAME_FADE 21
#define FILE_SELECT_STATE_NEW_GAME_FADE_IN 22
#define FILE_SELECT_STATE_NEW_GAME_WARNING 23
// menu kinds: with or without a saved game, with or without the communication item
#define FILE_MENU_KIND_NEW_COMMU 0
#define FILE_MENU_KIND_SAVE_COMMU 1
#define FILE_MENU_KIND_NEW 2
#define FILE_MENU_KIND_SAVE 3
// choice ids of the file menu items
#define FILE_CHOICE_CONTINUE 1
#define FILE_CHOICE_NEW_GAME 2
#define FILE_CHOICE_SET_UP 3
#define FILE_CHOICE_COMMU 4

static const MessageColors gFileMenuTextColors = {1, 5, 15};
static const MessageColors gFileMenuHighlightColors = {3, 5, 15};
static ModeTitle *gModeTitle;
static FileMenuItem gFileMenuNewCommu[4] = {
    {0, 4, FILE_CHOICE_NEW_GAME, 0, 0, 0},
    {0, 4, FILE_CHOICE_COMMU, 3, 0x28, 0x38},
    {0, 4, FILE_CHOICE_SET_UP, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static FileMenuItem gFileMenuSaveCommu[4] = {
    {0, 8, FILE_CHOICE_CONTINUE, 1, 0, 0x40},
    {0, 4, FILE_CHOICE_NEW_GAME, 0, 0, 0},
    {0, 4, FILE_CHOICE_COMMU, 3, 0x68, 0x78},
    {0, 4, FILE_CHOICE_SET_UP, 2, 0, 0},
};
static FileMenuItem gFileMenuNew[4] = {
    {0, 4, FILE_CHOICE_NEW_GAME, 0, 0, 0},
    {0, 4, FILE_CHOICE_SET_UP, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static FileMenuItem gFileMenuSave[4] = {
    {0, 8, FILE_CHOICE_CONTINUE, 1, 0, 0x40},
    {0, 4, FILE_CHOICE_NEW_GAME, 0, 0, 0},
    {0, 4, FILE_CHOICE_SET_UP, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static FileMenuItem *gFileMenuTables[4] = {gFileMenuNewCommu, gFileMenuSaveCommu, gFileMenuNew, gFileMenuSave};
static s32 gFileMenuTextIds[5] = {0xd40080, 0xd40088, 0xd40082, 0xd40083, 0xd40084};

BOOL ModeTitleMsgWindow::ContainsPoint(s32 x, s32 y) {
    if (mTouchDisabled == 0) {
        u8 row = mRow;
        u8 col = mCol;
        if (x > col * 8 && x < (col + mWidthMax) * 8 && y > row * 8 && y < (row + mHeightMax) * 8) {
            return TRUE;
        }
    }
    return FALSE;
}

void ModeTitleVBlank() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

ModeTitleInit::ModeTitleInit() {
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, -16);
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetSubBgBank(*this, 4);
    SetTexPlttBank(*this, 0x70);
    SetSubObjBank(*this, 0x100);
    SetMainVisiblePlanes(this, 0x11);
    SetSubVisiblePlanes(this, 0);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 4, 1);
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_MAIN_BG0_PRIORITY, 0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_BG0_MOSAIC_ENABLED, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x108;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_BG1_MOSAIC_ENABLED, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x210;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_BG2_MOSAIC_ENABLED, 0);
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x31c;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    QueueCallOneArg(gCallQueue, QUEUED_CALL_SET_SUB_BG3_MOSAIC_ENABLED, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    SetRegionRangesEx(gRegionAllocator, 0, 0, 0, 0, 0, 0, 0, 0, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x1c000,
                      0x1c000, 0x20000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, ModeTitleVBlank);
}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(a))), HeapExp((u32 *) get(), a) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

ModeTitle::ModeTitle() : mHeap(0x20000), mMenu(0), mTargetVolume(-1), mVolumeFadeTimer(0) {
    SetMenu(30, TRUE);
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
    gModeMgr->LoadKind3SoundGroup(GROUP_TITLE);
    FadeInMainScreen(this, 60);
    gModeTitle = this;
}

ModeTitle::~ModeTitle() {
    SetIntrHandler(1, NULL);
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2S_DB_BLDCNT = 0;
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
    if (mMenu != NULL) {
        delete mMenu;
        mMenu = NULL;
    }
    RemoveUnusedDataFiles(GetDataFileCache());
}

FactoryBase *ModeTitle::UpdateMode() {
    s32 nextMenu;
    s32 menu;
    mAnimation.Update();
    UpdateMessageWindows(&mWindowMgr);
    {
        HeapSwap heapScope(&mHeap);
        nextMenu = mMenu->UpdateMenu();
    }
    menu = mMenu->GetMenuId();
    if (nextMenu != menu) {
        if (nextMenu == 26) {
            switch (mMenu->GetMenuExitChoice()) {
                case 0:
                case FILE_CHOICE_SET_UP:
                    break;
                case FILE_CHOICE_CONTINUE:
                    return gFactoryModeField;
                case FILE_CHOICE_NEW_GAME:
                    return gFactoryModeLetter;
                case FILE_CHOICE_COMMU:
                    return gFactoryModeCommu;
            }
        } else {
            SetMenu(nextMenu, FALSE);
        }
    }
    UpdateVolumeFade();
    return NULL;
}

void ModeTitle::DrawMode() {
    mAnimation.Draw();
}

void ModeTitle::SetMenu(s32 menu, s32 isFirstMenu) {
    MenuParams carried;
    ClearMenuParams(&carried);
    if (mMenu != NULL) {
        mMenu->WriteParams(&carried);
        delete mMenu;
    }
    {
        HeapSwap heapScope(&mHeap);
        switch (menu) {
            case 21:
                mMenu = new MenuSetUpSub(carried);
                break;
            case 30:
                mMenu = (MenuBase *) new MenuFileSelect(carried, isFirstMenu);
                break;
        }
    }
}

void ModeTitle::FadeVolume(s32 volume, s32 frames) {
    if (frames != 0) {
        mTargetVolume = volume;
        mVolumeFadeTimer = frames;
    } else {
        mAnimation.StoreStreamVolume(volume);
    }
}

void ModeTitle::UpdateVolumeFade() {
    s32 volume;
    s32 target;
    s32 step;
    if (mVolumeFadeTimer != 0) {
        volume = mAnimation.GetStreamVolume();
        target = mTargetVolume;
        step = (target - volume) / mVolumeFadeTimer;
        if (target > volume) {
            volume += step;
            if (target <= volume) {
                volume = target;
            }
        } else if (target < volume) {
            volume += step;
            if (target >= volume) {
                volume = target;
            }
        }
        mVolumeFadeTimer--;
        mAnimation.StoreStreamVolume(volume);
    }
}

// Builds the file select menu: the player summary, the menu kind and the item windows.
MenuFileSelect::MenuFileSelect(const MenuParams &params, s32 isFirstMenu)
    : MenuBase(params), mSaveFrontFile(0), mSaveBgFile(0), mSaveFrontBg(0), mSaveBg(0), mCharsBlock(0),
      mPaletteBlock(0), mMessageWindow(0), mPromptButtons(32, 2), mSaveResult(7), mMessageArgText(0), mRankIconFile(0),
      mSaveIconFile(0), mSaveSelectIconFile(0), mWirelessIconFile(0), mRnetIconFile(0), mSaveIcon(0),
      mSaveSelectIcon(0), mWirelessIcon(0), mRnetIcon(0), mInputDelayTimer(0), mReturnTimer(1200), mUnk_7008(0),
      mBlinkTimer(60), mMenuKind(FILE_MENU_KIND_NEW), mChoice(0), mState(FILE_SELECT_STATE_ENTER), mShowsTitleFirst(1) {
    vu16 fillValue;
    SaveData *saveData;
    s32 i;
    MessageWindowParams windowParams;
    FileMenuItem *menuItems;
    FileMenuItem *row;
    ModeTitleMsgWindow *itemWindow;
    ModeTitleMsgWindow *storedWindow;
    u8 touchDisabled = 0;
    ModeTitleMsgWindow *noWindow = 0;
    s32 textOrigin = 0;
    s32 zero = 0;
    mBlankPalette = AllocBlock(32);
    fillValue = 0;
    MIi_CpuClear16(fillValue, mBlankPalette, 32);
    mPaletteBlock = AllocInRange(gRangeAllocator, 32, 0);
    QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, (s32) mBlankPalette, (*mPaletteBlock)->mStart,
                       32);
    for (i = 0; i < 10; i++) {
        mRankIcons[i] = NULL;
    }
    saveData = GetSaveData(gGameData);
    mRankIconCount = saveData->mRank;
    mPlaySeconds = *(u64 *) &saveData->mPlayStats.mStatValues / 60;
    MI_CpuFill8(&mPlayerName, 0, 0x38);
    // The name is padded with spaces.
    for (i = 0; i < 27; i++) {
        if (i < 16) {
            u16 nameChar = saveData->mName.mChars[i];
            if (nameChar == 0 && i < 27) {
                mPlayerName[i] = 32;
            } else {
                mPlayerName[i] = nameChar;
            }
        } else {
            mPlayerName[i] = 32;
        }
    }
    if (IsRengerNetUnlocked(gGameData) == FALSE) {
        if (saveData->mPlayStats.mIsWritten != 0) {
            mMenuKind = FILE_MENU_KIND_SAVE;
        } else {
            mMenuKind = FILE_MENU_KIND_NEW;
        }
    } else {
        if (saveData->mPlayStats.mIsWritten != 0) {
            mMenuKind = FILE_MENU_KIND_SAVE_COMMU;
        } else {
            mMenuKind = FILE_MENU_KIND_NEW_COMMU;
        }
    }
    // Only the mode's first menu reads the save; the result picks the next state.
    if (isFirstMenu != 0) {
        mSaveResult = ReadSaveFile(gSaveFileMgr, &mSaveData, 0x30d4, 2);
        switch (mSaveResult) {
            case 0:
            case 6:
                mState = FILE_SELECT_STATE_LOAD_WAIT;
                break;
            case 3:
            case 4:
            case 5:
                mState = FILE_SELECT_STATE_ERROR_FADE;
                break;
        }
    }
    windowParams.mBgNumber = 6;
    windowParams.mCol = 1;
    windowParams.mRow = 1;
    windowParams.mWidth = 30;
    windowParams.mHeight = 3;
    MessageColors textColors = gFileMenuTextColors;
    windowParams.mTextColors = textColors;
    MessageColors highlightColors = gFileMenuHighlightColors;
    windowParams.mHighlightColors = highlightColors;
    windowParams.mFontId = 0;
    windowParams.mStyle = gGameData->mMessageWindowStyle;
    menuItems = gFileMenuTables[mMenuKind];
    for (i = 0; i < 4; i++) {
        row = &menuItems[i];
        if (row->mHeight != 0) {
            windowParams.mRow += row->mMarginTop;
            windowParams.mHeight = row->mHeight - 2;
            itemWindow = new ModeTitleMsgWindow(&windowParams, row->mChoice, touchDisabled);
            mItemWindows[i] = itemWindow;
            SetMessageTextOrigin(mItemWindows[i], textOrigin, textOrigin);
            storedWindow = mItemWindows[i];
            storedWindow->mCharSpacing = 3;
            storedWindow->mLineSpacing = zero;
            mItemWindows[i]->mCharDelay = zero;
            storedWindow = mItemWindows[i];
            storedWindow->mKeyWaitFgmNumber = zero;
            storedWindow->mEndFgmNumber = zero;
            SetupItemWindow(i, zero);
            windowParams.mRow += row->mHeight;
        } else {
            mItemWindows[i] = noWindow;
        }
    }
    LoadMenuSaveBg();
    LoadIcons();
    if (isFirstMenu == 0) {
        mShowsTitleFirst = FALSE;
    }
}

MenuFileSelect::~MenuFileSelect() {
    s32 i;
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
        delete mMessageWindow;
    }
    if (mMessageArgText != NULL) {
        FreeBlock(mMessageArgText);
    }
    if (mCharsBlock != NULL) {
        FreeMainRegionBlock(gRegionAllocator, mCharsBlock);
        mCharsBlock = NULL;
    }
    if (mPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mPaletteBlock);
        mPaletteBlock = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (IsMessageWindowAdded(gMessageWindowMgr, mItemWindows[i]) != FALSE) {
            delete mItemWindows[i];
            mItemWindows[i] = NULL;
        }
    }
    for (i = 0; i < 10; i++) {
        if (mRankIcons[i] != NULL) {
            delete mRankIcons[i];
            mRankIcons[i] = NULL;
        }
    }
    if (mSaveIcon != NULL) {
        delete mSaveIcon;
    }
    if (mSaveSelectIcon != NULL) {
        delete mSaveSelectIcon;
    }
    if (mWirelessIcon != NULL) {
        delete mWirelessIcon;
    }
    if (mRnetIcon != NULL) {
        delete mRnetIcon;
    }
    if (mRankIconFile != NULL) {
        FreeBlock(mRankIconFile);
    }
    if (mSaveIconFile != NULL) {
        FreeBlock(mSaveIconFile);
    }
    if (mSaveSelectIconFile != NULL) {
        FreeBlock(mSaveSelectIconFile);
    }
    if (mWirelessIconFile != NULL) {
        FreeBlock(mWirelessIconFile);
    }
    if (mRnetIconFile != NULL) {
        FreeBlock(mRnetIconFile);
    }
    if (mSaveFrontFile != NULL) {
        FreeBlock(mSaveFrontFile);
    }
    if (mSaveBgFile != NULL) {
        FreeBlock(mSaveBgFile);
    }
    if (mBlankPalette != NULL) {
        FreeBlock(mBlankPalette);
    }
    reg_G2S_DB_BLDCNT = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
}

// Runs every frame on the file select screen; returns the next mode once the player has made a choice.
s32 MenuFileSelect::UpdateMenu() {
    u32 pressed = GetPressedKeys(&gInputMgr->mInput);
    u16 touchX = gInputMgr->mInput.mTouchX;
    u16 touchY = gInputMgr->mInput.mTouchY;
    UpdateMenuIcons(&mPromptButtons);
    switch (mState) {
        // Wait for the save to load, keeping the place name to show if there is a game to resume.
        case FILE_SELECT_STATE_LOAD_WAIT:
            mSaveResult = AdvanceSaveRequests(gSaveFileMgr);
            switch (mSaveResult) {
                case 0: {
                    u16 *argText;
                    if (mSaveData.mScenarioNameId != 0) {
                        argText = GetKindText(gMessageTextMgr, 7, mSaveData.mScenarioNameId);
                    } else {
                        argText = GetKindText(gMessageTextMgr, 5, mSaveData.mMapNameId);
                    }
                    if (mMessageArgText == NULL) {
                        mMessageArgText = (u16 *) AllocBlock(0x50);
                    }
                    MIi_CpuCopy16(argText, mMessageArgText, 0x28);
                    gMessageTextMgr->mText1 = mMessageArgText;
                    mState = FILE_SELECT_STATE_ENTER;
                    break;
                }
                case 3:
                case 4:
                case 5:
                    mState = FILE_SELECT_STATE_ERROR_FADE;
                    break;
            }
            break;
        // A failed load gets its own screen with an error message.
        case FILE_SELECT_STATE_ERROR_FADE:
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            gModeTitle->FadeVolume(0, 0x2d);
            LoadMenuSaveFrontBg(0);
            SetSubVisiblePlanes(this, 17);
            SetSaveIconParked(TRUE);
            SetSaveSelectIconParked(TRUE);
            mInputDelayTimer = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mState = FILE_SELECT_STATE_ERROR_SHOW;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            break;
        case FILE_SELECT_STATE_ERROR_SHOW:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            if (mSaveResult == 4) {
                mMessageWindow = ShowMessageWithArgs(6, 0x012e0066, 0, 0, 0, 0);
            } else {
                mMessageWindow = ShowMessageWithArgs(6, 0x012e006e, 0, 0, 0, 0);
            }
            SetupMessageWindowBg(mMessageWindow, 4);
            mInputDelayTimer = 30;
            mState = FILE_SELECT_STATE_ERROR_WAIT;
            break;
        case FILE_SELECT_STATE_ERROR_WAIT: {
            if (mInputDelayTimer != 0) {
                mInputDelayTimer--;
                break;
            }
            // One kind of failure stops here for good, with reset turned off.
            if (mSaveResult == 4) {
                gModeMgr->mResetEnabled = 0;
                break;
            }
            if (IsMessageWindowBusy(6) != FALSE) {
                break;
            }
            CloseMessageWindow(6);
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                MessageWindow *window = mMessageWindow;
                if (window != NULL) {
                    window->MessageWindow::~MessageWindow();
                    ::operator delete(window);
                }
            }
            // Otherwise the suspend data is erased once the message is closed, and the menu opens.
            StartSubFadeToBlack(this, 30);
            EraseHazelSaveFile(gSaveFileMgr);
            mSaveResult = 7;
            mState = FILE_SELECT_STATE_MENU_OPEN;
            gModeTitle->FadeVolume(TITLE_STREAM_VOLUME_MAX, 0);
            gModeTitle->mAnimation.RequestStream();
            break;
        }
        case FILE_SELECT_STATE_ENTER:
            if (mShowsTitleFirst != 0) {
                if (IsSubScreenFadeDone(this) != FALSE) {
                    LoadMenuSaveFrontBg(0);
                    SetSaveIconParked(FALSE);
                    SetSaveSelectIconParked(FALSE);
                    mState = FILE_SELECT_STATE_TITLE;
                    FadeInSubScreen(this, 30);
                }
            } else {
                LoadMenuSaveFrontBg(1);
                PrintMenuHeader();
                SetRankIconsParked(FALSE);
                SetCommuIconsParked(FALSE);
                FadeInSubScreen(this, 30);
                mState = FILE_SELECT_STATE_MENU;
            }
            SetSubVisiblePlanes(this, 30);
            break;
        // Title: blink the prompt until a confirming press.
        case FILE_SELECT_STATE_TITLE:
            if (mBlinkTimer != 0) {
                mBlinkTimer--;
                if (mBlinkTimer == 0) {
                    if (mSaveIcon != NULL) {
                        if (IsObjParked(mSaveIcon) == TRUE) {
                            SetSaveIconParked(FALSE);
                            mBlinkTimer = 60;
                        } else {
                            SetSaveIconParked(TRUE);
                            mBlinkTimer = 30;
                        }
                    }
                }
            }
            if (mInputDelayTimer != 0) {
                mInputDelayTimer--;
                break;
            }
            pressed &= (KEY_A | KEY_TOUCH);
            if (pressed == 0) {
                break;
            }
            // Suspend data loaded correctly: offer to resume before the menu.
            if (mSaveResult == 0) {
                mState = FILE_SELECT_STATE_RESUME_FADE;
                mMenuFgm.Play(SE_ENTER_A);
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
                gModeTitle->FadeVolume(0, 0x2d);
            } else {
                mState = FILE_SELECT_STATE_MENU_OPEN;
                mMenuFgm.Play(SE_ENTER_A);
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
            }
            break;
        case FILE_SELECT_STATE_MENU_OPEN:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            LoadMenuSaveFrontBg(1);
            PrintMenuHeader();
            SetSaveIconParked(TRUE);
            SetSaveSelectIconParked(TRUE);
            SetRankIconsParked(FALSE);
            SetCommuIconsParked(FALSE);
            mInputDelayTimer = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mState = FILE_SELECT_STATE_MENU;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            mReturnTimer = 0x4b0;
            SetSubVisiblePlanes(this, 30);
            break;
        case FILE_SELECT_STATE_MENU: {
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            if (mInputDelayTimer != 0) {
                mInputDelayTimer--;
                break;
            }
            // After a while on the menu without a choice, the screen goes back to the title.
            mReturnTimer--;
            if (mReturnTimer == 0) {
                mState = FILE_SELECT_STATE_MENU_CLOSE;
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
            }
            pressed &= KEY_TOUCH;
            if ((u16) pressed == 0) {
                break;
            }
            s32 i;
            for (i = 0; i < 4; i++) {
                if (mItemWindows[i] != 0 && mItemWindows[i]->ContainsPoint(touchX, touchY) != FALSE) {
                    mChoice = mItemWindows[i]->mChoice;
                    SetupItemWindow(i, TRUE);
                    // Darken the band of the screen that the table gives for this item.
                    FileMenuItem *row = &gFileMenuTables[mMenuKind][i];
                    u32 dimTop = row->mDimTop;
                    if (dimTop != 0 || row->mDimBottom != 0) {
                        u32 dimBottom = row->mDimBottom;
                        reg_G2S_DB_WIN0H = 255;
                        reg_G2S_DB_WIN0V = ((dimTop << 8) & 0xff00) | (dimBottom & 255);
                        u32 winIn = (reg_G2S_DB_WININ & ~0x3f) | 0x1f;
                        reg_G2S_DB_WININ = winIn | 0x20;
                        reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x1f;
                        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
                        G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 16, -8);
                    }
                }
            }
            if (mChoice == 0) {
                break;
            }
            mState = FILE_SELECT_STATE_LEAVE;
            mMenuFgm.Play(SE_ENTER_A);
            switch (mChoice) {
                case FILE_CHOICE_NEW_GAME:
                    // With a save already there, a new game shows a warning first.
                    if (mMenuKind == FILE_MENU_KIND_SAVE_COMMU || mMenuKind == FILE_MENU_KIND_SAVE) {
                        FadeOutMenuScreens(this, 0, 1, 30, 0);
                        mState = FILE_SELECT_STATE_NEW_GAME_FADE;
                        break;
                    }
                case FILE_CHOICE_CONTINUE:
                case FILE_CHOICE_COMMU:
                    gModeTitle->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    break;
                case FILE_CHOICE_SET_UP:
                    FadeOutMenuScreens(this, 0, 1, 30, 0);
                    break;
            }
            break;
        }
        case FILE_SELECT_STATE_MENU_CLOSE:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            LoadMenuSaveFrontBg(0);
            SetSaveIconParked(FALSE);
            SetSaveSelectIconParked(FALSE);
            SetRankIconsParked(TRUE);
            SetCommuIconsParked(TRUE);
            reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
            mState = FILE_SELECT_STATE_TITLE;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            mBlinkTimer = 60;
            mInputDelayTimer = 30;
            break;
        case FILE_SELECT_STATE_LEAVE:
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            if (mChoice == FILE_CHOICE_SET_UP) {
                return 21;
            }
            return 26;
        case FILE_SELECT_STATE_RESUME_FADE:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            SetSubVisiblePlanes(this, 19);
            SetSaveIconParked(TRUE);
            SetSaveSelectIconParked(TRUE);
            mInputDelayTimer = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mState = FILE_SELECT_STATE_RESUME_ASK;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            break;
        // Resume question, then its yes or no answer.
        case FILE_SELECT_STATE_RESUME_ASK:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsAnyMenuIconUsed(&mPromptButtons) != FALSE) {
                break;
            }
            mMessageWindow = ShowMessageWithArgs(6, 0x012e002f, 0, 0, 0, 0);
            SetupMessageWindowBg(mMessageWindow, 4);
            mState = FILE_SELECT_STATE_RESUME_ASK_WAIT;
            break;
        case FILE_SELECT_STATE_RESUME_ASK_WAIT:
            if (IsMessageWindowBusy(6) == FALSE) {
                break;
            }
            OpenMenuIcons(&mPromptButtons, 15, 128, 96, 30, 0);
            mState = FILE_SELECT_STATE_RESUME_ANSWER;
            break;
        case FILE_SELECT_STATE_RESUME_ANSWER: {
            s32 menuPick = GetMenuPick(touchX, touchY);
            switch (menuPick) {
                case 14:
                    mMenuFgm.Play(SE_TAP_A);
                    CloseMenuIcons(&mPromptButtons, (s8) (u8) menuPick, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mState = FILE_SELECT_STATE_RESUME_YES_FADE;
                    CloseMessageWindow(6);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        MessageWindow *window = mMessageWindow;
                        if (window != NULL) {
                            window->MessageWindow::~MessageWindow();
                            ::operator delete(window);
                        }
                    }
                    break;
                case 15:
                    mMenuFgm.Play(SE_TAPCANCEL);
                    CloseMenuIcons(&mPromptButtons, (s8) (u8) menuPick, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mState = FILE_SELECT_STATE_DISCARD_ASK;
                    CloseMessageWindow(6);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        MessageWindow *window = mMessageWindow;
                        if (window != NULL) {
                            window->MessageWindow::~MessageWindow();
                            ::operator delete(window);
                        }
                    }
            }
            break;
        }
        case FILE_SELECT_STATE_RESUME_YES_FADE:
            if (IsAnyMenuIconUsed(&mPromptButtons) != FALSE) {
                break;
            }
            gModeTitle->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
            StartMainFadeToBlack(this, 60);
            StartSubFadeToBlack(this, 60);
            mState = FILE_SELECT_STATE_RESUME_LOAD;
            break;
        case FILE_SELECT_STATE_RESUME_LOAD:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            // Resume: apply the suspend data and erase it, so it can be used only once.
            ApplySaveData(gGameData, &mSaveData);
            EraseHazelSaveFile(gSaveFileMgr);
            mChoice = FILE_CHOICE_CONTINUE;
            mState = FILE_SELECT_STATE_LEAVE;
            break;
        // Declined: confirm that the suspend data should be thrown away.
        case FILE_SELECT_STATE_DISCARD_ASK:
            if (IsAnyMenuIconUsed(&mPromptButtons) != FALSE) {
                break;
            }
            mMessageWindow = ShowMessageWithArgs(6, 0x012e0031, 0, 0, 0, 0);
            SetupMessageWindowBg(mMessageWindow, 4);
            mState = FILE_SELECT_STATE_DISCARD_ASK_WAIT;
            break;
        case FILE_SELECT_STATE_DISCARD_ASK_WAIT:
            if (IsMessageWindowBusy(6) == FALSE) {
                break;
            }
            OpenMenuIcons(&mPromptButtons, 15, 128, 96, 30, 0);
            mState = FILE_SELECT_STATE_DISCARD_ANSWER;
            break;
        case FILE_SELECT_STATE_DISCARD_ANSWER: {
            s32 menuPick = GetMenuPick(touchX, touchY);
            switch (menuPick) {
                case 14:
                    mMenuFgm.Play(SE_TAP_A);
                    CloseMenuIcons(&mPromptButtons, (s8) (u8) menuPick, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mState = FILE_SELECT_STATE_DISCARD;
                    CloseMessageWindow(6);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        MessageWindow *window = mMessageWindow;
                        if (window != NULL) {
                            window->MessageWindow::~MessageWindow();
                            ::operator delete(window);
                        }
                    }
                    break;
                case 15:
                    mMenuFgm.Play(SE_TAPCANCEL);
                    CloseMenuIcons(&mPromptButtons, (s8) (u8) menuPick, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mState = FILE_SELECT_STATE_RESUME_ASK;
                    CloseMessageWindow(6);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        MessageWindow *window = mMessageWindow;
                        if (window != NULL) {
                            window->MessageWindow::~MessageWindow();
                            ::operator delete(window);
                        }
                    }
            }
            break;
        }
        case FILE_SELECT_STATE_DISCARD:
            if (IsAnyMenuIconUsed(&mPromptButtons) != FALSE) {
                break;
            }
            mState = FILE_SELECT_STATE_MENU_OPEN;
            StartSubFadeToBlack(this, 30);
            EraseHazelSaveFile(gSaveFileMgr);
            mSaveResult = 7;
            gModeTitle->FadeVolume(TITLE_STREAM_VOLUME_MAX, 0);
            gModeTitle->mAnimation.RequestStream();
            break;
        // Warning before a new game, then wait for a press.
        case FILE_SELECT_STATE_NEW_GAME_FADE:
            if (IsMainScreenFadeDone(this) == FALSE) {
                break;
            }
            if (IsSubScreenFadeDone(this) == FALSE) {
                break;
            }
            mState = FILE_SELECT_STATE_NEW_GAME_FADE_IN;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            SetSubVisiblePlanes(this, 1);
            if (IsRengerNetUnlocked(gGameData) != FALSE) {
                mMessageWindow = ShowMessageWithArgs(6, 0x00d4008d, 0, 0, 0, 0);
            } else {
                mMessageWindow = ShowMessageWithArgs(6, 0x00d4008b, 0, 0, 0, 0);
            }
            SetupMessageWindowBg(mMessageWindow, 4);
            break;
        case FILE_SELECT_STATE_NEW_GAME_FADE_IN:
            if (IsMainScreenFadeDone(this) != FALSE && IsSubScreenFadeDone(this) != FALSE) {
                mState = FILE_SELECT_STATE_NEW_GAME_WARNING;
            }
        case FILE_SELECT_STATE_NEW_GAME_WARNING:
            if (IsMessageWindowBusy(6) != FALSE) {
                break;
            }
            pressed &= KEY_TOUCH;
            if ((u16) pressed == 0) {
                break;
            }
            mState = FILE_SELECT_STATE_LEAVE;
            mChoice = FILE_CHOICE_NEW_GAME;
            gModeTitle->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
            StartMainFadeToBlack(this, 60);
            StartSubFadeToBlack(this, 60);
            break;
    }
    return 30;
}

static inline FontHolder *LoadFileSelectFont() {
    FontHolder *holder;
    holder = LoadFont(0);
    return holder;
}

BOOL MenuFileSelect::IsMenuCloseDone() {
    return IsSubScreenFadeDone(this);
}

void MenuFileSelect::StartMenuClose() {
    StartSubFadeToBlack(this, 10);
}

s32 MenuFileSelect::GetMenuPick(s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&mPromptButtons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
            s32 pick = GetTouchedMenuIcon(&mPromptButtons, x, y);
            if (pick != NULL) {
                return pick;
            }
        }
        if (gMenuKeysEnabled == 1 && mPromptButtons.mOpenTimer == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & KEY_A) {
                return 14;
            }
            if (GetPressedKeys(&gInputMgr->mInput) & KEY_B) {
                return 15;
            }
        }
    }
    return -1;
}

// Writes a menu entry's text into its window, with name and play time for the save entry.
void MenuFileSelect::SetupItemWindow(s32 item, s32 isPicked) {
    FileMenuItem *items = gFileMenuTables[mMenuKind];
    u16 totalMinutes;
    u16 hours;
    u16 minutes;
    ModeTitleMsgWindow **slot;
    ModeTitleMsgWindow *window;
    s8 *textIndex;
    s8 *textIndexCopy;
    s32 offset;
    MessageArgs *args;
    // The play time shown stops at 99 hours 59 minutes.
    if (mPlaySeconds >= 0x57e40) {
        hours = 99;
        minutes = 59;
    } else {
        totalMinutes = mPlaySeconds / 60;
        hours = totalMinutes / 60;
        minutes = totalMinutes % 60;
    }
    slot = (ModeTitleMsgWindow **) ((u8 *) mItemWindows + item * 4);
    window = *slot;
    if (window != NULL) {
        offset = item * 12;
        textIndex = &items->mTextIndex + offset;
        textIndexCopy = textIndex;
        if (*textIndex == 1) {
            window->mArgs.mText1 = mPlayerName;
            (*slot)->mArgs.mNumber1 = hours;
            (*slot)->mArgs.mNumber2 = minutes;
            args = &(*slot)->mArgs;
            args->mNoZeroPad = 0;
            args->mDigitCount = 2;
            ModeTitleMsgWindow *nameWindow = *slot;
            nameWindow->mCharSpacing = 1;
            nameWindow->mLineSpacing = 1;
        } else {
            window->mCharSpacing = 1;
            window->mLineSpacing = 0;
        }
        SetMessageTextOrigin(mItemWindows[item], 5, 0);
        mItemWindows[item]->Reset();
        StartMessageTextById(mItemWindows[item], gFileMenuTextIds[textIndexCopy[0]]);
        RequestMessageForceDraw(gMessageWindowMgr, mItemWindows[item]->mBgNumber);
        if (isPicked != 0) {
            SetMessageWindowPalette(*slot, 0);
        }
    }
}

void MenuFileSelect::LoadMenuSaveFrontBg(s32 useSave2) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    if (mSaveFrontFile == NULL) {
        mSaveFrontFile = AllocBlock(0x1400);
    }
    if (useSave2 == 0) {
        OpenCompressibleFile(&file, "mainmenu/menu_saveblack.dat");
    } else {
        OpenCompressibleFile(&file, "mainmenu/menu_save2.dat");
    }
    ReadFileData(&file, mSaveFrontFile, 0);
    DC_FlushRange(mSaveFrontFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mSaveFrontFile, GetFileDataSize(&file));
    desc = (BgDesc *) GetDataFileEntry(&data, 0);
    desc->mChars->mSize = 0x60;
    SetBgScreenEntryCount(&mSaveFrontBg, 0x400);
    SetBgScreenMap(&mSaveFrontBg, mSaveFrontScreenMap);
    InitBg(&mSaveFrontBg, 5, 0x8000, 0x60, 0x400);
    SetupBg(&mSaveFrontBg, desc, 5, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void MenuFileSelect::LoadMenuSaveBg() {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_save.dat");
    if (mSaveBgFile == NULL) {
        mSaveBgFile = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mSaveBgFile, 0);
    DC_FlushRange(mSaveBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mSaveBgFile, GetFileDataSize(&file));
    desc = (BgDesc *) FindDataFileEntry(&data, "menu_saveDesc");
    SetBgScreenEntryCount(&mSaveBg, 0x400);
    SetBgScreenMap(&mSaveBg, mSaveScreenMap);
    InitBg(&mSaveBg, 7, 0x1000, 0x20, 0x400);
    SetupBg(&mSaveBg, desc, 7, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

// Loads the icons this kind of file menu needs, each file only once, and leaves them parked.
void MenuFileSelect::LoadIcons() {
    DataFile data;
    CompressibleFile file;
    s32 i;
    s32 missionId;
    u8 *desc;
    ClearDataFile(&data);
    InitFile(&file);
    if (mMenuKind == FILE_MENU_KIND_SAVE || mMenuKind == FILE_MENU_KIND_SAVE_COMMU) {
        if (mRankIconCount != 0) {
            if (mRankIconFile == NULL) {
                OpenCompressibleFile(&file, "menu/icon_rangerrank.dat");
                mRankIconFile = AllocBlock(GetFileBufferSize(&file, 1));
                ReadFileData(&file, mRankIconFile, 0);
                DC_FlushRange(mRankIconFile, GetFileDataSize(&file));
                LoadDataFileData(&data, mRankIconFile, GetFileDataSize(&file));
                desc = FindDataFileEntry(&data, "standObjDesc");
                mRankIcons[0] = new Obj(32);
                SetObjDesc(mRankIcons[0], desc, 0, 1);
                SetObjAnim(mRankIcons[0], 0);
                SetObjPriority(mRankIcons[0], 2);
                SetObjPosition(mRankIcons[0], 0x44, 0x2e);
                SetObjParked(mRankIcons[0], TRUE);
                for (i = 1; i < mRankIconCount; i++) {
                    mRankIcons[i] = new Obj(*mRankIcons[0]);
                    SetObjAnim(mRankIcons[i], i);
                    SetObjPosition(mRankIcons[i], i * 18 + 0x44, 0x2e);
                }
            }
        }
    }
    if (mMenuKind <= FILE_MENU_KIND_SAVE_COMMU) {
        if (mWirelessIconFile == NULL) {
            OpenCompressibleFile(&file, "mainmenu/wireless_on.dat");
            mWirelessIconFile = AllocBlock(GetFileBufferSize(&file, 1));
            ReadFileData(&file, mWirelessIconFile, 0);
            DC_FlushRange(mWirelessIconFile, GetFileDataSize(&file));
            LoadDataFileData(&data, mWirelessIconFile, GetFileDataSize(&file));
            desc = GetDataFileEntry(&data, 0);
            mWirelessIcon = new Obj(32);
            SetObjDesc(mWirelessIcon, desc, 1, 1);
            SetObjAnim(mWirelessIcon, 0);
            SetObjPriority(mWirelessIcon, 2);
            if (mMenuKind == FILE_MENU_KIND_NEW_COMMU) {
                SetObjPosition(mWirelessIcon, 0xe0, 0x30);
            } else if (mMenuKind == FILE_MENU_KIND_SAVE_COMMU) {
                SetObjPosition(mWirelessIcon, 0xe0, 0x70);
            }
            SetObjParked(mWirelessIcon, TRUE);
        }
        // The net icon is loaded only when some unlocked delivery mission is new.
        for (i = 0; i < 7; i++) {
            missionId = i + DELIVERY_MISSION_FIRST_ID;
            if (IsDeliveryMissionUnlocked(gGameData, missionId) != FALSE &&
                IsDeliveryMissionNew(gGameData, missionId) != FALSE) {
                if (mRnetIconFile == NULL) {
                    OpenCompressibleFile(&file, "mainmenu/icon_rnet_obj.dat");
                    mRnetIconFile = AllocBlock(GetFileBufferSize(&file, 1));
                    ReadFileData(&file, mRnetIconFile, 0);
                    DC_FlushRange(mRnetIconFile, GetFileDataSize(&file));
                    LoadDataFileData(&data, mRnetIconFile, GetFileDataSize(&file));
                    desc = GetDataFileEntry(&data, 0);
                    mRnetIcon = new Obj(32);
                    SetObjDesc(mRnetIcon, desc, 2, 1);
                    SetObjAnim(mRnetIcon, 2);
                    SetObjPriority(mRnetIcon, 2);
                    if (mMenuKind == FILE_MENU_KIND_NEW_COMMU) {
                        SetObjPosition(mRnetIcon, 0xc0, 0x30);
                    } else if (mMenuKind == FILE_MENU_KIND_SAVE_COMMU) {
                        SetObjPosition(mRnetIcon, 0xc0, 0x70);
                    }
                    SetObjParked(mRnetIcon, TRUE);
                }
                break;
            }
        }
    }
    if (mSaveIconFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_save.dat");
        mSaveIconFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mSaveIconFile, 0);
        DC_FlushRange(mSaveIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mSaveIconFile, GetFileDataSize(&file));
        desc = FindDataFileEntry(&data, "standObjDesc");
        mSaveIcon = new Obj(32);
        SetObjDesc(mSaveIcon, desc, 0, 1);
        SetObjAnim(mSaveIcon, 0);
        SetObjPriority(mSaveIcon, 1);
        SetObjParked(mSaveIcon, TRUE);
        SetObjPosition(mSaveIcon, 0x80, 0x57);
    }
    if (mSaveSelectIconFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_save_select.dat");
        mSaveSelectIconFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mSaveSelectIconFile, 0);
        DC_FlushRange(mSaveSelectIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mSaveSelectIconFile, GetFileDataSize(&file));
        desc = FindDataFileEntry(&data, "standObjDesc");
        mSaveSelectIcon = new Obj(32);
        SetObjDesc(mSaveSelectIcon, desc, 0, 1);
        SetObjAnim(mSaveSelectIcon, 0);
        SetObjPriority(mSaveSelectIcon, 1);
        SetObjParked(mSaveSelectIcon, TRUE);
        SetObjPosition(mSaveSelectIcon, 0x80, 0x90);
        RewindObjAnim(mSaveSelectIcon);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void MenuFileSelect::PrintMenuHeader() {
    FontHolder *fontHolder;
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 20, 3, &mTextPixels);
    fontHolder = LoadFileSelectFont();
    SetTextFont(&mTextPrinter, fontHolder->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 3);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40084));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mSaveFrontBg)) + 0x60, mTextPrinter.mPixelsSize);
}

void MenuFileSelect::SetRankIconsParked(s32 parked) {
    s32 i;
    for (i = 0; i < mRankIconCount; i++) {
        if (mRankIcons[i] != NULL) {
            SetObjParked(mRankIcons[i], parked);
        }
    }
}

void MenuFileSelect::SetCommuIconsParked(s32 parked) {
    if (mWirelessIcon != NULL) {
        SetObjParked(mWirelessIcon, parked);
    }
    if (mRnetIcon != NULL) {
        SetObjParked(mRnetIcon, parked);
    }
}

void MenuFileSelect::SetSaveIconParked(s32 parked) {
    if (mSaveIcon != NULL) {
        SetObjParked(mSaveIcon, parked);
    }
}

void MenuFileSelect::SetSaveSelectIconParked(s32 parked) {
    if (mSaveSelectIcon != NULL) {
        SetObjParked(mSaveSelectIcon, parked);
    }
}

s32 MenuFileSelect::GetMenuExitChoice() {
    return mChoice;
}

s32 MenuFileSelect::GetMenuId() {
    return 30;
}

void MenuFileSelect::DrawMenu() {}
