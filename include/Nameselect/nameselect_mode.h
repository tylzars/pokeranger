#pragma once

#include "types.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Mode/mode_bank.h"
#include "Sprite/billboard_anim_restart.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Sound/fgm_handle_class.h"
#include "Character/character_mgr.h"
#include "Graphics/bg_list.h"
#include "File/data_file_cache_class.h"
#include "Message/message_text_mgr.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Menu/hp_gauge.h"
#include "Message/message_window.h"
#include "Menu/menu_screens.h"
#include "Graphics/bg.h"
#include "Camera/map_camera_class.h"

class NameselectPlayer : public Billboard {
public:
    NameselectPlayer(u8 playerKind);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    virtual ~NameselectPlayer();

    /* 2b0 */ void *mFile;
};

void DrawNameselectPlayer(NameselectPlayer *player);
void UpdateNameselectPlayer(NameselectPlayer *player);

class NameselectPlayerS : public Billboard {
public:
    class SubEffect : public Billboard {
    public:
        static void *operator new(unsigned long size) {
            return ::operator new(size);
        }
        static void operator delete(void *block) {
            ::operator delete(block);
        }
        SubEffect(ObjDescEntry *data);
        virtual ~SubEffect() {}
    };

    NameselectPlayerS(u8 playerKind);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    virtual ~NameselectPlayerS();

    /* 2b0 */ void *mFile;
    /* 2b4 */ SubEffect *mEffect;
    /* 2b8 */ HSN::FgmHandle mFgm;
    /* 2c8 */ s32 mPlayerKind;
    /* 2cc */ s8 mDescIndex;
    /* 2cd */ u8 mFgmTimer;
    /* 2ce */ u8 pad_2ce[0x2];
    /* 2d0 */ ObjDescEntry *mDescs[4];
};

void DrawNameselectPlayerSEffect(NameselectPlayerS::SubEffect *effect);
void SetNameselectPlayerSDesc(NameselectPlayerS *player, s32 descIndex);
void DrawNameselectPlayerS(NameselectPlayerS *player);
void UpdateNameselectPlayerS(NameselectPlayerS *player);

// The on-screen keyboard that types the player name.
class NameselectSetString {
public:
    class NameselectCursor : public Billboard {
    public:
        static void *operator new(unsigned long size) {
            return ::operator new(size);
        }
        static void operator delete(void *block) {
            ::operator delete(block);
        }
        NameselectCursor(ObjDescEntry *desc);
        virtual ~NameselectCursor();
        void Place(s8 animId, s32 x, s32 y, s32 z, s8 frames);
        void DrawWithAlpha();
        void Update();

        /* 2b0 */ s8 mAnimId;
        /* 2b1 */ s8 mTimer;
        /* 2b2 */ u8 mAlpha;
    };

    NameselectSetString(s32 maxLength);
    ~NameselectSetString();
    void Reset(s32 maxLength);

    /* 00 */ HSN::FgmHandle mFgm;
    /* 10 */ NameselectCursor *mKeyCursor;
    /* 14 */ NameselectCursor *mPosCursor;
    /* 18 */ NameselectCursor *mPosBillboard;
    /* 1c */ void *mCursorFile;
    /* 20 */ s8 mMaxLength;
    /* 21 */ s8 mPos;
    /* 22 */ s8 mPage;
    /* 23 */ u8 mEnabled;
    /* 24 */ u8 mTextChanged;
// Always 0.
    /* 25 */ u8 mPageChanged;
    /* 26 */ u8 pad_26[0x2];
};

void DrawNameselectSetString(NameselectSetString *keys);
BOOL UpdateNameselectSetString(NameselectSetString *keys, u16 *text);

class ModeNameselectInit : public Mode {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    ModeNameselectInit();
};

struct MenuParams;

void ModeNameselectVBlank();

class ModeNameselect : public ModeNameselectInit {
public:
    ModeNameselect();
    virtual ~ModeNameselect();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    void ChangeMenu(s32 menuId);

