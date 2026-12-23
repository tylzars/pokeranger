#pragma once
#include "main/code_020295fc.h"
#include "main/code_020b20e8.h"
#include "types.h"
#include "main/code_02095940.h"
#include "main/code_0201f8d4.h"
#include "main/code_02095d48.h"
#include "main/code_02091280.h"
#include "main/code_02097f4c.h"
#include "main/code_02098a3c.h"
#include "main/code_02000dd8.h"
#include "main/code_020b2624.h"
#include "main/code_020b7ac8.h"
#include "main/code_0202ba08.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_0202b680.h"
#include "main/code_02029ab4.h"
#include "main/code_020b6508.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_0201d69c.h"
#include "main/code_0206facc.h"
#include "main/code_020346f0.h"
#include "main/code_02029f5c.h"
#include "main/code_020b20b0.h"
#include "main/code_0202ad04.h"
#include "main/code_020621d8.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"
#include "main/code_020b0be8.h"

struct MenuMgr;
struct YakumonoCsv;
struct Unk020737c8D;
class MenuDictionary;
struct FontData;
class MenuClearChecker;
class MenuContest;
struct Obj;
class TouchShadowObj;
struct HeapBlock;
class MessageWindow;
class MenuPlayerSub;
class MenuBase;
class TouchObj;
struct DictionaryEntry;
class CursorObjBase;
class ScrollBarBase;
class UnkStruct_0208eebc;
class UnkStruct_0208fbf8;
class MenuCapture;
class SubTextureObj;
struct MessageWindowMgr;
struct TrialData;
struct CallQueue;
class ZukanIcon;
struct YakumonoZukanEntry;
struct PokemonZukanEntry;
class MenuPokemonTap;
class MenuPokemon;
class MenuPlayer;
class SaveMessageTask;
class UnkStruct_0208e818;
struct DemoPenHandle;
struct YakumonoRow;
class Unk020f4724C;
struct FontHolder;
class Unk0207890cB;
class CaptureWinObj;
struct MenuFileButtonPosition;
struct MenuFilePageLayout;
struct MessageWindowMgr;
struct WazaKindAnim;
class MenuCompeTimer;
class DictionaryScrollBarCtrl;
class ScrollBarCtrl;
class CaptureExpWinObj;
class CaptureTimeWinObj;
class CaptureNameWinObj;
class MenuMiniMapFirst;
class MenuMiniMapBase;
class MenuMiniMapNormal;
struct Unk0208eb20B;
struct Unk020295fcE;
class MenuMissionQuestBase;
class MenuMission;
struct FontTableRow;
struct UnkStruct_020ea990;
class MenuNoteBase;
class MenuNoteTap;
class MenuNote;
class MenuMiniMapCapture;
struct SetUpLabel;
class MenuSetUpBase;
class MenuRankingBase;
class WhitePaletteCursorObj;
class MenuRangerTest;
class MenuCaptureCompe;
class MenuRangerTestRanking;
class MenuCaptureCompeRanking;
class MenuSetUpSub;
struct ZukanList;
class MenuPokemonBase;
class MenuSetUp;
struct ZukanSortRow;
class MenuFile;
struct Unk0207e270A;
struct MenuYakumonoWazaKinds;
struct Unk0207fe9cA;
class MenuYakumono;
class MenuPokemonNewEntry;
struct Unk02082178A;
struct MapIconPosition;
class MenuPlayerNoMenu;
struct MenuCaptureColor;
struct ClearCheckerRow;
struct Unk02001af4;
struct InputMgr;
class HeapReuseFreedScope;

typedef TouchObj UnkStruct_0208fffc;

#define TOUCH_AREA_AT_OBJ 1
#define TOUCH_AREA_ON_SCREEN 2

// A drawn object that can be touched inside a rectangle and shifts when pressed.
class TouchObj : public Obj {
public:
    TouchObj(u32 flags);
    TouchObj(TouchObj &source);
    TouchObj(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    virtual ~TouchObj() {}
    virtual void DrawObj() {
        if (IsObjParked(this) == 0) {
            Obj::DrawObj();
        }
    }
    virtual void UpdateObj();

    /* 4c */ s32 mTouchLeft;
    /* 50 */ s32 mTouchTop;
    /* 54 */ s32 mTouchRight;
    /* 58 */ s32 mTouchBottom;
    /* 5c */ s16 mPressOriginX;
    /* 5e */ s16 mPressOriginY;
    /* 60 */ signed char mPressOffsetX;
    /* 61 */ signed char mPressOffsetY;
    /* 62 */ signed char mPressTargetOffsetX;
    /* 63 */ signed char mPressTargetOffsetY;
    /* 64 */ signed char mPressTimer;
    /* 65 */ signed char mReturnFrameCount;
    /* 66 */ signed char mPaletteTimer;
    /* 67 */ signed char mRestorePaletteOffset;
    /* 68 */ u8 mTouchAreaKind;
    /* 69 */ u8 mTouchEnabled;
    /* 6a */ u8 mPressHold;
    /* 6b */ u8 pad_6b;
};

void ResetTouchObjPress(TouchObj *touchObj);
void ClearTouchObjRestorePaletteOffset(TouchObj *touchObj);
void SetTouchObjPressHold(TouchObj *touchObj, u8 holdsPress);

void StartTouchObjPressEx(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                          signed char returnFrameCount, signed char paletteOffset, signed char restorePaletteOffset,
                          u8 holdsPress);

void StartTouchObjPress(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                        signed char returnFrameCount, signed char paletteOffset);
BOOL IsPointInTouchArea(TouchObj *touchObj, s32 x, s32 y);
void SetTouchObjArea(TouchObj *touchObj, u8 areaKind, s32 left, s32 top, s32 right, s32 bottom);
void SetTouchObjParked(TouchObj *touchObj, BOOL parked);
extern MenuMgr *data_020f4724;


void func_020701d0(MenuMgr *mgr, s32 x, s32 y);
void func_020701e4(MenuMgr *mgr);
void func_02070208(MenuMgr *mgr, s32 yakumonoPictureId, s32 reload);
void func_02070318(MenuMgr *mgr, s32 deoxysIndex);
void func_02070418(MenuMgr *mgr, s32 pokemonPictureId, const char *entryName, s32 reload);
void func_02070578(MenuMgr *mgr, s32 pokemonPictureId, s32 reload);
void ClearMenuYesChosen(MenuMgr *mgr);
void func_02070700(MenuMgr *a, s32 b, s32 c);
void func_02070750(MenuMgr *mgr);
void func_02070788(MenuMgr *mgr);
void func_02070798(MenuMgr *mgr, s32 showMode);
void func_020707c8(MenuMgr *mgr);

typedef struct YakumonoRow {
    /* 00 */ s32 mSecondYakumonoId;
    /* 04 */ s32 mNameTextId;
    /* 08 */ const char **mPictureFileName;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ struct YakumonoDrawDesc *mDrawDesc;
    /* 14 */ u16 mPaletteRow;
    /* 16 */ u16 mActionId;
    /* 18 */ AnimChannelCommand *mStartCommands;
    /* 1c */ s32 mDescriptionTextId;
    /* 20 */ YakumonoRequirement mRequirements[4];
} YakumonoRow;

extern YakumonoCsv *gYakumonoCsv;
void func_02070808(MenuMgr *mgr, s32 amount);
void func_02070814(MenuMgr *mgr, s32 max);
void func_02070820(MenuMgr *mgr, s32 fraction);
void func_0207082c(MenuMgr *mgr, s32 value);
void func_02070838(MenuMgr *mgr);
void func_0207085c(MenuMgr *mgr);
void func_02070878(MenuMgr *mgr, s32 hpMax);
void func_02070884(MenuMgr *mgr, s32 hitPoints);
void func_0207089c(MenuMgr *mgr, s32 hitPoints, s32 hpMax);
int IsMenuMgrChoiceOpen(MenuMgr *mgr);
int func_020708cc(MenuMgr *mgr, s32 x, s32 y);
int func_020708f0(MenuMgr *mgr);
int IsNonDetailMenuOpen(MenuMgr *mgr);
void func_02070950(MenuMgr *mgr);
int func_02070968(MenuMgr *mgr);
void func_020709c4(MenuMgr *mgr, s32 trialIndex);
void func_020709e4(MenuMgr *mgr, s32 kind, s32 species, s32 entryNo, u8 detailsHidden);
void func_02070a8c(MenuMgr *mgr, s32 kind, s32 species, s32 entryNo, u8 detailsHidden);
void func_02070aac(MenuMgr *a, s32 b, s32 c, s32 d, u8 pokeIconOnly);
void func_02070bfc(MenuMgr *mgr);
void func_02070c4c(MenuMgr *mgr, s32 mapId);
void func_02070c74(MenuMgr *mgr, s32 mapId);
void func_02070c90(MenuMgr *mgr, s32 menuId, const Unk020737c8D &params);
void func_02070fc4(MenuMgr *mgr, s32 menuId);

struct Unk020737c8D {
    /* 00 */ s32 mMapId;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mEntryNo;
    /* 10 */ s32 mSpecies;
    /* 14 */ s32 mCaptureSpeciesNo;
    /* 18 */ s32 mCaptureCharacterId;
    /* 1c */ u8 mTrialIndex;
    /* 1d */ signed char mReturnMenuId;
    /* 1e */ u8 mUnk_1e;
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mDetailsHidden;
    /* 21 */ u8 mPokeIconOnly;
    /* 22 */ u8 mCloseRequested;
    /* 23 */ u8 pad_23[0x1];
};

class Unk020f4724C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
};

void func_0207107c(MenuMgr *a, s32 b);
void DrawMenuMgr(MenuMgr *mgr);
void func_02071104(MenuMgr *mgr);
void SetDictionaryView(MenuDictionary *menu, s32 view);
s32 UpdateDictionaryEntry(MenuDictionary *menu, u16 x, u16 y);
void PrintDictionaryTitle(MenuDictionary *menu, u16 *text);
void PrintDictionaryRow(MenuDictionary *menu, s32 row, u16 *text);
void PrintDictionaryListText(MenuDictionary *menu, u16 *text);
s32 GetTouchedDictionaryRow(MenuDictionary *menu, u16 x, u16 y);
s32 IsDictionaryCloseChosen(MenuDictionary *menu, u16 x, u16 y);
void DeleteDictionaryRowButtons(MenuDictionary *menu);
s32 GetDictionaryArrowInput(MenuDictionary *menu, u16 x, u16 y);
void PrintDictionaryButtonLabel(MenuDictionary *menu);
void PrintDictionaryBody(MenuDictionary *menu, u16 *text);
void DeleteDictionaryArrows(MenuDictionary *menu);
void CreateDictionaryArrows(MenuDictionary *menu);

