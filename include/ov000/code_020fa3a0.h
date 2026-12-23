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

#include "main/code_0202c330.h"
#include "main/code_02098a3c.h"
#include "main/code_02096248.h"
#include "main/code_0206fd84.h"

class ModeTitleMsgWindow : public MessageWindow {
public:
    ModeTitleMsgWindow(MessageWindowParams *a, u8 b, u8 c) : MessageWindow(a) {
        mChoice = b;
        mTouchDisabled = c;
    }
    virtual ~ModeTitleMsgWindow() {}
    BOOL ContainsPoint(s32 a, s32 b);

    /* 108 */ u8 mChoice;
    /* 109 */ u8 mTouchDisabled;
};

class MenuFileSelect : private MenuBase {
public:
    MenuFileSelect(const Unk020737c8D &a, s32 b);
    virtual ~MenuFileSelect();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 func_v6();
    virtual s32 GetMenuExitChoice();
    virtual s32 GetMenuPick(s32 a, s32 b);

    void SetSaveSelectIconParked(s32 b);
    void SetSaveIconParked(s32 b);
    void SetCommuIconsParked(s32 b);
    void SetRankIconsParked(s32 b);
    void PrintMenuHeader();
    void LoadIcons();
    void LoadMenuSaveBg();
    void LoadMenuSaveFrontBg(s32 a);
    void SetupItemWindow(s32 a, s32 b);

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
    /* 1860 */ UnkStruct_0208eebc mPromptButtons;
    /* 18d0 */ u8 pad_18d0[0x2610];
    /* 3ee0 */ u32 mUnk_3ee0;
    /* 3ee4 */ u32 mUnk_3ee4;
    /* 3ee8 */ u8 pad_3ee8[0x30c8];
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

#include "main/code_020b2624.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_02000dd8.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_020b7ac8.h"
#include "ov000/code_020fca74.h"
#include "main/code_02003260.h"

void ModeTitleVBlank();

class ModeTitleInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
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
    void FadeVolume(s32 a, s32 b);
    void SetMenu(s32 a, s32 b);

    /* 034 */ DataFileCache mDataFileCache;
    /* 03c */ BgMgr mBgMgr;
    /* 08c */ Unk020f4fd0 mFont;
    /* 090 */ MessageTextMgr mMessages;
    /* 0c0 */ Unk020f4754B mWindowMgr;
    /* 12c */ TitleAnimation mAnimation;
    /* 15c */ HSN::HeapExpBuf mUnk_15c;
    /* 194 */ MenuBase *mMenu;
    /* 198 */ s32 mTargetVolume;
    /* 19c */ s32 mVolumeFadeTimer;
};
