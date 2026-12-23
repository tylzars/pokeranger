#pragma once

#include "types.h"
#include "main/code_020071b0.h"
#include "main/code_0201f034.h"
#include "main/code_02007048.h"
#include "main/code_0201f150.h"
#include "main/code_020b7ac8.h"
#include "main/code_02003260.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_02000dd8.h"
#include "main/code_020621d8.h"
#include "main/code_02098a3c.h"
#include "main/code_0206fd84.h"
#include "main/code_0202ad04.h"
#include "main/code_02053f40.h"

class NameselectPlayer : public Billboard {
public:
    NameselectPlayer(u8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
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
        static void *operator new(unsigned long a) {
            return ::operator new(a);
        }
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        SubEffect(ObjDescEntry *a);
        virtual ~SubEffect() {}
    };

    NameselectPlayerS(u8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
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
        static void *operator new(unsigned long a) {
            return ::operator new(a);
        }
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        NameselectCursor(ObjDescEntry *b);
        virtual ~NameselectCursor();
        void Place(s8 a, s32 b, s32 c, s32 d, s8 e);
        void DrawWithAlpha();
        void Update();

        /* 2b0 */ s8 mAnimId;
        /* 2b1 */ s8 mTimer;
        /* 2b2 */ u8 mAlpha;
    };

    NameselectSetString(s32 a);
    ~NameselectSetString();
    void Reset(s32 a);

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
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeNameselectInit();
};

struct Unk020737c8D;

void ModeNameselectVBlank();

class UnkStruct_020fbf4cC {
public:
    virtual ~UnkStruct_020fbf4cC();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020737c8D *a);
};

class ModeNameselect : public ModeNameselectInit {
public:
    ModeNameselect();
    virtual ~ModeNameselect();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    void ChangeMenu(s32 a);

    /* 034 */ DataFileCache mDataFileCache;
    /* 03c */ BgMgr mBgMgr;
    /* 08c */ Unk020f4fd0 mFont;
    /* 090 */ ModeMessageArgs mMessageArgs;
    /* 0bc */ MessageTextMgr mMessageTextMgr;
    /* 0ec */ Unk020f4754B mMessageWindowMgr;
    /* 158 */ HSN::HeapExpBuf mHeap;
    /* 190 */ UnkStruct_020fbf4cC *mMenu;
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
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MenuNameselectBase(const Unk020737c8D &a);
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
    MenuNameselectFirst(const Unk020737c8D &a) : MenuNameselectBase(a), mTimer(120), mFadingOut(FALSE) {}
    virtual ~MenuNameselectFirst();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 func_v6();
    virtual s32 UpdateNameselectMenu();

    /* 1640 */ s32 mTimer;
    /* 1644 */ u8 mFadingOut;
};

class MenuNameselectInput : public MenuBase {
public:
    MenuNameselectInput(const Unk020737c8D &a);
    virtual ~MenuNameselectInput();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 func_v6();

    void LoadBgs(s32 a);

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
    MenuNameselectConfirm(const Unk020737c8D &a);
    virtual ~MenuNameselectConfirm();
    virtual s32 UpdateMenu();
    virtual void DrawMenu();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 func_v6();

    s32 GetPromptButton(s32 a, s32 b);
    void LoadBgs();

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mToumeiFile;
    /* 1048 */ void *mCharmakeBackFile;
    /* 104c */ Bg mToumeiBg;
    /* 1074 */ Bg mCharmakeBackBg;
    /* 109c */ MessageWindow *mMessageWindow;
    /* 10a0 */ UnkStruct_0208eebc mPromptButtons;
    /* 1110 */ ZSortCamera mCamera;
    /* 1170 */ NameselectPlayer *mPlayer;
    /* 1174 */ s32 mNextMenuId;
    /* 1178 */ u8 mState;
};

class MenuNameselectFinish : public MenuNameselectBase {
public:
    MenuNameselectFinish(const Unk020737c8D &a);
    virtual ~MenuNameselectFinish();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 func_v6();
    virtual s32 UpdateNameselectMenu();

    /* 1640 */ void *mIconFile;
    /* 1644 */ Obj *mIconObj;
    /* 1648 */ HSN::FgmHandle mFgm;
    /* 1658 */ s32 mTimer;
    /* 165c */ s32 mState;
    /* 1660 */ u8 mFadingOut;
};