typedef struct FontHolder {
    FontHolder();
    ~FontHolder();
    /* 00 */ FontData *mFont;
} FontHolder;

void PrintContestLabels(MenuContest *menu);
void LoadContestObjs(MenuContest *owner);
void LoadContestBg(MenuContest *menu);
s32 GetContestPick(MenuContest *menu, s32 x, s32 y);
extern s32 gMenuKeysEnabled;

class Unk0207890cB {
public:
    virtual ~Unk0207890cB();
};

class TouchShadowObj : public Obj {
public:
    TouchShadowObj(UnkStruct_0208fffc &a) : Obj(a) {
        mTouchObj = 0;
        mOffsetX = 2;
        mOffsetY = 2;
        mTouchObj = &a;
    }
    virtual ~TouchShadowObj() {}
    // Stays where the object rests, so that a press moves the object over its shadow.
    virtual void UpdateObj() {
        TouchObj *touchObj = mTouchObj;
        signed char pressOffsetY = touchObj->mPressOffsetY;
        signed char pressOffsetX = touchObj->mPressOffsetX;
        s32 x = GetObjX(touchObj);
        s32 y = GetObjY(touchObj);
        SetObjPosition(this, mOffsetX + (x - pressOffsetX), mOffsetY + (y - pressOffsetY));
    }

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 4c */ UnkStruct_0208fffc *mTouchObj;
    /* 50 */ s16 mOffsetX;
    /* 52 */ s16 mOffsetY;
};

struct PokemonZukanEntry {
    /* 00 */ u16 mSpecies;
    /* 02 */ u16 mSpeciesNo;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mTypeIndex;
    /* 09 */ u8 mSecondTypeIndex;
    /* 0a */ s16 mPictureOffsetX;
    /* 0c */ s16 mPictureOffsetY;
};

struct YakumonoZukanEntry {
    /* 00 */ u16 mYakumonoId;
    /* 02 */ u16 mSecondYakumonoId;
    /* 04 */ s16 mPictureOffsetX;
    /* 06 */ s16 mPictureOffsetY;
};

struct MenuFileButtonPosition {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
};

struct MenuFilePageLayout {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mButtonCount;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ MenuFileButtonPosition *mButtonPositions;
    /* 0c */ u32 *mButtonTextIds;
};

typedef struct MessageWindowMgr : MessageArgs {
    MessageWindowMgr();
    ~MessageWindowMgr();

    /* 2c */ u16 *mScreenMap;
    /* 30 */ u16 mUploadNonBlankOnly;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ MessageWindow *mWindows[8];
    /* 54 */ HeapBlock **mMainFontNPaletteBlock;
    /* 58 */ HeapBlock **mMainFontBPaletteBlock;
    /* 5c */ HeapBlock **mSubFontNPaletteBlock;
    /* 60 */ HeapBlock **mSubFontBPaletteBlock;
    /* 64 */ void *mFontNPalette;
    /* 68 */ void *mFontBPalette;
} MessageWindowMgr;

inline MessageWindowMgr::MessageWindowMgr() {
    InitMessageWindowMgr(this);
}

inline MessageWindowMgr::~MessageWindowMgr() {
    ReleaseMessageWindowMgr(this);
}

void PrintPlayerData(MenuPlayerSub *menu);
void PrintPlayerDataIfLoaded(MenuPlayerSub *menu);
void ClosePlayerTitleIcon(MenuPlayerSub *menu);
void func_0208c9d4(MenuBase *menu, s32 moveKind);
s32 GetMenuLimitExceptPartner(void *menu);
s32 GetMenuPartyLimit();
s32 CountMenuPartyExceptPartner(void *menu);
s32 CountMenuPartyPokemon();
s32 AppendPokemonLimitCount(void *menu, s32 pos, u16 *text);

typedef struct WazaKindAnim {
    /* 00 */ s32 mWazaKind;
    /* 04 */ s16 mAnimId;
    /* 06 */ u8 pad_06[2];
} WazaKindAnim;

s32 LookupWazaKindAnim(void *menu, s32 wazaKind);
void ClearMenuParams(Unk020737c8D *params);
void FadeOutMenuScreens(MenuBase *menu, int fadeMain, int fadeSub, int frames, int skipsFadeOut);

class CursorObjBase : public TouchObj {
public:
    CursorObjBase(u32 flags);
    CursorObjBase(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags);
    CursorObjBase(CursorObjBase &source);
    virtual ~CursorObjBase();
    virtual void UpdateObj();

    /* 6c */ Obj *mUnk_6c;
    /* 70 */ s16 mUnk_70;
    /* 72 */ s16 mUnk_72;
    /* 74 */ s16 mUnk_74;
    /* 76 */ s16 mUnk_76;
    /* 78 */ s16 mUnk_78;
    /* 7a */ u8 mUnk_7a;
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[0x3];
    /* 80 */ TouchShadowObj *mUnk_80;
};

void func_0208cd18(MenuCompeTimer *timer);
void func_0208cd44(MenuCompeTimer *timer);
void func_0208cd80(MenuCompeTimer *timer, s32 showMode);
void func_0208ce24(MenuCompeTimer *timer);
void func_0208cf98(MenuCompeTimer *a, s32 b);
void func_0208e238(ZukanIcon *icon);

class ZukanIcon {
public:
    ZukanIcon() : mUnk_04(1, 0, 0, 0x40, 0x1c, 0x800) {
        mUnk_04.mUnk_80 = 0;
    }
    ZukanIcon(ZukanIcon &a) : mUnk_04(a.mUnk_04) {
        mUnk_04.mUnk_80 = 0;
        func_0208e238(this);
    }
    virtual ~ZukanIcon();

    /* 04 */ CursorObjBase mUnk_04;
};

class SubTextureObj : public Obj {
public:
    SubTextureObj();
    virtual ~SubTextureObj() {
        FreeBlock(mUnk_4c);
    }
    virtual void AnimateObj();
    virtual void DrawObj() {
        Obj::DrawObj();
    }

    /* 4c */ void *mUnk_4c;
    /* 50 */ u8 *mUnk_50;
    /* 54 */ u8 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

void CreateDictionaryRowButtons(MenuDictionary *menu);
void LoadDictionaryIcons(MenuDictionary *menu);
void LoadDictionaryPicture(MenuDictionary *menu, s32 pictureIndex);
void SetupDictionaryEntryBg(MenuDictionary *menu);
void SetupDictionaryListBg(MenuDictionary *menu);
void LoadDictionaryBgs(MenuDictionary *menu);
void LoadDictionaryZitenBg(MenuDictionary *menu);
void LoadDictionaryData(MenuDictionary *menu);
void StartClearCheckerScroll(MenuClearChecker *menu, int scrollState);
void UpdateClearCheckerScroll(MenuClearChecker *menu);

class ScrollBarBase {
public:
    class ArrowObj : public TouchObj {
    public:
        ArrowObj(u16 a) : TouchObj(a) {
            mRestAnimId = 0;
        }
        ArrowObj(ArrowObj &a) : TouchObj(a) {
            mRestAnimId = a.mRestAnimId;
        }
        virtual ~ArrowObj() {}
        virtual void UpdateObj();

        /* 6c */ s32 mRestAnimId;
    };

    ScrollBarBase(s32 pageRows) : mUnk_04() {
        mUnk_14 = 0;
        mUnk_15 = 0;
        mUnk_16 = pageRows;
        mUnk_17 = 0;
        mUnk_18 = 0;
        mUnk_19 = 0;
        mUnk_1a = 0;
        mUnk_1b = 0;
    }

    virtual void InitArrows() = 0;
    virtual void SetParked(s32 parked) = 0;
    virtual void UpdateParts(s32 input, s32 touchY) = 0;
    virtual void RefreshKnob() = 0;
    virtual s32 GetInput(s32 touchX, s32 touchY) = 0;
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY) = 0;

    /* 04 */ HSN::FgmHandle mUnk_04;
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
};

