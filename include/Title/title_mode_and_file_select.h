#pragma once

#include "types.h"

struct FileMenuItem {
    /* 00 */ u8 mMarginTop;
    /* 01 */ u8 mHeight;
    /* 02 */ u8 mChoice;
    /* 03 */ s8 mTextIndex;
    /* 04 */ u32 mDimTop;
    /* 08 */ u32 mDimBottom;
};

#include "Graphics/bg_list.h"
#include "Message/message_window.h"
#include "Message/text_printer.h"
#include "Menu/menu_screens.h"
#include "Save/game_data.h"

class ModeTitleMsgWindow : public MessageWindow {
public:
    ModeTitleMsgWindow(MessageWindowParams *params, u8 choice, u8 touchDisabled) : MessageWindow(params) {
        mChoice = choice;
        mTouchDisabled = touchDisabled;
    }
    virtual ~ModeTitleMsgWindow() {}
    BOOL ContainsPoint(s32 x, s32 y);
};

class MenuFileSelect : private MenuBase {
public:
    MenuFileSelect(const MenuParams &params, s32 isFirstMenu);
    virtual ~MenuFileSelect();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId();
    virtual s32 GetMenuExitChoice();
    virtual s32 GetMenuPick(s32 x, s32 y);

    void SetSaveSelectIconParked(BOOL parked);
    void SetSaveIconParked(BOOL parked);
    void SetCommuIconsParked(BOOL parked);
    void SetRankIconsParked(BOOL parked);
    void PrintMenuHeader();
    void LoadIcons();
    void LoadMenuSaveBg();
    void LoadMenuSaveFrontBg(BOOL useSave2);
    void SetupItemWindow(s32 item, BOOL isPicked);

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels;
    /* 0048 */ u8 pad_0048[0x77c];
    /* 07c4 */ TextPrinter mTextPrinter;
    /* 07e8 */ u8 mSaveFrontScreenMap[0x800];
    /* 0fe8 */ u8 mSaveScreenMap[0x800];
    /* 17e8 */ void *mSaveFrontFile;
    /* 17ec */ void *mSaveBgFile;
    /* 17f0 */ Bg mSaveFrontBg;
    /* 1818 */ Bg mSaveBg;
    /* 1840 */ void *mBlankPalette;
    /* 1844 */ HeapBlock **mCharsBlock;
    /* 1848 */ HeapBlock **mPaletteBlock;
    /* 184c */ ModeTitleMsgWindow *mItemWindows[4];
    /* 185c */ MessageWindow *mMessageWindow;
    /* 1860 */ MenuIconGroup mPromptButtons;
    /* 18d0 */ u8 pad_18d0[0x260c];
    /* 3edc */ SaveData mSaveData;
    /* 6fb0 */ s32 mSaveResult;
    /* 6fb4 */ u16 *mMessageArgText;
    /* 6fb8 */ void *mRankIconFile;
    /* 6fbc */ void *mSaveIconFile;
    /* 6fc0 */ void *mSaveSelectIconFile;
    /* 6fc4 */ void *mWirelessIconFile;
    /* 6fc8 */ void *mRnetIconFile;
    /* 6fcc */ Obj *mRankIcons[10];
    /* 6ff4 */ Obj *mSaveIcon;
    /* 6ff8 */ Obj *mSaveSelectIcon;
    /* 6ffc */ Obj *mWirelessIcon;
    /* 7000 */ Obj *mRnetIcon;
    /* 7004 */ u16 mInputDelayTimer;
    /* 7006 */ u16 mReturnTimer;
    /* 7008 */ u8 mUnk_7008;
    /* 7009 */ u8 mBlinkTimer;
    /* 700a */ u8 mMenuKind;
    /* 700b */ u8 mChoice;
    /* 700c */ u8 mState;
    /* 700d */ u8 mRankIconCount;
    /* 700e */ u8 pad_700e[0x2];
    /* 7010 */ u64 mPlaySeconds;
    /* 7018 */ u16 mPlayerName[28];
    /* 7050 */ u8 mShowsTitleFirst;
};

#include "Memory/two_end_heap_init.h"
#include "File/data_file_cache_class.h"
#include "Message/message_text_mgr.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Graphics/bg.h"
#include "Sound/fgm_handle_class.h"
#include "Title/title_anim.h"
#include "Character/character_mgr.h"

void ModeTitleVBlank();

class ModeTitleInit : public Mode {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    ModeTitleInit();
};

class ModeTitle : public ModeTitleInit {
public:
    ModeTitle();
    virtual ~ModeTitle();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    void UpdateVolumeFade();
    void FadeVolume(s32 volume, s32 frames);
    void SetMenu(s32 menu, BOOL isFirstMenu);

    /* 034 */ DataFileCache mDataFileCache;
    /* 03c */ BgMgr mBgMgr;
    /* 08c */ FontHolder mFont;
    /* 090 */ MessageTextMgr mMessages;
    /* 0c0 */ MessageWindowMgr mWindowMgr;
    /* 12c */ TitleAnimation mAnimation;
    /* 15c */ HSN::HeapExpBuf mHeap;
    /* 194 */ MenuBase *mMenu;
    /* 198 */ s32 mTargetVolume;
    /* 19c */ s32 mVolumeFadeTimer;
};