    /* 034 */ DataFileCache mDataFileCache;
    /* 03c */ BgMgr mBgMgr;
    /* 08c */ FontHolder mFont;
    /* 090 */ ModeMessageArgs mMessageArgs;
    /* 0bc */ MessageTextMgr mMessageTextMgr;
    /* 0ec */ MessageWindowMgr mMessageWindowMgr;
    /* 158 */ HSN::HeapExpBuf mHeap;
    /* 190 */ MenuBase *mMenu;
    /* 194 */ u8 mScreenMaps[0x1000];
    /* 1194 */ void *mSyoumei2File;
    /* 1198 */ void *mSyoumei1File;
    /* 119c */ Bg mSyoumei2Bg;
    /* 11c4 */ Bg mSyoumei1Bg;
    /* 11ec */ void *mIconFile;
    /* 11f0 */ Obj *mIconObj;
    /* 11f4 */ void *mClipFile;
    /* 11f8 */ Obj *mClipObj;
};

class MenuNameselectBase : public MenuBase {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MenuNameselectBase(const MenuParams &params);
    virtual ~MenuNameselectBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual s32 UpdateNameselectMenu() = 0;

    void PrintLines();

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels[0x160];
    /* 05c4 */ TextPrinter mTextPrinter;
    /* 05e8 */ u8 mSyoumei4ScreenMap[0x800];
    /* 0de8 */ u8 mSyoumei3ScreenMap[0x800];
    /* 15e8 */ void *mSyoumei4File;
    /* 15ec */ void *mSyoumei3File;
    /* 15f0 */ Bg mSyoumei4Bg;
    /* 1618 */ Bg mSyoumei3Bg;
};

typedef struct OrthoBounds {
    /* 00 */ s32 mTop;
    /* 04 */ s32 mBottom;
    /* 08 */ s32 mLeft;
    /* 0c */ s32 mRight;
} OrthoBounds;

struct KeyBgFile {
    /* 00 */ const char *mPath;
    /* 04 */ const char *mDescName;
};

struct CharVariantRange {
    /* 00 */ u16 mFirst;
    /* 02 */ u16 mLast;
    /* 04 */ u16 mGroupSize;
};

class MenuNameselectFirst : public MenuNameselectBase {
public:
    MenuNameselectFirst(const MenuParams &params) : MenuNameselectBase(params), mTimer(120), mFadingOut(FALSE) {}
    virtual ~MenuNameselectFirst();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId();
    virtual s32 UpdateNameselectMenu();

    /* 1640 */ s32 mTimer;
    /* 1644 */ u8 mFadingOut;
};

class MenuNameselectInput : public MenuBase {
public:
    MenuNameselectInput(const MenuParams &params);
    virtual ~MenuNameselectInput();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId();

    void LoadBgs(s32 page);

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mToumeiFile;
    /* 1048 */ void *mKeyBgFile;
    /* 104c */ Bg mToumeiBg;
    /* 1074 */ Bg mKeyBg;
    /* 109c */ MessageWindow *mNameWindow;
    /* 10a0 */ NameselectSetString mKeys;
    /* 10c8 */ ZSortCamera mCamera;
    /* 1128 */ NameselectPlayerS *mPlayer;
    /* 112c */ s16 mStandTimer;
    /* 112e */ u16 mName[16];
    /* 114e */ u8 mState;
    /* 114f */ u8 mFadingOut;
};

class MenuNameselectConfirm : public MenuBase {
public:
    MenuNameselectConfirm(const MenuParams &params);
    virtual ~MenuNameselectConfirm();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId();

    s32 GetPromptButton(s32 x, s32 y);
    void LoadBgs();

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mToumeiFile;
    /* 1048 */ void *mCharmakeBackFile;
    /* 104c */ Bg mToumeiBg;
    /* 1074 */ Bg mCharmakeBackBg;
    /* 109c */ MessageWindow *mMessageWindow;
    /* 10a0 */ MenuIconGroup mPromptButtons;
    /* 1110 */ ZSortCamera mCamera;
    /* 1170 */ NameselectPlayer *mPlayer;
    /* 1174 */ s32 mNextMenuId;
    /* 1178 */ u8 mState;
};

class MenuNameselectFinish : public MenuNameselectBase {
public:
    MenuNameselectFinish(const MenuParams &params);
    virtual ~MenuNameselectFinish();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId();
    virtual s32 UpdateNameselectMenu();

    /* 1640 */ void *mIconFile;
    /* 1644 */ Obj *mIconObj;
    /* 1648 */ HSN::FgmHandle mFgm;
    /* 1658 */ s32 mTimer;
    /* 165c */ s32 mState;
    /* 1660 */ u8 mFadingOut;
};