class ScrollBarCtrl : public ScrollBarBase {
public:
    ScrollBarCtrl(s32 pageRows);
    ~ScrollBarCtrl();
    virtual void InitArrows();
    virtual void SetParked(s32 parked);
    virtual void UpdateParts(s32 input, s32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mUnk_1c;
    /* 20 */ u8 *mUnk_20;
    /* 24 */ ArrowObj *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

struct DictionaryEntry {
    /* 00 */ signed char mView;
    /* 01 */ signed char mPictureIndex;
    /* 02 */ u16 mTitleTextId;
    /* 04 */ u16 mBodyTextId;
    /* 06 */ u16 mListTextId;
};

class DictionaryScrollBarCtrl : public ScrollBarBase {
public:
    DictionaryScrollBarCtrl(s32 pageRows);
    ~DictionaryScrollBarCtrl();
    virtual void InitArrows();
    virtual void SetParked(s32 parked);
    virtual void UpdateParts(s32 input, s32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mUnk_1c;
    /* 20 */ u8 *mUnk_20;
    /* 24 */ ArrowObj *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

void func_0208daf4(ScrollBarBase::ArrowObj *arrow, s32 animId, s32 targetOffsetX, s32 targetOffsetY);
void SetScrollArrowRestAnim(ScrollBarBase::ArrowObj *arrow, s32 animId);
u8 func_0208db44(ScrollBarBase *scrollBar, u32 touchY, s32 top, s32 bottom);
s32 func_0208dba8(ScrollBarBase *scrollBar, s32 rows);
s32 func_0208dbd4(ScrollBarBase *scrollBar, s32 rows);
void func_0208dc04(ScrollBarBase *scrollBar, u8 scrollMax, u8 scroll);
void func_0208dc20(ScrollBarBase *scrollBar, s32 touchX, s32 touchY);

class UnkStruct_0208e818 {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_0208e818() : mUnk_0e00(0x20) {
        mUnk_0e4c = 0;
        mUnk_0e50 = 0;
        mUnk_0e52 = 0;
        mUnk_0e54 = 24;
        mUnk_0e56 = 19;
    }

    /* 000 */ u8 mUnk_00[0xe00];
    /* e00 */ Obj mUnk_0e00;
    /* e4c */ s32 mUnk_0e4c;
    /* e50 */ u16 mUnk_0e50;
    /* e52 */ u16 mUnk_0e52;
    /* e54 */ s16 mUnk_0e54;
    /* e56 */ s16 mUnk_0e56;
};

void func_0208e818(UnkStruct_0208e818 *icon, const char *path);
void func_0208e6f4(UnkStruct_0208e818 *icon);
BOOL func_0208e8bc(UnkStruct_0208eebc *group);
BOOL func_0208e8e8(UnkStruct_0208eebc *group);
s32 func_0208eac8(UnkStruct_0208eebc *p, s32 q);
s32 func_0208eaf4(UnkStruct_0208eebc *p);

class UnkStruct_0208eebc {
public:
    UnkStruct_0208eebc(u16 objFlags, s32 iconCount);
    ~UnkStruct_0208eebc();

    /* 00 */ u16 mUnk_00[0x10];
    /* 20 */ u16 mUnk_20[0x10];
    /* 40 */ PaletteVramRef *mUnk_40;
    /* 44 */ PaletteVramRef *mUnk_44;
    /* 48 */ UnkStruct_0208fbf8 *mUnk_48[9];
    /* 6c */ s32 mUnk_6c;
};

void UpdateCapturePictureBob(MenuCapture *owner);
void LoadCaptureColorPalette(MenuCapture *owner, s32 lineType);
void LoadCaptureBgPalette(MenuCapture *owner, s32 lineType);
void PrintCaptureNames(MenuCapture *owner);
void ClearCaptureText(MenuCapture *owner);
void UpdateCapturePicture(MenuCapture *owner);
void ShowCapturePokemon(MenuCapture *owner, u16 pokemonId, u16 species, u8 animated);

class MenuCompeTimer {
public:
    MenuCompeTimer();
    virtual ~MenuCompeTimer();
    virtual void UpdateTimer();

    /* 04 */ HSN::HeapExpBuf mUnk_04;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 *mUnk_40;
    /* 44 */ Obj *mUnk_44[7];
    /* 60 */ signed char mShowMode;
    /* 61 */ u8 mUnk_61;
    /* 62 */ s16 mUnk_62;
    /* 64 */ s16 mUnk_64;
};

class MenuBase : public ModeFade {
public:
    MenuBase(const Unk020737c8D &a) : mUnk_0014(a), mSkipsFadeOut(0), mFadeFrameCount(0), mUnk_0040(0) {}
    virtual ~MenuBase() {}
    virtual s32 UpdateMenu() = 0;
    virtual void DrawMenu() = 0;
    virtual void StartMenuClose() = 0;
    virtual s32 IsMenuCloseDone() = 0;
    virtual s32 GetMenuId() {
        return 0;
    }
    virtual s32 GetMenuExitChoice() {
        return 0;
    }
    virtual void WriteParams(Unk020737c8D *b) {
        b->mMapId = mUnk_0014.mMapId;
        b->mUnk_04 = mUnk_0014.mUnk_04;
        b->mUnk_06 = mUnk_0014.mUnk_06;
        b->mUnk_08 = mUnk_0014.mUnk_08;
        b->mUnk_0a = mUnk_0014.mUnk_0a;
        b->mEntryNo = mUnk_0014.mEntryNo;
        b->mSpecies = mUnk_0014.mSpecies;
        b->mCaptureSpeciesNo = mUnk_0014.mCaptureSpeciesNo;
        b->mCaptureCharacterId = mUnk_0014.mCaptureCharacterId;
        b->mTrialIndex = mUnk_0014.mTrialIndex;
        b->mReturnMenuId = mUnk_0014.mReturnMenuId;
        b->mUnk_1e = mUnk_0014.mUnk_1e;
        b->mUnk_1f = mUnk_0014.mUnk_1f;
        b->mDetailsHidden = mUnk_0014.mDetailsHidden;
        b->mPokeIconOnly = mUnk_0014.mPokeIconOnly;
        b->mCloseRequested = mUnk_0014.mCloseRequested;
    }
    virtual s32 GetMenuPick(s32 x, s32 y) {
        return -1;
    }
    virtual void OpenMenuIconSet(s32 setIndex) {}
    virtual void CloseMenuIconSet(s32 setIndex) {}
    virtual void SlideInMenuIcon(s32 iconKind) {}
    virtual void SlideOutMenuIcon(s32 iconKind) {}
    virtual void SlideOutMenuEscapeIcons() {}
    virtual void ShowMenuEscapeIcons() {}
    virtual void SetMenuShownTime(s32 shownTime) {}
    virtual void SetMenuIconKindParked(s32 iconKind, s32 parked) {}
    virtual s32 IsMenuChoiceOpen() {
        return 0;
    }
    virtual s32 GetMenuChoice() {
        return -1;
    }
    virtual void RequestMenuPokemonChange(s32 species, s32 speciesNo) {}
    virtual void ShowMenuCapturePokemon(s32 pokemonId, s32 speciesNo) {}
    virtual void HideMenuCapturePokemon() {}
    virtual void SetMenuWindowOffset(s32 *offset) {}
    virtual void ClearMenuWindowOffset() {}
    virtual void AddMenuContestAmount(s32 amount) {}

    /* 04 */ HSN::FgmHandle mUnk_0004;
    /* 14 */ Unk020737c8D mUnk_0014;
    /* 38 */ s32 mSkipsFadeOut;
    /* 3c */ s32 mFadeFrameCount;
    /* 40 */ u16 mUnk_0040;
};

class MenuMiniMapFirst : public MenuBase {
public:
    MenuMiniMapFirst(const Unk020737c8D &a);
    virtual ~MenuMiniMapFirst();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 1;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual s32 IsMenuChoiceOpen() {
        return func_0208e8e8(&mMenuIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }

    /* 0042 */ u8 pad_0042[0x802];
    /* 0844 */ void *mFile;
    /* 0848 */ Bg mUnk_0848;
    /* 0870 */ UnkStruct_0208eebc mMenuIcons;
    /* 08e0 */ s32 mChoice;
    /* 08e4 */ u8 mCloseRequested;
};

class MenuMiniMapBase : public MenuBase {
public:
    MenuMiniMapBase(const Unk020737c8D &params);
    virtual ~MenuMiniMapBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 2;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual s32 IsMenuChoiceOpen() {
        return func_0208e8e8(&mMenuIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void UpdateRadarAnim() = 0;
    virtual void NopMiniMapClose() = 0;
    virtual void PrintSummary() = 0;
    virtual s32 PrintList(s32 forced) = 0;

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels[0xbd0];
    /* 2f84 */ TextPrinter mTextPrinter;
    /* 2fa8 */ u8 pad_2fa8[0x800];
    /* 37a8 */ u8 mRadarMesScreenMap[0x800];
    /* 3fa8 */ u8 mRadarScreenMap[0x1000];
    /* 4fa8 */ u8 mRadarGridScreenMap[0x800];
    /* 57a8 */ void *mUnk_57a8;
    /* 57ac */ void *mRadarMesFile;
    /* 57b0 */ void *mRadarFile;
    /* 57b4 */ void *mRadarGridFile;
    /* 57b8 */ Bg mUnk_57b8;
    /* 57e0 */ Bg mRadarMesBg;
    /* 5808 */ Bg mRadarBg;
    /* 5830 */ Bg mRadarGridBg;
    /* 5858 */ void *mWazaIconFile;
    /* 585c */ void *mMapIconFile;
    /* 5860 */ Obj *mWazaIconObjs[0x15];
    /* 58b4 */ Obj *mMapIconObjs[0x1e];
    /* 592c */ UnkStruct_0208eebc mMenuIcons;
    /* 599c */ s32 mChoice;
    /* 59a0 */ s32 mPendingChoice;
    /* 59a4 */ MessageWindow *mMessageWindow;
    /* 59a8 */ s32 mShownPokemonCount;
    /* 59ac */ s32 mShownPokemonLimit;
    /* 59b0 */ u8 mState;
    /* 59b1 */ u8 mFirstDrawPending;
};

class MenuMiniMapNormal : public MenuMiniMapBase {
public:
    MenuMiniMapNormal(const Unk020737c8D &params);
    virtual ~MenuMiniMapNormal();
    virtual void UpdateRadarAnim();
    virtual void NopMiniMapClose() {}
    virtual void PrintSummary();
    virtual s32 PrintList(s32 forced);
    void ReleaseRadarAnim();
    void StartRadarAnim(s32 a);

    /* 59b2 */ u8 pad_59b2[0x2];
    /* 59b4 */ void *mRadarIconFile;
    /* 59b8 */ Obj *mRadarIconObj;
    /* 59bc */ u8 mRadarAnimPlaying;
};

class MenuMiniMapCapture : public MenuMiniMapBase {
public:
    MenuMiniMapCapture(const Unk020737c8D &params);
    virtual ~MenuMiniMapCapture();
    virtual void UpdateRadarAnim();
    virtual void NopMiniMapClose();
    virtual void PrintSummary();
    virtual s32 PrintList(s32 forced);
};

s32 GetMiniMapFirstIconInput(MenuMiniMapFirst *a, s32 b, s32 c);

class MenuPlayerSub : public MenuBase {
public:
    MenuPlayerSub(const Unk020737c8D &params);
    virtual ~MenuPlayerSub();

    /* 0044 */ u32 mTextPixels[0x680];
    /* 1a44 */ u8 pad_1a44[0x3c0];
    /* 1e04 */ TextPrinter mTextPrinter;
    /* 1e28 */ u8 mScreenMaps[0x1800];
    /* 3628 */ void *mPlayerMenuFile;
    /* 362c */ void *mBackFile;
    /* 3630 */ Bg mPlayerMenuBg;
    /* 3658 */ Bg mBackBg;
    /* 3680 */ void *mRankIconFile;
    /* 3684 */ void *mPlayerIconFile;
    /* 3688 */ void *mCompleteIconFile;
    /* 368c */ Obj *mRankIconObjs[10];
    /* 36b4 */ Obj *mPlayerIconObj;
    /* 36b8 */ Obj *mCompleteIconObj;
    /* 36bc */ UnkStruct_0208e818 mTitleIcon;
    /* 4514 */ u8 mLoaded;
    /* 4515 */ u8 mCompleteShown;
};

s32 GetMiniMapIconInput(MenuMiniMapBase *a, s32 b, s32 c);
void LoadMiniMapIcons(MenuMiniMapBase *a);
void LoadMiniMapWazaIcons(MenuMiniMapBase *a);
void UpdateMiniMap(MenuMiniMapBase *menu);

class MenuPlayer : public MenuPlayerSub {
public:
    MenuPlayer(const Unk020737c8D &params);
    virtual ~MenuPlayer();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 3;
    }

    /* 4516 */ u8 mToumeiScreenMap[0x802];
    /* 4d18 */ void *mToumeiFile;
    /* 4d1c */ Bg mToumeiBg;
    /* 4d44 */ SaveMessageTask *mSaveTask;
    /* 4d48 */ MessageWindow *mMessageWindow;
    /* 4d4c */ UnkStruct_0208eebc mMenuIcons;
    /* 4dbc */ u8 mState;
    /* 4dbd */ u8 mPickedIcon;
};

s32 func_0208e910(UnkStruct_0208eebc *group);

struct Unk0208eb20B {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mPriority;
};

void func_0208eb20(UnkStruct_0208eebc *group, s32 townStatIndex);
void func_0208ec74(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, s32 f);
void func_0208edf8(UnkStruct_0208eebc *a, s32 b, s32 c, u8 d, u8 priority);
void func_0208ee40(UnkStruct_0208eebc *a, s32 b, s32 c);
void func_0208ee58(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, u8 f);
void func_0208f5ec(UnkStruct_0208fbf8 *p, s16 q, s16 r);
void func_0208f600(UnkStruct_0208fbf8 *p, u16 q, u16 r);
BOOL func_0208f614(UnkStruct_0208fbf8 *icon);
void func_0208f674(UnkStruct_0208fbf8 *a, u8 b);
void func_0208f6ec(UnkStruct_0208fbf8 *icon, s32 pressOffset, signed char paletteRow, s32 pushFrameCount,
                   signed char returnFrameCount);
void func_0208f724(UnkStruct_0208fbf8 *p, s32 q);
void func_0208f75c(UnkStruct_0208fbf8 *a, s32 b, s32 c, s32 d);
void func_0208f7d4(UnkStruct_0208fbf8 *p, u16 q, u16 r);
void func_0208f7e8(UnkStruct_0208fbf8 *a, u8 b);
void func_0208f830(UnkStruct_0208fbf8 *a, s32 b);
void func_0208f848(UnkStruct_0208fbf8 *a, s32 b);
void func_0208f878(UnkStruct_0208fbf8 *a, s32 b);
void func_0208fbcc(UnkStruct_0208fbf8 *p, s32 q, s32 r);

class UnkStruct_0208fbf8 {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_0208fbf8() : mUnk_0c24(0) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mKind = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = 0;
    }
    UnkStruct_0208fbf8(u16 a) : mUnk_0c24(a) {
        mUnk_0c90 = 0;
        mUnk_0c94 = 0;
        mUnk_0c98 = 0;
        mKind = 0;
        mUnk_0ca0 = 0;
        mUnk_0ca4 = 0;
        mUnk_0ca8 = 0;
        mUnk_0caa = 0;
        mUnk_0cac = 0;
        mUnk_0cb0 = 0;
        mUnk_0cb4 = 0;
        mUnk_0cb8 = 0;
        mUnk_0cba = 0;
        mUnk_0cbc = 0;
        mUnk_0cbe = 0;
        mUnk_0cc0 = 0;
        mUnk_0cc1 = 0;
        mUnk_0cc4 = a;
    }
    ~UnkStruct_0208fbf8();
    void func_0208fb60();
    void func_0208f8c8(s32 kind, signed char paletteRow, s32 hasShadow, u8 enabled, u8 priority);

    /* 000 */ Unk020295fcE *mUnk_0000;
    /* 004 */ u8 mUnk_0004[0xc00];
    /* c04 */ u16 mUnk_0c04[16];
    /* c24 */ TouchObj mUnk_0c24;
    /* c90 */ Obj *mUnk_0c90;
    /* c94 */ Obj *mUnk_0c94;
    /* c98 */ s32 mUnk_0c98;
    /* c9c */ u8 mKind;
    /* ca0 */ s32 mUnk_0ca0;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ u16 mUnk_0ca8;
    /* caa */ u16 mUnk_0caa;
    /* cac */ s32 mUnk_0cac;
    /* cb0 */ s32 mUnk_0cb0;
    /* cb4 */ s32 mUnk_0cb4;
    /* cb8 */ s16 mUnk_0cb8;
    /* cba */ s16 mUnk_0cba;
    /* cbc */ s16 mUnk_0cbc;
    /* cbe */ s16 mUnk_0cbe;
    /* cc0 */ u8 mUnk_0cc0;
    /* cc1 */ u8 mUnk_0cc1;
    /* cc4 */ s32 mUnk_0cc4;
};

class MenuPlayerNoMenu : public MenuPlayerSub {
public:
    MenuPlayerNoMenu(const Unk020737c8D &params);
    virtual ~MenuPlayerNoMenu();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 4;
    }

    /* 4516 */ u8 mToumeiScreenMap[0x802];
    /* 4d18 */ void *mToumeiFile;
    /* 4d1c */ Bg mToumeiBg;
    /* 4d44 */ u8 mStarted;
};

extern TrialData *gTrialData;

class MenuNoteBase : public MenuBase {
public:
    MenuNoteBase(const Unk020737c8D &params);
    virtual ~MenuNoteBase();
    virtual void DrawMenu() {}
    void PrintPlaceName();

    /* 44 */ u32 mTextPixels[0xf0];
    /* 404 */ TextPrinter mTextPrinter;
    /* 428 */ u8 mScreenMaps[0x1800];
    /* 1c28 */ void *mWorldMapFile;
    /* 1c2c */ void *mWorldMap2File;
    /* 1c30 */ Bg mWorldMapBg;
    /* 1c58 */ Bg mWorldMap2Bg;
    /* 1c80 */ BgDesc *mWorldMap2BgDesc;
    /* 1c84 */ void *mMapIconFile;
    /* 1c88 */ Obj *mMapIconObjs[22];
    /* 1ce0 */ u8 mToumeiScreenMap[0x804];
};

struct UnkStruct_020ea990 {
    /* 00 */ const char *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mShadowAnimId;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
};

class MenuNote : public MenuNoteBase {
public:
    MenuNote(const Unk020737c8D &params);
    virtual ~MenuNote();
    virtual s32 UpdateMenu();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 5;
    }

    /* 24e4 */ void *mToumeiFile;
    /* 24e8 */ Bg mToumeiBg;
    /* 2510 */ UnkStruct_0208eebc mMenuIcons;
    /* 2580 */ UnkStruct_0208e818 mTitleIcon;
    /* 33d8 */ UnkStruct_0208fbf8 mUnk_33d8;
    /* 40a0 */ u8 mUnk_40a0;
    /* 40a1 */ u8 mPickedIcon;
    /* 40a2 */ u8 mState;
};

class MenuNoteTap : public MenuNoteBase {
public:
    MenuNoteTap(const Unk020737c8D &params);
    virtual ~MenuNoteTap();
    virtual s32 UpdateMenu();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 6;
    }

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ Bg mUnk_24e8;
    /* 2510 */ UnkStruct_0208e818 mTitleIcon;
};

class MenuMissionQuestBase : public MenuBase {
public:
    MenuMissionQuestBase(const Unk020737c8D &params);
    virtual ~MenuMissionQuestBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual s32 UpdateScreen() = 0;
    virtual void SetMissionId(s32 scrollDirection) = 0;
    virtual s32 HasMission() = 0;
    virtual void PrintDetail();
    s32 GetMissionBaseIconInput(u16 a, u16 b);
    void SetMissionBaseObjsParked(s32 parked);
    void UpdateClientPicturePosition();
    void LoadClientPicture();
    void UpdatePageScroll();
    void CopyDetailText(u16 *a, const u16 *b);

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels[0x820];
    /* 20c4 */ TextPrinter mTextPrinter;
    /* 20e8 */ u8 mScreenMap[0x1000];
    /* 30e8 */ u8 mBackScreenMap[0x800];
    /* 38e8 */ void *mBgFile;
    /* 38ec */ void *mBackBgFile;
    /* 38f0 */ Bg mBg;
    /* 3918 */ Bg mBackBg;
    /* 3940 */ UnkStruct_0208e818 mTitleIcon;
    /* 4798 */ UnkStruct_0208eebc mMenuIcons;
    /* 4808 */ UnkStruct_0208fbf8 mUnk_4808;
    /* 54d0 */ s32 mMissionId;
    /* 54d4 */ s32 mHasMission;
    /* 54d8 */ s32 mChoice;
    /* 54dc */ u8 mInputDisabled;
    /* 54dd */ u8 mFirstDrawPending;
    /* 54de */ u8 pad_54de[0x2];
    /* 54e0 */ void *mUnk_54e0;
    /* 54e4 */ Obj *mUnk_54e4[2];
    /* 54ec */ SubTextureObj *mClientPicture;
    /* 54f0 */ u16 mScrollX;
    /* 54f2 */ u16 mScrollY;
    /* 54f4 */ u8 mScrollState;
};

// callees without a header yet
void *operator new(unsigned long size);
extern "C" void DC_FlushRange(const void *a, u32 b);

class MenuMission : public MenuMissionQuestBase {
public:
    MenuMission(const Unk020737c8D &params);
    virtual ~MenuMission();
    virtual s32 GetMenuId() {
        return 5;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual s32 HasMission();

    /* 54f5 */ u8 pad_54f5[0x3];
    /* 54f8 */ MessageWindow *mMessageWindow;
    /* 54fc */ u8 mState;
};

void OpenPlayerTitleIcon(MenuPlayerSub *menu, s32 x, s32 y, u16 frames);
void CreatePlayerSubObjs(MenuPlayerSub *owner);
void LoadPlayerSubBgs(MenuPlayerSub *menu);
void LoadPlayerSub(MenuPlayerSub *menu);
void UpdatePlayerSub(MenuPlayerSub *menu);

class MenuRangerTest : public MenuMissionQuestBase {
public:
    MenuRangerTest(const Unk020737c8D &params);
    virtual ~MenuRangerTest() {}
    virtual s32 GetMenuId() {
        return 22;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual s32 HasMission();
    virtual void PrintDetail();
};

struct SetUpLabel {
    /* 00 */ s32 mTextId;
    /* 04 */ u8 mWidth;
    /* 05 */ u8 mHeight;
    /* 06 */ u8 mTextColor;
    /* 07 */ u8 mSecondColor;
    /* 08 */ u8 mBackColor;
    /* 09 */ u8 pad_09[0x3];
};

class MenuCaptureCompe : public MenuMissionQuestBase {
public:
    MenuCaptureCompe(const Unk020737c8D &params);
    virtual ~MenuCaptureCompe() {}
    virtual s32 GetMenuId() {
        return 23;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual s32 HasMission();
};

class MenuRankingBase : public MenuBase {
public:
    MenuRankingBase(const Unk020737c8D &a)
        : MenuBase(a), mBgFile(0), mBackBgFile(0), mBg(0), mBackBg(0), mMenuIcons(0, 2), mUnk_4808(0), mChoice(-1),
          mTouchDisabled(0), mFirstDrawPending(1) {}
    virtual ~MenuRankingBase();
    s32 GetRankingIconInput(u16 a, u16 b);
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void NopRankingFirstUpdate() = 0;

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ TextPrinter mUnk_20c4;
    /* 20e8 */ u8 mScreenMap[0x1000];
    /* 30e8 */ u8 mBackScreenMap[0x800];
    /* 38e8 */ void *mBgFile;
    /* 38ec */ void *mBackBgFile;
    /* 38f0 */ Bg mBg;
    /* 3918 */ Bg mBackBg;
    /* 3940 */ UnkStruct_0208e818 mTitleIcon;
    /* 4798 */ UnkStruct_0208eebc mMenuIcons;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mChoice;
    /* 4810 */ u8 mTouchDisabled;
    /* 4811 */ u8 mFirstDrawPending;
    /* 4812 */ u8 pad_4812[2];
};

s32 IsMenuPictureAnimDone(MenuMgr *mgr);

class MenuRangerTestRanking : public MenuRankingBase {
public:
    MenuRangerTestRanking(const Unk020737c8D &params);
    virtual ~MenuRangerTestRanking() {}
    virtual s32 GetMenuId() {
        return 24;
    }
    virtual void NopRankingFirstUpdate();
};

class MenuCaptureCompeRanking : public MenuRankingBase {
public:
    MenuCaptureCompeRanking(const Unk020737c8D &params);
    virtual ~MenuCaptureCompeRanking() {}
    virtual s32 GetMenuId() {
        return 25;
    }
    virtual void NopRankingFirstUpdate();
};

class WhitePaletteCursorObj {
public:
    WhitePaletteCursorObj(u32 a) : mCursorObj(a) {
        mCursorObj.mUnk_80 = 0;
    }
    WhitePaletteCursorObj(CursorObjBase &a) : mCursorObj(a) {
        mCursorObj.mUnk_80 = 0;
    }
    ~WhitePaletteCursorObj();

    /* 00 */ CursorObjBase mCursorObj;
    /* 84 */ u16 mWhitePalette[16];
};

class MenuSetUpBase : public MenuPlayerSub {
public:
    MenuSetUpBase(const Unk020737c8D &params);
    virtual ~MenuSetUpBase();
    void PrintButtonLabels();
    void PrintBgLabels();
    void SetMessageWindowStyleSetting(u8 style);
    void QueueMessageWindowStyleSample();
    s32 UpdateSetUpButtons();
    void CreateButtons();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 21;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual s32 UpdateScreen() = 0;

    /* 4516 */ u8 pad_4516[0x2];
    /* 4518 */ u8 mLabelPixels[0x140];
    /* 4658 */ u8 pad_4658[0x1180];
    /* 57d8 */ u8 mSampleScreenMap[0x800];
    /* 5fd8 */ u8 mScreenMap[0x1000];
    /* 6fd8 */ void *mSampleBgFile;
    /* 6fdc */ void *mBgFile;
    /* 6fe0 */ Bg mSampleBg;
    /* 7008 */ Bg mCreateBg;
    /* 7030 */ BgDesc *mSampleBgDesc;
    /* 7034 */ BgDesc *mBgDesc;
    /* 7038 */ void *mButtonFile;
    /* 703c */ Obj *mMarkObjs[2];
    /* 7044 */ WhitePaletteCursorObj *mButtonObjs[5];
    /* 7058 */ u8 mSampleBgIndex;
    /* 7059 */ u8 mBgIndex;
    /* 705a */ u8 mObjFlags;
    /* 705b */ u8 mState;
    /* 705c */ u8 mInputStep;
    /* 705d */ u8 pad_705d[0x3];
    /* 7060 */ s32 mReturnMenuId;
};

class MenuSetUp : public MenuSetUpBase, public BgHandle {
public:
    MenuSetUp(const Unk020737c8D &params);
    virtual ~MenuSetUp();
    void LoadSetUpBgs();
    virtual s32 UpdateScreen();
    virtual void vfunc_2();
    virtual void ReleaseBg();

    /* 7070 */ UnkStruct_0208fbf8 mUnk_7070;
};

class MenuSetUpSub : public MenuSetUpBase {
public:
    MenuSetUpSub(const Unk020737c8D &params);
    virtual ~MenuSetUpSub() {}
    void LoadSetUpSubBgs();
    virtual s32 UpdateScreen();
};

struct ZukanList {
    ZukanList()
        : mFile(0), mPokemonEntries(0), mYakumonoEntries(0), mSeenCount(0), mCapturedCount(0), mHoldsPokemonList(1) {}
    ~ZukanList();

    /* 00 */ void *mFile;
    /* 04 */ PokemonZukanEntry *mPokemonEntries;
    /* 08 */ YakumonoZukanEntry *mYakumonoEntries;
    /* 0c */ s32 mSeenCount;
    /* 10 */ s32 mCapturedCount;
    /* 14 */ u8 mHoldsPokemonList;
};

class MenuPokemonBase : public MenuBase {
public:
    MenuPokemonBase(const Unk020737c8D &params);
    virtual ~MenuPokemonBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual s32 IsMenuChoiceOpen() {
        return mChoiceOpen;
    }
    virtual s32 UpdateScreen() = 0;
    virtual void LoadBgs() = 0;
    virtual void PrintProfile() = 0;
    virtual void PrintDescription() = 0;
    virtual void UpdateObjPositions() = 0;
    virtual void SetupWazaIcons() = 0;
    virtual void ShowPicture() = 0;

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels;
    /* 0048 */ u8 pad_0048[0x127c];
    /* 12c4 */ u32 mDescriptionTextPixels[0x550];
    /* 2804 */ TextPrinter mTextPrinter;
    /* 2828 */ u8 pad_2828[0x800];
    /* 3028 */ u8 mMesScreenMap[0x800];
    /* 3828 */ u8 mListScreenMap[0x1000];
    /* 4828 */ u8 mBackScreenMap[0x800];
    /* 5028 */ void *mUnk_5028;
    /* 502c */ void *mMesBgFile;
    /* 5030 */ void *mListBgFile;
    /* 5034 */ void *mBackBgFile;
    /* 5038 */ Bg mUnk_5038;
    /* 5060 */ Bg mMesBg;
    /* 5088 */ Bg mListBg;
    /* 50b0 */ Bg mBackBg;
    /* 50d8 */ UnkStruct_0208eebc mMenuIcons;
    /* 5148 */ s32 mChoice;
    /* 514c */ ZukanList mZukanList;
    /* 5164 */ UnkStruct_0208e818 mTitleIcon;
    /* 5fbc */ u8 mFirstDrawPending;
    /* 5fbd */ u8 mChoiceOpen;
};

class MenuPokemon : public MenuPokemonBase {
public:
    MenuPokemon(const Unk020737c8D &params, s32 menuId, s32 returnMenuId);
    virtual ~MenuPokemon();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return mMenuId;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual void RequestMenuPokemonChange(s32 species, s32 speciesNo);
    virtual s32 UpdateScreen();
    virtual void LoadBgs();
    virtual void PrintProfile();
    virtual void PrintDescription();
    virtual void UpdateObjPositions();
    virtual void SetupWazaIcons();
    virtual void ShowPicture();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mReleaseIconFile;
    /* 5fc4 */ void *mWazaIconFile;
    /* 5fc8 */ Obj *mCountObjs[5];
    /* 5fdc */ Obj *mWazaIconObjs[3];
    /* 5fe8 */ s32 mMenuId;
    /* 5fec */ s32 mReturnMenuId;
    /* 5ff0 */ UnkStruct_0208eebc mYesNoIcons;
    /* 6060 */ UnkStruct_0208eebc mActionIcons;
    /* 60d0 */ s32 mShownCount;
    /* 60d4 */ s32 mShownLimit;
    /* 60d8 */ s32 mSpeciesNo;
    /* 60dc */ s32 mSpecies;
    /* 60e0 */ s32 mNextSpeciesNo;
    /* 60e4 */ s32 mNextSpecies;
    /* 60e8 */ s32 mScrollX;
    /* 60ec */ u8 mScrollState;
    /* 60ed */ u8 mState;
};

class MenuPokemonTap : public MenuPokemonBase {
public:
    MenuPokemonTap(const Unk020737c8D &params, s32 menuId);
    virtual ~MenuPokemonTap();
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return mMenuId;
    }
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual s32 UpdateScreen();
    virtual void LoadBgs();
    virtual void PrintProfile();
    virtual void PrintDescription();
    virtual void UpdateObjPositions();
    virtual void SetupWazaIcons();
    virtual void ShowPicture();
    virtual void SetupSpeciesNo();
    virtual void SetupSpecies();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mNoPictureIconFile;
    /* 5fc4 */ void *mWazaIconFile;
    /* 5fc8 */ Obj *mNoPictureIconObj;
    /* 5fcc */ Obj *mWazaIconObjs[3];
    /* 5fd8 */ s32 mMenuId;
    /* 5fdc */ s32 mSpeciesNo;
    /* 5fe0 */ s32 mSpecies;
    /* 5fe4 */ u8 mState;
};

s32 FindZukanYakumonoEntry(ZukanList *list, s32 yakumonoId);
s32 FindZukanPokemonEntry(ZukanList *list, s32 speciesNo);
BOOL LoadZukanList(ZukanList *list, s32 menuId);
void SetSetUpButtonPressed(MenuSetUpBase *menu, s32 button, s32 pressed);

class MenuPokemonNewEntry : public MenuPokemonBase {
public:
    MenuPokemonNewEntry(const Unk020737c8D &params);
    virtual ~MenuPokemonNewEntry();
    virtual s32 GetMenuId() {
        return 18;
    }
    virtual s32 UpdateScreen() {
        return 18;
    }
    virtual void LoadBgs();
    virtual void PrintProfile();
    virtual void PrintDescription();
    virtual void UpdateObjPositions();
    virtual void SetupWazaIcons();
    virtual void ShowPicture();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mWazaIconFile;
    /* 5fc4 */ Obj *mWazaIconObjs[3];
};

// Menu screen for one yakumono: its name, text, picture and the icons of the Pokemon moves it lists.
class MenuYakumono : public MenuPokemonBase {
public:
    MenuYakumono(const Unk020737c8D &params);
    virtual ~MenuYakumono();
    virtual s32 GetMenuId() {
        return 19;
    }
    virtual s32 UpdateScreen();
    virtual void LoadBgs();
    virtual void PrintProfile();
    virtual void PrintDescription();
    virtual void UpdateObjPositions();
    virtual void SetupWazaIcons();
    virtual void ShowPicture();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mWazaIconFile;
    /* 5fc4 */ Obj *mWazaIconObjs[12];
};

struct ZukanSortRow {
    /* 00 */ u16 mFilter52Entry;
    /* 02 */ u16 mFilter51Entry;
    /* 04 */ u16 mFilter50Entry;
    /* 06 */ u16 mFilter49Entry;
    /* 08 */ u16 mFilter48Entry;
    /* 0a */ u16 mFilter1Entry;
    /* 0c */ u16 mFilter2Entry;
    /* 0e */ u16 mFilter3Entry;
    /* 10 */ u16 mFilter4Entry;
    /* 12 */ u16 mFilter5Entry;
    /* 14 */ u16 mFilter6Entry;
    /* 16 */ u16 mFilter7Entry;
    /* 18 */ u16 mFilter8Entry;
    /* 1a */ u16 mFilter9Entry;
};

class MenuFile : public MenuBase, public BgHandle {
public:
    void PrintFileYakumonoDetail(u16 entry);
    void PrintFilePokemonDetail(s32 entry);
    void ShowSelectedWazaIcons();
    void ShowSelectedPicture();
    void PlaceDetailObjs();
    void StartDetailSlide(u8 slideState);
    void UpdateDetailSlide();
    void PrintSelectedDetail();
    void LoadFileDetailBg();
    s32 IsFileYakumonoReactionSeen(s32 entry);
    s32 IsFileYakumonoSeen(s32 entry);
    s32 IsFilePokemonCaptured(s32 entry);
    s32 IsFilePokemonSeenOnly(s32 entry);
    void UpdateListSlide();
    void BuildListKind17(ZukanSortRow *sortRows);
    void BuildListKind16(ZukanSortRow *sortRows);
    void BuildListKind15();
    void BuildListKind13(ZukanSortRow *sortRows);
    void BuildListKind12();
    void BuildListKind10(ZukanSortRow *sortRows);
    void BuildListKind7();
    void BuildListKind6();
    void BuildListKind3();
    void BuildListKind9(ZukanSortRow *sortRows);
    void BuildListKind8(ZukanSortRow *sortRows);
    void BuildListKind2(ZukanSortRow *sortRows);
    void BuildListKind1(ZukanSortRow *sortRows);
    u16 GetSortedFileEntry(ZukanSortRow *sortRows, u16 rowIndex);
    void BuildFileList();
    void OpenFileList(s32 menuId);
    void RequestPageChange(s32 nextState, s32 nextPage, s32 soundKind, s32 listKind, s32 listFilter);
    void ScrollFileList(s32 amount);
    void PrintFileRows();
    void PrintFileTitle();
    void RefreshFileListMarks();
    void AttachPageIcons(s32 page);
    void PrintPageLabel(s32 page, s32 button);
    void PrintPageLabels(s32 page);
    void WaitPageSlideOut();
    void StartPageSlideOut();
    void SlidePageButtonsSideways();
    void WaitPageButtonsReturn();
    void StartPageButtonsReturn();
    void WaitFourthButtonSlide();
    void StartFourthButtonSlide();
    void WaitNextPageSlide();
    void SetupNextPage();
    void GatherPageButtons();
    void WaitPagePress();
    void SwapPickedPageButton();
    void UpdateFilePage16();
    void UpdateFilePage15();
    void UpdateFilePage14();
    void UpdateFilePage13();
    void UpdateFilePage12();
    void UpdateFilePage11();
    void UpdateFilePage10();
    void UpdateFilePage9();
    void UpdateFilePage8();
    void UpdateFilePage7();
    void UpdateFilePage6();
    void UpdateFilePage5();
    void UpdateFilePage4();
    void UpdateFilePage3();
    void UpdateFilePage2();
    void UpdateFilePage1();
    void UpdateFileListInput();
    void UpdatePageInput();
    void WaitPageSlideIn();
    void StartPageSlideIn();
    void UpdatePageState();
    s32 GetFileKeyInput();
    s32 GetTouchedFileCursor();
    void UpdateFileKeyRepeat();
    void LoadFileScreen();
    MenuFile(const Unk020737c8D &params);
    virtual ~MenuFile();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 3;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void vfunc_2();
    virtual void ReleaseBg();

    /* 0050 */ u32 mDetailTextPixels;
    /* 0054 */ u8 pad_0054[0x117c];
    /* 11d0 */ u32 mListTextPixels;
    /* 11d4 */ u8 pad_11d4[0x2b3c];
    /* 3d10 */ u32 mLabelTextPixels[0xa0];
    /* 3f90 */ TextPrinter mTextPrinter;
    /* 3fb4 */ u32 mPageScreenMap;
    /* 3fb8 */ u8 pad_3fb8[0x7fc];
    /* 47b4 */ u8 mListScreenMap[0x1000];
    /* 57b4 */ u8 mMesScreenMap[0x800];
    /* 5fb4 */ u8 mDetailScreenMap[0x1000];
    /* 6fb4 */ void *mPageBgFile;
    /* 6fb8 */ void *mListBgFile;
    /* 6fbc */ void *mDetailBgFile;
    /* 6fc0 */ void *mMesBgFile;
    /* 6fc4 */ Bg mPageBg;
    /* 6fec */ Bg mListBg;
    /* 7014 */ Bg mDetailBg;
    /* 703c */ Bg mMesBg;
    /* 7064 */ void *mArrowFile;
    /* 7068 */ void *mButtonFile;
    /* 706c */ void *mLabelFile;
    /* 7070 */ void *mPageIconFile;
    /* 7074 */ void *mCheckFile;
    /* 7078 */ void *mWazaIconFile;
    /* 707c */ WhitePaletteCursorObj *mCursors[3];
    /* 7088 */ ZukanIcon *mPageButtons[16];
    /* 70c8 */ Obj *mLabelObjs[14];
    /* 7100 */ Obj *mPageIconObjs[10];
    /* 7128 */ Obj *mCheckObjs[7];
    /* 7144 */ Obj *mWazaIconObjs[3];
    /* 7150 */ ZukanList mListData;
    /* 7168 */ UnkStruct_0208e818 mTitleIcon;
    /* 7fc0 */ UnkStruct_0208fbf8 *mUnk_7fc0;
    /* 7fc4 */ u16 mRepeatKeys;
    /* 7fc6 */ u16 mRepeatedKeys;
    /* 7fc8 */ u8 mRepeatTimer;
    /* 7fc9 */ u8 pad_7fc9[0x1];
    /* 7fca */ u16 mListEntries[214];
    /* 8176 */ u8 pad_8176[0x2];
    /* 8178 */ s32 mListKind;
    /* 817c */ s32 mListFilter;
    /* 8180 */ s32 mPageState;
    /* 8184 */ s32 mNextPageState;
    /* 8188 */ s32 mPage;
    /* 818c */ s32 mNextPage;
    /* 8190 */ s32 mListScrollX;
    /* 8194 */ s32 mDetailScrollX;
    /* 8198 */ s32 mPickedButton;
    /* 819c */ s32 mLastListAction;
    /* 81a0 */ s16 mScroll;
    /* 81a2 */ s16 mListCount;
    /* 81a4 */ u8 mRow;
    /* 81a5 */ u8 mDetailPage;
    /* 81a6 */ u8 mDetailSlideState;
    /* 81a7 */ u8 mListSlideState;
    /* 81a8 */ u8 mDetailMovesRemaining;
    /* 81a9 */ u8 mState;
    /* 81aa */ u8 mUnk_81aa;
    /* 81ab */ u8 mUnk_81ab;
    /* 81ac */ u8 mDeoxysForm;
    /* 81ad */ u8 mClosePending;
    /* 81ae */ u8 mUnk_81ae;
    /* 81af */ u8 mShowsPokemon;
    /* 81b0 */ u8 mArrowHeld;
};

s32 GetPokemonBaseIconInput(MenuPokemonBase *menu, u16 x, u16 y);

struct Unk0207e270A {
    /* 00 */ s16 mUnk_00[4];
};

struct MenuYakumonoWazaKinds {
    /* 00 */ u8 mWazaKinds[4];
};

struct Unk0207fe9cA {
    /* 00 */ s16 mUnk_00[7];
};

s32 GetPokemonTapIconInput(MenuPokemonTap *menu, s32 x, s32 y);

class CaptureWinObj {
public:
    CaptureWinObj();
    CaptureWinObj(s16 x, s16 y);
    virtual ~CaptureWinObj();
    virtual void ShowContents() {}
    virtual void HideContents() {}
    virtual void UpdateContents() {}

    void func_020785e4(s32 state, s32 targetX, s32 targetY);
    void func_020785fc(const char *fileName);
    void func_020786c4(s32 x, s32 y);
    void func_020786ec(s32 x, s32 y, s32 delayTimer, u8 animated);
    void func_02078718();

    /* 04 */ Obj *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s8 mUnk_1a;
};

class CaptureNameWinObj : public CaptureWinObj {
public:
    CaptureNameWinObj(s16 x, s16 y);
    virtual ~CaptureNameWinObj();
    virtual void ShowContents();
    virtual void HideContents();
    virtual void UpdateContents();

    void func_020784ec();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ u8 **mUnk_20;
    /* 24 */ s16 mUnk_24;
};

s32 GetPokemonIconInput(MenuPokemon *menu, s32 x, s32 y);
void StartPokemonScroll(MenuPokemon *menu, s32 scrollState);
void UpdatePokemonScroll(MenuPokemon *menu);
void UpdatePartyCountObjs(MenuPokemon *menu);
void LoadPartyCountObjs(MenuPokemon *owner);

class CaptureTimeWinObj : public CaptureWinObj {
public:
    CaptureTimeWinObj(s16 x, s16 y);
    virtual ~CaptureTimeWinObj();
    virtual void ShowContents();
    virtual void HideContents();
    virtual void UpdateContents();

    void func_02078150(u32 shownTime);
    void func_02078154();
    void func_02078238(s32 x, s32 y, s32 delayTimer, u32 lineType, u8 animated);
    void func_020782a0();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Obj *mUnk_20[5];
    /* 34 */ u32 mUnk_34;
};

struct Unk02082178A {
    /* 00 */ s16 mUnk_00[7];
};

class CaptureExpWinObj : public CaptureWinObj {
public:
    CaptureExpWinObj(s16 x, s16 y);
    virtual ~CaptureExpWinObj();
    virtual void ShowContents();
    virtual void HideContents();
    virtual void UpdateContents();

    void func_02077f08(s32 x, s32 y, s32 delayTimer, s32 lineType, u8 animated);
    void func_02077f80();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Obj *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ u8 **mUnk_28;
    /* 2c */ s16 mUnk_2c;
};

u8 GetPlayerIconInput(MenuPlayer *menu, s32 x, s32 y);
void OpenPlayerMenuIcons(MenuPlayer *menu);

struct MapIconPosition {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
};

class MenuCapture : public MenuBase {
public:
    MenuCapture(const Unk020737c8D &params);
    virtual ~MenuCapture();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 20;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual void SlideInMenuIcon(s32 iconKind);
    virtual void SlideOutMenuIcon(s32 iconKind);
    virtual void SlideOutMenuEscapeIcons();
    virtual void ShowMenuEscapeIcons();
    virtual void SetMenuShownTime(s32 shownTime);
    virtual void SetMenuIconKindParked(s32 iconKind, s32 parked);
    virtual s32 IsMenuChoiceOpen() {
        return func_0208e8e8(&mYesNoIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void ShowMenuCapturePokemon(s32 pokemonId, s32 speciesNo);
    virtual void HideMenuCapturePokemon();
    virtual void SetMenuWindowOffset(s32 *offset);
    virtual void ClearMenuWindowOffset();

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels[0x4c0];
    /* 1344 */ TextPrinter mTextPrinter;
    /* 1368 */ u8 pad_1368[0x800];
    /* 1b68 */ u8 mCapture1ScreenMap[0x800];
    /* 2368 */ u8 mCapture3ScreenMap[0x1000];
    /* 3368 */ u8 mCapture2ScreenMap[0x800];
    /* 3b68 */ void *mUnk_3b68;
    /* 3b6c */ void *mCapture1File;
    /* 3b70 */ void *mCapture3File;
    /* 3b74 */ void *mCapture2File;
    /* 3b78 */ Bg mUnk_3b78;
    /* 3ba0 */ Bg mCapture1Bg;
    /* 3bc8 */ Bg mCapture3Bg;
    /* 3bf0 */ Bg mCapture2Bg;
    /* 3c18 */ void *mUnk_3c18;
    /* 3c1c */ void *mCapture3PaletteFile;
    /* 3c20 */ void *mColorPaletteFile;
    /* 3c24 */ BgDesc *mCapture2BgDesc;
    /* 3c28 */ void *mUnk_3c28;
    /* 3c2c */ u8 **mCapture3Palettes;
    /* 3c30 */ u8 **mColorPalettes;
    /* 3c34 */ CaptureNameWinObj mNameWindow;
    /* 3c5c */ CaptureTimeWinObj mTimeWindow;
    /* 3c94 */ CaptureExpWinObj mExpWindow;
    /* 3cc4 */ u16 mUnk_3cc4;
    /* 3cc6 */ u8 mPaletteFrames;
    /* 3cc7 */ u8 mPaletteIndex;
    /* 3cc8 */ u8 mPictureState;
    /* 3cc9 */ u8 mPictureFrames;
    /* 3cca */ u16 mShownSpecies;
    /* 3ccc */ u16 mPendingSpecies;
    /* 3cce */ u16 mShownPokemonId;
    /* 3cd0 */ u16 mPendingPokemonId;
    /* 3cd2 */ u16 mPictureBobY;
    /* 3cd4 */ u16 mBobFrames;
    /* 3cd6 */ u16 mBobbingUp;
    /* 3cd8 */ UnkStruct_0208eebc mMenuIcons;
    /* 3d48 */ UnkStruct_0208eebc mYesNoIcons;
    /* 3db8 */ s32 mChoice;
    /* 3dbc */ s32 mPickedIcon;
    /* 3dc0 */ s32 mNextMenuId;
    /* 3dc4 */ u8 mState;
    /* 3dc5 */ u8 mWindowOffsetSet;
    /* 3dc6 */ u8 pad_3dc6[2];
};

class MenuContest : public MenuBase {
public:
    MenuContest(const Unk020737c8D &params);
    virtual ~MenuContest();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 28;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual void SlideInMenuIcon(s32 iconKind);
    virtual void SlideOutMenuIcon(s32 iconKind);
    virtual void SlideOutMenuEscapeIcons();
    virtual void ShowMenuEscapeIcons() {}
    virtual s32 IsMenuChoiceOpen() {
        return func_0208e8e8(&mYesNoIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void AddMenuContestAmount(s32 amount);

    void UpdateContestRemovedDisplay();
    void UpdateContestScoreDisplay();
    void UpdateContestTimeDisplay();

    /* 0042 */ u8 pad_0042[0xac2];
    /* 0b04 */ TextPrinter mTextPrinter;
    /* 0b28 */ u32 mScreenMap;
    /* 0b2c */ u8 pad_0b2c[0x7fc];
    /* 1328 */ void *mBgFile;
    /* 132c */ Bg mBg;
    /* 1354 */ UnkStruct_0208eebc mMenuIcons;
    /* 13c4 */ UnkStruct_0208eebc mYesNoIcons;
    /* 1434 */ s32 mChoice;
    /* 1438 */ u8 *mStandObjDesc;
    /* 143c */ void *mObjFile;
    /* 1440 */ Obj *mLabelObj;
    /* 1444 */ Obj *mTimeDigitObjs[5];
    /* 1458 */ Obj *mTimeMarkObjs[3];
    /* 1464 */ Obj *mScoreDigitObjs[7];
    /* 1480 */ Obj *mRemovedCountDigitObjs[4];
    /* 1490 */ u32 mShownTime;
    /* 1494 */ u32 mShownScore;
    /* 1498 */ u32 mShownRemovedCount;
    /* 149c */ s32 mPendingAmount;
    /* 14a0 */ u8 mInputDisabled;
    /* 14a1 */ u8 pad_14a1[3];
};

void func_0208ddd4(SubTextureObj *obj);
void func_0208de00(SubTextureObj *obj, s32 paletteCount);
void func_0208de18(SubTextureObj *obj, const char *path, s32 paletteCount);
void func_0208dea0(SubTextureObj *obj, const char *path, const char *entryName, s32 paletteCount);
void ClearCursorObjRestorePaletteOffset(CursorObjBase *cursor);
void func_0208df34(CursorObjBase *cursor, s32 paletteOffset);
void func_0208df3c(CursorObjBase *cursor, u8 holdsPress);
void func_0208df44(CursorObjBase *cursor, s32 targetOffsetX, s32 targetOffsetY, signed char paletteOffset,
                   signed char restorePaletteOffset, u8 holdsPress);
void func_0208df64(CursorObjBase *cursor, s32 shadowOffsetX, s32 shadowOffsetY, s32 animId);
void func_0208e020(CursorObjBase *a, s32 b);
void func_0208e040(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow);
void func_0208e074(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow);
void SetCursorObjPriority(CursorObjBase *cursor, u32 priority, s32 offsetShadowPriority);
void func_0208e140(CursorObjBase *p, s32 q, s32 r);
void SetCursorObjAnim(CursorObjBase *cursor, s32 animId);
CursorObjBase *func_0208e19c(CursorObjBase *a);
void func_0208e1d4(ZukanIcon *icon, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                   signed char returnFrameCount);
void func_0208e2a8(ZukanIcon *icon, u8 *desc, s32 paletteCount);
void SetZukanIconPriority(ZukanIcon *icon, u8 priority);
void func_0208e2fc(ZukanIcon *icon, s32 x, s32 y);
void func_0208e334(ZukanIcon *icon, s32 parked);
void SetZukanIconAnim(ZukanIcon *icon, s32 animId);
void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d);
void func_0208e458(CursorObjBase *cursor);
void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e);
void func_0208e6e0(UnkStruct_0208e818 *icon, s16 targetX, s16 targetY);

struct MenuCaptureColor {
    /* 00 */ s8 mFileIndex;
    /* 01 */ s8 mPaletteIndex;
};

struct ClearCheckerRow {
    /* 00 */ u32 mTitleTextId;
    /* 04 */ u32 mValueTextId;
    /* 08 */ u32 mValueMax;
    /* 0c */ u32 mStatId;
};

void PrintClearCheckerValue(MenuClearChecker *menu, int row, signed char lineIndex);
void PrintClearCheckerButtonLabel(MenuClearChecker *menu);
void PrintClearCheckerTitle(MenuClearChecker *menu);
void LoadClearCheckerBg(MenuClearChecker *menu);
void LoadClearCheckerIcons(MenuClearChecker *owner);

struct Unk02001af4 {
    Unk02001af4();
    ~Unk02001af4();

    /* 0x0 */ u8 mDisabled;
    /* 0x1 */ u8 mKeysDisabled;
    /* 0x2 */ u16 mTouchX;
    /* 0x4 */ u16 mTouchY;
    /* 0x6 */ u16 mHeldKeys;
    /* 0x8 */ u16 mPressedKeys;
    /* 0xa */ u16 mReleasedKeys;
    /* 0xc */ u16 mRepeatKeys;
    /* 0xe */ u8 pad_0e[0x2];
    /* 0x10 */ s32 mRepeatTimer;
    /* 0x14 */ Unk020346f0D mTouchPos;
};

struct InputMgr {
    InputMgr();
    ~InputMgr();

    /* 00 */ Unk02001af4 mUnk_00;
    /* 1c */ Unk02001af4 mInput;
    /* 38 */ Unk02001af4 mDirectInput;
    /* 54 */ Unk02001af4 mCaptureLineInput;
    /* 70 */ Unk02001af4 mPlayerTouchInputs[1];
    /* 8c */ Unk02001af4 mPlayerPadInputs[1];
    /* a8 */ s32 mRepeatDelayFrameCount;
    /* ac */ s32 mRepeatIntervalFrameCount;
    /* b0 */ u8 mUseDemoPen;
    /* b1 */ u8 mDemoPenPaused;
    /* b2 */ u16 mDemoPenInput[3];
    /* b8 */ DemoPenHandle *mDemoPenPlayer;
    /* bc */ DemoPenHandle *mDemoPenBlock;
};

class MenuClearChecker : public MenuPlayerSub, public BgHandle {
public:
    MenuClearChecker(const Unk020737c8D &params);
    virtual ~MenuClearChecker();
    virtual void vfunc_2();
    virtual void ReleaseBg();

    int IsClearCheckerCloseChosen(int touchX, int touchY);
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 27;
    }

    /* 4524 */ u32 mTitleTextPixels;
    /* 4528 */ u8 pad_4528[0x2fc];
    /* 4824 */ u32 mCloseTextPixels;
    /* 4828 */ u8 pad_4828[0xfc];
    /* 4924 */ u32 mRowTextPixels;
    /* 4928 */ u8 pad_4928[0x25fc];
    /* 6f24 */ TextPrinter mTextPrinter;
    /* 6f48 */ u8 mScreenMaps[0x1800];
    /* 8748 */ void *mRecord1BgFile;
    /* 874c */ void *mRecord2BgFile;
    /* 8750 */ Bg mRecord1Bg;
    /* 8778 */ Bg mRecord2Bg;
    /* 87a0 */ UnkStruct_0208e818 mTitleIcon;
    /* 95f8 */ UnkStruct_0208fbf8 mUnk_95f8;
    /* a2c0 */ void *mRecord2IconFile;
    /* a2c4 */ void *mRecord1IconFile;
    /* a2c8 */ WhitePaletteCursorObj *mCloseButton;
    /* a2cc */ WhitePaletteCursorObj *mRowObjs[4];
    /* a2dc */ ScrollBarCtrl mScrollBar;
    /* a310 */ u16 mScrollY;
    /* a312 */ u8 mState;
    /* a313 */ u8 mScrollState;
    /* a314 */ u8 mScroll;
    /* a315 */ u8 mRowsMoving;
};

extern InputMgr *gInputMgr;
int IsMainScreenFadeDone(void *fade);
int IsSubScreenFadeDone(void *fade);
void func_0208cc78(MenuBase *menu, int frames);
void operator delete(void *block);
void DeactivateBgHandle(BgHandle &handle);
void SetObjAnim(Obj *obj, int anim);

class MenuDictionary : public MenuBase, public BgHandle {
public:
    s32 UpdateDictionaryList(u16 touchX, u16 touchY);
    MenuDictionary(const Unk020737c8D &params);
    virtual ~MenuDictionary();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual s32 IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return 29;
    }
    virtual void vfunc_2();
    virtual void ReleaseBg();

    /* 0050 */ HSN::FgmHandle mDictionaryFgm;
    /* 0060 */ u32 mTextPixels[0x1100];
    /* 4460 */ TextPrinter mTextPrinter;
    /* 4484 */ u8 mTitleScreenMap[0x800];
    /* 4c84 */ u8 mViewScreenMap[0x1000];
    /* 5c84 */ u8 mZitenScreenMap[0x1000];
    /* 6c84 */ u8 mPictureScreenMap[0x800];
    /* 7484 */ void *mTitleBgFile;
    /* 7488 */ void *mListBgFile;
    /* 748c */ void *mEntryBgFile;
    /* 7490 */ void *mZitenBgFile;
    /* 7494 */ void *mPictureFile;
    /* 7498 */ Bg mTitleBg;
    /* 74c0 */ Bg mViewBg;
    /* 74e8 */ Bg mZitenBg;
    /* 7510 */ Bg mPictureBg;
    /* 7538 */ void *mListBgDesc;
    /* 753c */ void *mEntryBgDesc;
    /* 7540 */ void *mRowButtonFile;
    /* 7544 */ void *mRowMarkFile;
    /* 7548 */ void *mCloseButtonFile;
    /* 754c */ void *mArrowButtonFile;
    /* 7550 */ void *mUnk_7550;
    /* 7554 */ void *mUnk_7554;
    /* 7558 */ u8 *mRowButtonObjDesc;
    /* 755c */ u8 *mRowMarkObjDesc;
    /* 7560 */ u8 *mCloseButtonObjDesc;
    /* 7564 */ u8 *mArrowButtonObjDesc;
    /* 7568 */ s32 mUnk_7568;
    /* 756c */ s32 mUnk_756c;
    /* 7570 */ WhitePaletteCursorObj *mRowButtons[6];
    /* 7588 */ Obj *mRowMarkObjs[6];
    /* 75a0 */ WhitePaletteCursorObj *mCloseButton;
    /* 75a4 */ WhitePaletteCursorObj *mArrowButtons[2];
    /* 75ac */ Obj *mUnk_75ac;
    /* 75b0 */ Obj *mUnk_75b0;
    /* 75b4 */ DictionaryScrollBarCtrl mScrollBar;
    /* 75e8 */ void *mDictionaryCsvFile;
    /* 75ec */ DictionaryEntry *mEntries;
    /* 75f0 */ u8 mListEntries[0x50];
    /* 7640 */ u8 mEntryCount;
    /* 7641 */ u8 pad_7641[0x3];
    /* 7644 */ s32 mPickedRow;
    /* 7648 */ s16 mView;
    /* 764a */ u8 mState;
    /* 764b */ u8 mEntryIndex;
    /* 764c */ u8 mListIndex;
    /* 764d */ u8 mScroll;
    /* 764e */ u8 mRowsMoving;
};

void func_0207018c(MenuMgr *mgr, s32 parked);
s32 func_020701a0(MenuMgr *mgr);
s32 func_020701b8(MenuMgr *mgr);
void func_020707e8(MenuMgr *mgr);
void func_0208e938(UnkStruct_0208eebc *a, signed char b, s32 c, s32 d, signed char e, signed char f, signed char g);
s32 func_0208ea0c(UnkStruct_0208eebc *group);
u8 func_0208ea70(UnkStruct_0208eebc *a, s32 b, s32 c);
int func_0208f0e8(UnkStruct_0208fbf8 *icon);

typedef struct MenuMgr : public ModeFade {
    MenuMgr();
    virtual ~MenuMgr();

    /* 004 */ HSN::HeapExpBuf mUnk_004;
    /* 03c */ BgMgr mUnk_03c;
    /* 08c */ HSN::FgmHandle mFgm;
    /* 09c */ MenuBase *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ SubTextureObj *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ InfoHpGauge mUnk_0b4;
    /* 204 */ s32 mUnk_204;
    /* 208 */ MenuCompeTimer mUnk_208;
    /* 270 */ u32 mUnk_270[7];
    /* 28c */ u32 mUnk_28c[7];
    /* 2a8 */ u16 mUnk_2a8;
    /* 2aa */ u8 mUnk_2aa;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ Unk020737c8D mParams;
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mListKind;
    /* 2d8 */ s32 mListFilter;
    /* 2dc */ u8 mYesChosen;
    /* 2dd */ signed char mDictionaryScroll;
} MenuMgr;

class HeapReuseFreedScope {
public:
    HeapReuseFreedScope() {
        mHeap = gHeapMgr->mCurrentHeap;
        mReuseFreedOnExit = 1;
    }
    ~HeapReuseFreedScope() {
        mHeap->mReuseFreed = mReuseFreedOnExit;
    }

    /* 0x00 */ HSN::HeapExpBase *mHeap;
    /* 0x04 */ u8 mReuseFreedOnExit;
};

#define APPEND_TEXT_LIMIT 100
s32 AppendUnpaddedNumberAt(s32 pos, u16 *dest, s32 value, u8 addsTerminator);
s32 AppendTwoSpacePaddedNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator);
s32 AppendNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator);
s32 AppendMenuMessageAt(s32 pos, u16 *dest, u32 messageId, BOOL addsTerminator);
s32 AppendTextAt(s32 pos, u16 *dest, u16 *text, BOOL addsTerminator);
s16 ComputeNextTowardTarget(s32 current, s32 target, s32 framesRemaining);
