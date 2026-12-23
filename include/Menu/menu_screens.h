#pragma once
#include "Sprite/obj.h"
#include "Memory/new_and_block_alloc.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Sprite/anim_channel_reset.h"
#include "Graphics/screen_fade.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Yakumono/yakumono_reactions.h"
#include "Message/message_text_mgr.h"
#include "Message/message_window.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Memory/two_end_heap_init.h"
#include "Sound/fgm_handle_class.h"
#include "Graphics/bg_queue_chars.h"
#include "Graphics/bg_list.h"
#include "Message/text_printer.h"
#include "Graphics/bg_chars_block.h"
#include "Sprite/obj_vram_queue.h"
#include "Graphics/call_queue.h"
#include "Effect/emitter_alloc.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_stop_by_serial.h"
#include "Graphics/bg_handle_construct.h"
#include "Effect/flying_effect.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sprite/obj_park.h"
#include "Memory/new_and_delete.h"
#include "Graphics/bg.h"
#include "Menu/hp_gauge.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Mode/game_main_loop.h"
#include "Memory/startup_memory_and_devices.h"

// A waza icon slot of the Yakumono menu that holds no kind.
#define MENU_WAZA_SLOT_EMPTY 50
// NoInKind of the yakumono whose menu picture is the haganeil species file.
#define YAKUMONO_NO_HAGANEIL 46
// Bits 24..27 of a clear checker statistic id: which getter reads it.
#define STAT_ID_GROUP_PLAY 0x01000000
#define STAT_ID_GROUP_NOP 0x02000000
struct MenuMgr;
struct YakumonoCsv;
struct MenuParams;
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
class MenuIconGroup;
class MenuIcon;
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
class MenuTitleIcon;
struct DemoPenHandle;
struct YakumonoRow;
struct FontHolder;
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
struct MenuIconSet;
struct ObjDescEntry;
class MenuMissionQuestBase;
class MenuMission;
struct FontTableRow;
struct MenuIconData;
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
struct MenuYakumonoWazaKinds;
class MenuYakumono;
class MenuPokemonNewEntry;
struct MapIconPosition;
class MenuPlayerNoMenu;
struct MenuCaptureColor;
struct ClearCheckerRow;
struct InputState;
struct InputMgr;
class HeapReuseFreedScope;

// Kinds of touch rectangle: edges from the object position, or screen positions.
#define TOUCH_AREA_AT_OBJ 1
#define TOUCH_AREA_ON_SCREEN 2

// A drawn object that can be touched inside a rectangle and shifts when pressed.
class TouchObj : public Obj {
public:
    TouchObj(u32 flags);
    TouchObj(TouchObj &source);
    TouchObj(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    virtual ~TouchObj() {}
    virtual void DrawObj() {
        if (IsObjParked(this) == FALSE) {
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
void SetTouchObjPressHold(TouchObj *touchObj, BOOL holdsPress);

void StartTouchObjPressEx(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                          signed char returnFrameCount, signed char paletteOffset, signed char restorePaletteOffset,
                          u8 holdsPress);

void StartTouchObjPress(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                        signed char returnFrameCount, signed char paletteOffset);
BOOL IsPointInTouchArea(TouchObj *touchObj, s32 x, s32 y);
void SetTouchObjArea(TouchObj *touchObj, u8 areaKind, s32 left, s32 top, s32 right, s32 bottom);
void SetTouchObjParked(TouchObj *touchObj, BOOL parked);
extern MenuMgr *gMenuMgr;

void SetMenuPicturePosition(MenuMgr *mgr, s32 x, s32 y);
void ReleaseMenuPicture(MenuMgr *mgr);
void ShowMenuYakumonoPicture(MenuMgr *mgr, s32 yakumonoPictureId, BOOL reload);
void ShowMenuDeoxysPicture(MenuMgr *mgr, s32 deoxysIndex);
void ShowMenuPokemonPictureEntry(MenuMgr *mgr, s32 pokemonPictureId, const char *entryName, BOOL reload);
void ShowMenuPokemonPicture(MenuMgr *mgr, s32 pokemonPictureId, BOOL reload);
void ClearMenuYesChosen(MenuMgr *mgr);
void AddMenuCaptureListEntry(MenuMgr *mgr, s32 speciesNo, s32 score);
void ClearMenuCaptureList(MenuMgr *mgr);
void DeleteMenuCompeTimer(MenuMgr *mgr);
void ShowMenuCompeTimer(MenuMgr *mgr, s32 showMode);
void ReleaseMenuHpGauge(MenuMgr *mgr);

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
void AddMenuHpGaugePartnerFraction(MenuMgr *mgr, s32 amount);
void SetMenuHpGaugePartnerMax(MenuMgr *mgr, s32 max);
void SetMenuHpGaugePartnerFraction(MenuMgr *mgr, s32 fraction);
void SetMenuHpGaugePartnerValue(MenuMgr *mgr, s32 value);
void IncrementMenuHpGaugeHp(MenuMgr *mgr);
void DecrementMenuHpGaugeHp(MenuMgr *mgr);
void SetMenuHpGaugeHpMax(MenuMgr *mgr, s32 hpMax);
void SetMenuHpGaugeHp(MenuMgr *mgr, s32 hitPoints);
void SetMenuHpGaugeHpNow(MenuMgr *mgr, s32 hitPoints, s32 hpMax);
BOOL IsMenuMgrChoiceOpen(MenuMgr *mgr);
BOOL IsPointOnMenu(MenuMgr *mgr, s32 x, s32 y);
BOOL IsDetailMenuOpen(MenuMgr *mgr);
BOOL IsNonDetailMenuOpen(MenuMgr *mgr);
void CloseMenuToMap(MenuMgr *mgr);
BOOL IsMenuClosable(MenuMgr *mgr);
void RequestRangerTestMenu(MenuMgr *mgr, s32 trialIndex);
void RequestDetailMenu(MenuMgr *mgr, s32 kind, s32 species, s32 noInKind, u8 detailsHidden);
void RequestDetailMenuIfAllowed(MenuMgr *mgr, s32 kind, s32 species, s32 noInKind, u8 detailsHidden);
void RequestMenuByKind(MenuMgr *mgr, s32 kind, s32 x, s32 y, u8 pokeIconOnly);
void RequestPlayerMenu(MenuMgr *mgr);
void RequestNoteTapMenu(MenuMgr *mgr, s32 mapId);
void RequestMapMenu(MenuMgr *mgr, s32 mapId);
void CreateMenu(MenuMgr *mgr, s32 menuId, const MenuParams &params);
void ChangeOpenMenu(MenuMgr *mgr, s32 menuId);

struct MenuParams {
    /* 00 */ s32 mMapId;
    /* 04 */ s16 mIconOriginX;
    /* 06 */ s16 mIconOriginY;
    /* 08 */ s16 mTitleIconX;
    /* 0a */ s16 mTitleIconY;
    /* 0c */ s32 mNoInKind;
    /* 10 */ s32 mSpecies;
    /* 14 */ s32 mCaptureSpeciesNo;
    /* 18 */ s32 mCaptureCharacterId;
    /* 1c */ u8 mTrialIndex;
    /* 1d */ signed char mReturnMenuId;
    /* 1e */ u8 mFadeInMainScreen;
    /* 1f */ u8 mFadeInSubScreen;
    /* 20 */ u8 mDetailsHidden;
    /* 21 */ u8 mPokeIconOnly;
    /* 22 */ u8 mCloseRequested;
    /* 23 */ u8 pad_23[0x1];
};

void RequestNextMenu(MenuMgr *mgr, s32 menuId);
void DrawMenuMgr(MenuMgr *mgr);
void UpdateMenuMgr(MenuMgr *mgr);
void SetDictionaryView(MenuDictionary *menu, s32 view);
s32 UpdateDictionaryEntry(MenuDictionary *menu, u16 x, u16 y);
void PrintDictionaryTitle(MenuDictionary *menu, u16 *text);
void PrintDictionaryRow(MenuDictionary *menu, s32 row, u16 *text);
void PrintDictionaryListText(MenuDictionary *menu, u16 *text);
s32 GetTouchedDictionaryRow(MenuDictionary *menu, u16 x, u16 y);
BOOL IsDictionaryCloseChosen(MenuDictionary *menu, u16 x, u16 y);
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

class TouchShadowObj : public Obj {
public:
    TouchShadowObj(TouchObj &touchObj) : Obj(touchObj) {
        mTouchObj = NULL;
        mOffsetX = 2;
        mOffsetY = 2;
        mTouchObj = &touchObj;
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

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 4c */ TouchObj *mTouchObj;
    /* 50 */ s16 mOffsetX;
    /* 52 */ s16 mOffsetY;
};

struct PokemonZukanEntry {
    /* 00 */ u16 mSpecies;
    /* 02 */ u16 mSpeciesNo;
    /* 04 */ u16 mHeight;
    /* 06 */ u16 mWeight;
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
void ChangeSelectedMember(MenuBase *menu, s32 moveKind);
s32 GetMenuPartyLimit();
s32 CountMenuPartyPokemon();

typedef struct WazaKindAnim {
    /* 00 */ s32 mWazaKind;
    /* 04 */ s16 mAnimId;
    /* 06 */ u8 pad_06[2];
} WazaKindAnim;

void ClearMenuParams(MenuParams *params);
void FadeOutMenuScreens(MenuBase *menu, BOOL fadeMain, BOOL fadeSub, s32 frames, BOOL skipsFadeOut);

class CursorObjBase : public TouchObj {
public:
    CursorObjBase(u32 flags);
    CursorObjBase(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags);
    CursorObjBase(CursorObjBase &source);
    virtual ~CursorObjBase();
    virtual void UpdateObj();

    /* 6c */ Obj *mFollowObj;
    /* 70 */ s16 mFollowOffsetX;
    /* 72 */ s16 mFollowOffsetY;
    /* 74 */ s16 mTargetX;
    /* 76 */ s16 mTargetY;
    /* 78 */ s16 mMoveSpeed;
    /* 7a */ u8 mDelayTimer;
    /* 7b */ u8 mMoving;
    /* 7c */ u8 mDelayed;
    /* 7d */ u8 pad_7d[0x3];
    /* 80 */ TouchShadowObj *mShadowObj;
};

void PlaceMenuCompeTimerObjs(MenuCompeTimer *timer);
void DeleteMenuCompeTimerObjs(MenuCompeTimer *timer);
void CreateMenuCompeTimerObjs(MenuCompeTimer *timer, s32 showMode);
void LoadMenuCompeTimer(MenuCompeTimer *timer);
void SetMenuCompeTimerDigits(MenuCompeTimer *timer, s32 frames);
void CreateZukanIconShadow(ZukanIcon *icon);

class ZukanIcon {
public:
    ZukanIcon() : mObj(1, 0, 0, 0x40, 0x1c, 0x800) {
        mObj.mShadowObj = NULL;
    }
    ZukanIcon(ZukanIcon &source) : mObj(source.mObj) {
        mObj.mShadowObj = NULL;
        CreateZukanIconShadow(this);
    }
    virtual ~ZukanIcon();

    /* 04 */ CursorObjBase mObj;
};

class SubTextureObj : public Obj {
public:
    SubTextureObj();
    virtual ~SubTextureObj() {
        FreeBlock(mFileBuffer);
    }
    virtual void AnimateObj();
    virtual void DrawObj() {
        Obj::DrawObj();
    }

    /* 4c */ void *mFileBuffer;
    /* 50 */ u8 *mLoadedDesc;
    /* 54 */ u8 mLoaded;
    /* 58 */ s32 mFileBufferSize;
};

void CreateDictionaryRowButtons(MenuDictionary *menu);
void LoadDictionaryIcons(MenuDictionary *menu);
void LoadDictionaryPicture(MenuDictionary *menu, s32 pictureIndex);
void SetupDictionaryEntryBg(MenuDictionary *menu);
void SetupDictionaryListBg(MenuDictionary *menu);
void LoadDictionaryBgs(MenuDictionary *menu);
void LoadDictionaryZitenBg(MenuDictionary *menu);
void LoadDictionaryData(MenuDictionary *menu);
void StartClearCheckerScroll(MenuClearChecker *menu, s32 scrollState);
void UpdateClearCheckerScroll(MenuClearChecker *menu);

// Inputs of a scroll bar: what GetInput returns
#define SCROLL_BAR_INPUT_KNOB 0
#define SCROLL_BAR_INPUT_ROW_UP 1
#define SCROLL_BAR_INPUT_ROW_DOWN 2
#define SCROLL_BAR_INPUT_PAGE_UP 3
#define SCROLL_BAR_INPUT_PAGE_DOWN 4
// What the file list input asks for
#define MENU_FILE_ACTION_UP_ARROW 0
#define MENU_FILE_ACTION_DOWN_ARROW 1
#define MENU_FILE_ACTION_TOUCH_ROW 2
#define MENU_FILE_ACTION_SCROLL_UP 3
#define MENU_FILE_ACTION_SCROLL_DOWN 4
#define MENU_FILE_ACTION_KEY_ROW 5
#define MENU_FILE_ACTION_PAGE_DOWN 6
#define MENU_FILE_ACTION_PAGE_UP 7
class ScrollBarBase {
public:
    class ArrowObj : public TouchObj {
    public:
        ArrowObj(u16 flags) : TouchObj(flags) {
            mRestAnimId = 0;
        }
        ArrowObj(ArrowObj &source) : TouchObj(source) {
            mRestAnimId = source.mRestAnimId;
        }
        virtual ~ArrowObj() {}
        virtual void UpdateObj();

        /* 6c */ s32 mRestAnimId;
    };

    ScrollBarBase(s32 pageRows) : mFgm() {
        mScrollMax = 0;
        mScroll = 0;
        mPageRows = pageRows;
        mDragDirection = 0;
        mKnobGrabbed = 0;
        mEnabled = 0;
        mArrowHeld = 0;
        mBarHeld = 0;
    }

    virtual void InitArrows() = 0;
    virtual void SetParked(BOOL parked) = 0;
    virtual void UpdateParts(s32 input, s32 touchY) = 0;
    virtual void RefreshKnob() = 0;
    virtual s32 GetInput(s32 touchX, s32 touchY) = 0;
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY) = 0;

    /* 04 */ HSN::FgmHandle mFgm;
    /* 14 */ signed char mScrollMax;
    /* 15 */ signed char mScroll;
    /* 16 */ u8 mPageRows;
    /* 17 */ u8 mDragDirection;
    /* 18 */ u8 mKnobGrabbed;
    /* 19 */ u8 mEnabled;
    /* 1a */ u8 mArrowHeld;
    /* 1b */ u8 mBarHeld;
};

class ScrollBarCtrl : public ScrollBarBase {
public:
    ScrollBarCtrl(s32 pageRows);
    ~ScrollBarCtrl();
    virtual void InitArrows();
    virtual void SetParked(BOOL parked);
    virtual void UpdateParts(s32 input, s32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mFile;
    /* 20 */ u8 *mStandObjDesc;
    /* 24 */ ArrowObj *mArrows[3];
    /* 30 */ s16 mX;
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
    virtual void SetParked(BOOL parked);
    virtual void UpdateParts(s32 input, s32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mFile;
    /* 20 */ u8 *mStandObjDesc;
    /* 24 */ ArrowObj *mArrows[3];
    /* 30 */ s16 mX;
};

void PressScrollArrow(ScrollBarBase::ArrowObj *arrow, s32 animId, s32 targetOffsetX, s32 targetOffsetY);
void SetScrollArrowRestAnim(ScrollBarBase::ArrowObj *arrow, s32 animId);
u8 ComputeScrollFromTouch(ScrollBarBase *scrollBar, u32 touchY, s32 top, s32 bottom);
BOOL MoveScrollBarUp(ScrollBarBase *scrollBar, s32 rows);
BOOL MoveScrollBarDown(ScrollBarBase *scrollBar, s32 rows);
void SetupScrollBar(ScrollBarBase *scrollBar, u8 scrollMax, u8 scroll);
void UpdateScrollBar(ScrollBarBase *scrollBar, s32 touchX, s32 touchY);

// Menu numbers, as menus are requested and report them; MENU_ID_EXIT leaves the menus
#define MENU_ID_MINI_MAP_FIRST 1
#define MENU_ID_MINI_MAP 2
#define MENU_ID_PLAYER 3
#define MENU_ID_PLAYER_NO_MENU 4
#define MENU_ID_NOTE 5
#define MENU_ID_NOTE_TAP 6
#define MENU_ID_MISSION 7
#define MENU_ID_FILE 10
#define MENU_ID_POKEMON_FROM_PLAYER 13
#define MENU_ID_POKEMON_TAP_PARTY 14
#define MENU_ID_POKEMON_FROM_MAP 15
#define MENU_ID_POKEMON_FROM_CAPTURE 16
#define MENU_ID_POKEMON_TAP 17
#define MENU_ID_POKEMON_NEW_ENTRY 18
#define MENU_ID_YAKUMONO 19
#define MENU_ID_CAPTURE 20
#define MENU_ID_SET_UP 21
#define MENU_ID_RANGER_TEST 22
#define MENU_ID_CAPTURE_COMPE 23
#define MENU_ID_RANGER_TEST_RANKING 24
#define MENU_ID_CAPTURE_COMPE_RANKING 25
#define MENU_ID_EXIT 26
#define MENU_ID_CLEAR_CHECKER 27
#define MENU_ID_CONTEST 28
#define MENU_ID_DICTIONARY 29
#define MENU_ID_FILE_SELECT 30
#define MENU_ID_NAMESELECT_FIRST 31
#define MENU_ID_NAMESELECT_INPUT 32
#define MENU_ID_NAMESELECT_CONFIRM 33
#define MENU_ID_NAMESELECT_FINISH 34
// kind values of RequestMenuByKind and RequestDetailMenu
#define MENU_KIND_PLAYER 1
#define MENU_KIND_PLAYER_NO_MENU 2
#define MENU_KIND_POKEMON_TAP_PARTY 3
#define MENU_KIND_POKEMON_TAP 4
#define MENU_KIND_YAKUMONO 5
#define MENU_KIND_POKEMON_NEW_ENTRY 6
#define MENU_KIND_YES_NO 7
#define MENU_KIND_CAPTURE 8
#define MENU_KIND_TUKAU 9
#define MENU_KIND_POKEMON_FROM_MAP 10
#define MENU_KIND_RANGER_TEST 11
#define MENU_KIND_CAPTURE_COMPE 12
#define MENU_KIND_RANGER_TEST_RANKING 13
#define MENU_KIND_CAPTURE_COMPE_RANKING 14
#define MENU_KIND_NOTE_TAP 15
#define MENU_KIND_CONTEST 16
#define MENU_KIND_TOWN_BUTTONS 17
// Icon kinds: rows of gMenuIconDataTable
#define MENU_ICON_KIND_MEMO 1
#define MENU_ICON_KIND_PROFILE 2
#define MENU_ICON_KIND_POKE2 3
#define MENU_ICON_KIND_CONFIG 4
#define MENU_ICON_KIND_SAVE 5
#define MENU_ICON_KIND_RETURN 6
#define MENU_ICON_KIND_MISSION 7
#define MENU_ICON_KIND_JITEN 8
#define MENU_ICON_KIND_PRIZE 9
#define MENU_ICON_KIND_BYE 13
#define MENU_ICON_KIND_YES 14
#define MENU_ICON_KIND_NO 15
#define MENU_ICON_KIND_ESCAPE 18
#define MENU_ICON_KIND_PEN 19
#define MENU_ICON_KIND_POKE 20
#define MENU_ICON_KIND_MODORU 21
#define MENU_ICON_KIND_ESCAPE2 22
#define MENU_ICON_KIND_PEN2 23
#define MENU_ICON_KIND_MODORU2 24
#define MENU_ICON_KIND_RANGERMARK 25
#define MENU_ICON_KIND_RANGERTEST 26
#define MENU_ICON_KIND_CAPTURECOMPE 27
#define MENU_ICON_KIND_RINGTOWN 28
#define MENU_ICON_KIND_FOLCITY 29
#define MENU_ICON_KIND_SAMALAND 30
#define MENU_ICON_KIND_WINTOWN 31
#define MENU_ICON_KIND_YAMERU 32
#define MENU_ICON_KIND_RETIRE 33
#define MENU_ICON_KIND_TUKAU 34
#define MENU_ICON_KIND_RNET_YES 35
#define MENU_ICON_KIND_RNET_NO 36
// mListKind values of the file menu
#define MENU_FILE_LIST_KIND_NONE 0
#define MENU_FILE_LIST_KIND_POKEMON 1
#define MENU_FILE_LIST_KIND_POKEMON_GROUP 2
#define MENU_FILE_LIST_KIND_POKEMON_TYPE 3
#define MENU_FILE_LIST_KIND_POKEMON_LINE_TYPE 6
#define MENU_FILE_LIST_KIND_POKEMON_WAZA 7
#define MENU_FILE_LIST_KIND_YAKUMONO 12
#define MENU_FILE_LIST_KIND_YAKUMONO_GROUP 13
#define MENU_FILE_LIST_KIND_YAKUMONO_WAZA 15
// mPage and mNextPage values of the file menu
#define MENU_FILE_PAGE_NONE 0
#define MENU_FILE_PAGE_POKEMON 1
#define MENU_FILE_PAGE_POKEMON_SEARCH 2
#define MENU_FILE_PAGE_POKEMON_GROUPS 3
#define MENU_FILE_PAGE_LINE_TYPE_SETS 4
#define MENU_FILE_PAGE_LINE_TYPES_FIRST 5
#define MENU_FILE_PAGE_LINE_TYPES_SECOND 6
#define MENU_FILE_PAGE_POKEMON_WAZA 7
#define MENU_FILE_PAGE_POKEMON_SORT 8
#define MENU_FILE_PAGE_YAKUMONO 11
#define MENU_FILE_PAGE_YAKUMONO_SEARCH 12
#define MENU_FILE_PAGE_YAKUMONO_GROUPS 13
#define MENU_FILE_PAGE_YAKUMONO_WAZA 14
class MenuTitleIcon {
public:
// State of a menu title icon
#define MENU_TITLE_ICON_STATE_OUT 0
#define MENU_TITLE_ICON_STATE_IN 2
#define MENU_TITLE_ICON_STATE_MOVE_IN 3
#define MENU_TITLE_ICON_STATE_MOVE_OUT 4

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MenuTitleIcon() : mObj(0x20) {
        mState = MENU_TITLE_ICON_STATE_OUT;
        mMoveTimer = 0;
        mDelayTimer = 0;
        mTargetX = 24;
        mTargetY = 19;
    }

    /* 000 */ u8 mFile[0xe00];
    /* e00 */ Obj mObj;
    /* e4c */ s32 mState;
    /* e50 */ u16 mMoveTimer;
    /* e52 */ u16 mDelayTimer;
    /* e54 */ s16 mTargetX;
    /* e56 */ s16 mTargetY;
};

void LoadMenuTitleIcon(MenuTitleIcon *icon, const char *path);
void UpdateMenuTitleIcon(MenuTitleIcon *icon);
BOOL IsAnyMenuIconOpen(MenuIconGroup *group);
BOOL IsAnyMenuIconUsed(MenuIconGroup *group);
s32 FindMenuIcon(MenuIconGroup *group, signed char kind);
s32 FindFreeMenuIcon(MenuIconGroup *group);

class MenuIconGroup {
public:
    MenuIconGroup(u16 objFlags, s32 iconCount);
    ~MenuIconGroup();

    /* 00 */ u16 mShadowPalette[0x10];
    /* 20 */ u16 mWhitePalette[0x10];
    /* 40 */ PaletteVramRef *mShadowPaletteRef;
    /* 44 */ PaletteVramRef *mWhitePaletteRef;
    /* 48 */ MenuIcon *mIcons[9];
    /* 6c */ s32 mOpenTimer;
};

void UpdateCapturePictureBob(MenuCapture *owner);
void LoadCaptureColorPalette(MenuCapture *owner, s32 lineType);
void LoadCaptureBgPalette(MenuCapture *owner, s32 lineType);
void PrintCaptureNames(MenuCapture *owner);
void ClearCaptureText(MenuCapture *owner);
void UpdateCapturePicture(MenuCapture *owner);
void ShowCapturePokemon(MenuCapture *owner, u16 pokemonId, u16 speciesNo, u8 animated);

class MenuCompeTimer {
public:
// State of the capture challenge timer: in place, sliding or out of view
#define MENU_COMPE_TIMER_STATE_IN 0
#define MENU_COMPE_TIMER_STATE_SLIDE_BACK 1
#define MENU_COMPE_TIMER_STATE_OUT 2
#define MENU_COMPE_TIMER_STATE_SLIDE_OUT 3

    MenuCompeTimer();
    virtual ~MenuCompeTimer();
    virtual void UpdateTimer();

    /* 04 */ HSN::HeapExpBuf mHeap;
    /* 3c */ void *mFile;
    /* 40 */ u8 *mStandObjDesc;
    /* 44 */ Obj *mDigitObjs[7];
    /* 60 */ signed char mShowMode;
    /* 61 */ u8 mState;
    /* 62 */ s16 mOffsetX;
    /* 64 */ s16 mOffsetY;
};

class MenuBase : public ModeFade {
public:
    MenuBase(const MenuParams &params) : mParams(params), mSkipsFadeOut(FALSE), mFadeFrameCount(0), mMemberIndex(0) {}
    virtual ~MenuBase() {}
    s32 LookupWazaKindAnim(s32 wazaKind);
    s32 AppendPokemonLimitCount(s32 pos, u16 *text);
    s32 CountMenuPartyExceptPartner();
    s32 GetMenuLimitExceptPartner();
    virtual s32 UpdateMenu() = 0;
    virtual void DrawMenu() = 0;
    virtual void StartMenuClose() = 0;
    virtual BOOL IsMenuCloseDone() = 0;
    virtual s32 GetMenuId() {
        return 0;
    }
    virtual s32 GetMenuExitChoice() {
        return 0;
    }
    virtual void WriteParams(MenuParams *params) {
        params->mMapId = mParams.mMapId;
        params->mIconOriginX = mParams.mIconOriginX;
        params->mIconOriginY = mParams.mIconOriginY;
        params->mTitleIconX = mParams.mTitleIconX;
        params->mTitleIconY = mParams.mTitleIconY;
        params->mNoInKind = mParams.mNoInKind;
        params->mSpecies = mParams.mSpecies;
        params->mCaptureSpeciesNo = mParams.mCaptureSpeciesNo;
        params->mCaptureCharacterId = mParams.mCaptureCharacterId;
        params->mTrialIndex = mParams.mTrialIndex;
        params->mReturnMenuId = mParams.mReturnMenuId;
        params->mFadeInMainScreen = mParams.mFadeInMainScreen;
        params->mFadeInSubScreen = mParams.mFadeInSubScreen;
        params->mDetailsHidden = mParams.mDetailsHidden;
        params->mPokeIconOnly = mParams.mPokeIconOnly;
        params->mCloseRequested = mParams.mCloseRequested;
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
    virtual void SetMenuIconKindParked(s32 iconKind, BOOL parked) {}
    virtual BOOL IsMenuChoiceOpen() {
        return FALSE;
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

    /* 04 */ HSN::FgmHandle mMenuFgm;
    /* 14 */ MenuParams mParams;
    /* 38 */ BOOL mSkipsFadeOut;
    /* 3c */ s32 mFadeFrameCount;
    /* 40 */ u16 mMemberIndex;
};

class MenuMiniMapFirst : public MenuBase {
public:
    MenuMiniMapFirst(const MenuParams &params);
    virtual ~MenuMiniMapFirst();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_MINI_MAP_FIRST;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual BOOL IsMenuChoiceOpen() {
        return IsAnyMenuIconUsed(&mMenuIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }

    /* 0042 */ u8 pad_0042[0x802];
    /* 0844 */ void *mFile;
    /* 0848 */ Bg mUnk_0848;
    /* 0870 */ MenuIconGroup mMenuIcons;
    /* 08e0 */ s32 mChoice;
    /* 08e4 */ u8 mCloseRequested;
};

class MenuMiniMapBase : public MenuBase {
public:
// State of the mini map menu
#define MENU_MINI_MAP_STATE_INPUT 0
#define MENU_MINI_MAP_STATE_TOWN_WAIT 1
#define MENU_MINI_MAP_STATE_TOWN_INPUT 2
#define MENU_MINI_MAP_STATE_PICKED 5

    MenuMiniMapBase(const MenuParams &params);
    virtual ~MenuMiniMapBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_MINI_MAP;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual BOOL IsMenuChoiceOpen() {
        return IsAnyMenuIconUsed(&mMenuIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void UpdateRadarAnim() = 0;
    virtual void NopMiniMapClose() = 0;
    virtual void PrintSummary() = 0;
    virtual s32 PrintList(BOOL forced) = 0;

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
    /* 592c */ MenuIconGroup mMenuIcons;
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
    MenuMiniMapNormal(const MenuParams &params);
    virtual ~MenuMiniMapNormal();
    virtual void UpdateRadarAnim();
    virtual void NopMiniMapClose() {}
    virtual void PrintSummary();
    virtual s32 PrintList(BOOL forced);
    void ReleaseRadarAnim();
    void StartRadarAnim(s32 row);

    /* 59b2 */ u8 pad_59b2[0x2];
    /* 59b4 */ void *mRadarIconFile;
    /* 59b8 */ Obj *mRadarIconObj;
    /* 59bc */ u8 mRadarAnimPlaying;
};

class MenuMiniMapCapture : public MenuMiniMapBase {
public:
    MenuMiniMapCapture(const MenuParams &params);
    virtual ~MenuMiniMapCapture();
    virtual void UpdateRadarAnim();
    virtual void NopMiniMapClose();
    virtual void PrintSummary();
    virtual s32 PrintList(BOOL forced);
};

s32 GetMiniMapFirstIconInput(MenuMiniMapFirst *menu, s32 x, s32 y);

class MenuPlayerSub : public MenuBase {
public:
    MenuPlayerSub(const MenuParams &params);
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
    /* 36bc */ MenuTitleIcon mTitleIcon;
    /* 4514 */ u8 mLoaded;
    /* 4515 */ u8 mCompleteShown;
};

s32 GetMiniMapIconInput(MenuMiniMapBase *menu, s32 x, s32 y);
void LoadMiniMapIcons(MenuMiniMapBase *owner);
void LoadMiniMapWazaIcons(MenuMiniMapBase *owner);
void UpdateMiniMap(MenuMiniMapBase *menu);

class MenuPlayer : public MenuPlayerSub {
public:
// State of the player menu
#define MENU_PLAYER_STATE_INIT 0
#define MENU_PLAYER_STATE_FADE_IN 3
#define MENU_PLAYER_STATE_INPUT 4
#define MENU_PLAYER_STATE_PRESS 5
#define MENU_PLAYER_STATE_CLOSE 6
#define MENU_PLAYER_STATE_SAVE_MESSAGE 7
#define MENU_PLAYER_STATE_SAVE_ASK 8
#define MENU_PLAYER_STATE_SAVE_ACCEPT 9
#define MENU_PLAYER_STATE_SAVING 10
#define MENU_PLAYER_STATE_SAVE_CANCEL 11
#define MENU_PLAYER_STATE_SAVE_DONE 12

    MenuPlayer(const MenuParams &params);
    virtual ~MenuPlayer();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_PLAYER;
    }

    /* 4516 */ u8 mToumeiScreenMap[0x802];
    /* 4d18 */ void *mToumeiFile;
    /* 4d1c */ Bg mToumeiBg;
    /* 4d44 */ SaveMessageTask *mSaveTask;
    /* 4d48 */ MessageWindow *mMessageWindow;
    /* 4d4c */ MenuIconGroup mMenuIcons;
    /* 4dbc */ u8 mState;
    /* 4dbd */ u8 mPickedIcon;
};

BOOL IsAnyMenuIconPressing(MenuIconGroup *group);

struct MenuIconSet {
    /* 00 */ u8 *mPositions;
    /* 04 */ u8 *mKinds;
    /* 08 */ u8 mCount;
    /* 09 */ u8 mPriority;
};

void OpenOtherTownMenuIcons(MenuIconGroup *group, s32 townStatIndex);
void SetupMenuIcons(MenuIconGroup *group, s32 setIndex, s16 originX, s16 originY, BOOL moveOut, s32 enabledKind);
void LoadMenuIconSlot(MenuIconGroup *group, s32 slot, s32 kind, u8 enabled, u8 priority);
void ShowMenuIcons(MenuIconGroup *group, s32 setIndex, s32 openTimer);
void OpenMenuIcons(MenuIconGroup *group, s32 setIndex, s16 originX, s16 originY, s32 openTimer, u8 enabledKind);
void SetMenuIconOrigin(MenuIcon *icon, s16 x, s16 y);
void SetMenuIconTarget(MenuIcon *icon, u16 x, u16 y);
BOOL UpdateMenuIconPress(MenuIcon *icon);
void SetMenuIconEnabled(MenuIcon *icon, BOOL enabled);
void PressMenuIcon(MenuIcon *icon, s32 pressOffset, signed char paletteRow, s32 pushFrameCount,
                   signed char returnFrameCount);
void SetMenuIconAttrBits(MenuIcon *icon, s32 attrBits);
void StartMenuIconScale(MenuIcon *icon, s32 scale, s32 targetScale, s32 scalePerFrame);
void SetMenuIconTimers(MenuIcon *icon, u16 moveTimer, u16 delayTimer);
void SetMenuIconKind(MenuIcon *icon, u8 kind);
void SetMenuIconShadowParked(MenuIcon *icon, BOOL parked);
void SetMenuIconCopyParked(MenuIcon *icon, s32 parked);
void SetMenuIconParked(MenuIcon *icon, s32 parked);
void SetMenuIconPosition(MenuIcon *icon, s32 x, s32 y);

class MenuIcon {
public:
// State of one menu icon button
#define MENU_ICON_STATE_FREE 0
#define MENU_ICON_STATE_OPENING 1
#define MENU_ICON_STATE_OPEN 2
#define MENU_ICON_STATE_FLY_UP 3
#define MENU_ICON_STATE_RETURN 4
#define MENU_ICON_STATE_RETURN_UNSCALED 5
#define MENU_ICON_STATE_RETURN_RELEASE 6
#define MENU_ICON_STATE_RELEASE_WAIT 7

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MenuIcon() : mObj(0) {
        mCopyObj = NULL;
        mShadowObj = NULL;
        mSetIndex = 0;
        mKind = 0;
        mState = MENU_ICON_STATE_FREE;
        mUnk_0ca4 = 0;
        mMoveTimer = 0;
        mDelayTimer = 0;
        mScale = 0;
        mTargetScale = 0;
        mScalePerFrame = 0;
        mOriginX = 0;
        mOriginY = 0;
        mTargetX = 0;
        mTargetY = 0;
        mCopyVisible = 0;
        mLoaded = 0;
        mObjFlags = 0;
    }
    MenuIcon(u16 flags) : mObj(flags) {
        mCopyObj = NULL;
        mShadowObj = NULL;
        mSetIndex = 0;
        mKind = 0;
        mState = MENU_ICON_STATE_FREE;
        mUnk_0ca4 = 0;
        mMoveTimer = 0;
        mDelayTimer = 0;
        mScale = 0;
        mTargetScale = 0;
        mScalePerFrame = 0;
        mOriginX = 0;
        mOriginY = 0;
        mTargetX = 0;
        mTargetY = 0;
        mCopyVisible = 0;
        mLoaded = 0;
        mObjFlags = flags;
    }
    ~MenuIcon();
    void ReleaseIcon();
    void LoadIcon(s32 kind, signed char paletteRow, BOOL hasShadow, u8 enabled, u8 priority);

    /* 000 */ ObjDescEntry *mStandObjDesc;
    /* 004 */ u8 mFile[0xc00];
    /* c04 */ u16 mDimPalette[16];
    /* c24 */ TouchObj mObj;
    /* c90 */ Obj *mCopyObj;
    /* c94 */ Obj *mShadowObj;
    /* c98 */ s32 mSetIndex;
    /* c9c */ u8 mKind;
    /* ca0 */ s32 mState;
    /* ca4 */ s32 mUnk_0ca4;
    /* ca8 */ u16 mMoveTimer;
    /* caa */ u16 mDelayTimer;
    /* cac */ s32 mScale;
    /* cb0 */ s32 mTargetScale;
    /* cb4 */ s32 mScalePerFrame;
    /* cb8 */ s16 mOriginX;
    /* cba */ s16 mOriginY;
    /* cbc */ s16 mTargetX;
    /* cbe */ s16 mTargetY;
    /* cc0 */ u8 mCopyVisible;
    /* cc1 */ u8 mLoaded;
    /* cc4 */ s32 mObjFlags;
};

class MenuPlayerNoMenu : public MenuPlayerSub {
public:
    MenuPlayerNoMenu(const MenuParams &params);
    virtual ~MenuPlayerNoMenu();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_PLAYER_NO_MENU;
    }

    /* 4516 */ u8 mToumeiScreenMap[0x802];
    /* 4d18 */ void *mToumeiFile;
    /* 4d1c */ Bg mToumeiBg;
    /* 4d44 */ u8 mStarted;
};

extern TrialData *gTrialData;

class MenuNoteBase : public MenuBase {
public:
    MenuNoteBase(const MenuParams &params);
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

struct MenuIconData {
    /* 00 */ const char *mFileName;
    /* 04 */ s32 mTouchLeft;
    /* 08 */ s32 mTouchTop;
    /* 0c */ s32 mTouchRight;
    /* 10 */ s32 mTouchBottom;
    /* 14 */ u8 mShadowAnimId;
    /* 15 */ u8 mCopyVisible;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 pad_17;
};

class MenuNote : public MenuNoteBase {
public:
// State of the note menu
#define MENU_NOTE_STATE_FADE_IN 0
#define MENU_NOTE_STATE_INPUT 2
#define MENU_NOTE_STATE_CLOSE 3

    MenuNote(const MenuParams &params);
    virtual ~MenuNote();
    virtual s32 UpdateMenu();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_NOTE;
    }

    /* 24e4 */ void *mToumeiFile;
    /* 24e8 */ Bg mToumeiBg;
    /* 2510 */ MenuIconGroup mMenuIcons;
    /* 2580 */ MenuTitleIcon mTitleIcon;
    /* 33d8 */ MenuIcon mUnk_33d8;
    /* 40a0 */ u8 pad_40a0;
    /* 40a1 */ u8 mPickedIcon;
    /* 40a2 */ u8 mState;
};

class MenuNoteTap : public MenuNoteBase {
public:
    MenuNoteTap(const MenuParams &params);
    virtual ~MenuNoteTap();
    virtual s32 UpdateMenu();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_NOTE_TAP;
    }

    /* 24e4 */ void *mUnk_24e4;
    /* 24e8 */ Bg mUnk_24e8;
    /* 2510 */ MenuTitleIcon mTitleIcon;
};

class MenuMissionQuestBase : public MenuBase {
public:
// Page scroll of the mission menus; RIGHT and LEFT are the way the page moves
#define MENU_MISSION_SCROLL_STATE_NONE 0
#define MENU_MISSION_SCROLL_STATE_OUT_RIGHT 1
#define MENU_MISSION_SCROLL_STATE_OUT_LEFT 2
#define MENU_MISSION_SCROLL_STATE_IN_RIGHT 3
#define MENU_MISSION_SCROLL_STATE_IN_LEFT 4

    MenuMissionQuestBase(const MenuParams &params);
    virtual ~MenuMissionQuestBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual s32 UpdateScreen() = 0;
    virtual void SetMissionId(s32 scrollDirection) = 0;
    virtual BOOL HasMission() = 0;
    virtual void PrintDetail();
    s32 GetMissionBaseIconInput(u16 x, u16 y);
    void SetMissionBaseObjsParked(BOOL parked);
    void UpdateClientPicturePosition();
    void LoadClientPicture();
    void UpdatePageScroll();
    void CopyDetailText(u16 *dest, const u16 *source);

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mTextPixels[0x820];
    /* 20c4 */ TextPrinter mTextPrinter;
    /* 20e8 */ u8 mScreenMap[0x1000];
    /* 30e8 */ u8 mBackScreenMap[0x800];
    /* 38e8 */ void *mBgFile;
    /* 38ec */ void *mBackBgFile;
    /* 38f0 */ Bg mBg;
    /* 3918 */ Bg mBackBg;
    /* 3940 */ MenuTitleIcon mTitleIcon;
    /* 4798 */ MenuIconGroup mMenuIcons;
    /* 4808 */ MenuIcon mUnk_4808;
    /* 54d0 */ s32 mMissionId;
    /* 54d4 */ BOOL mHasMission;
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
extern "C" void DC_FlushRange(const void *startAddr, u32 nBytes);

class MenuMission : public MenuMissionQuestBase {
public:
// State of the mission menu
#define MENU_MISSION_STATE_OPEN 0
#define MENU_MISSION_STATE_INPUT 2
#define MENU_MISSION_STATE_RESTART_PRESS 3
#define MENU_MISSION_STATE_RESTART_MESSAGE 4
#define MENU_MISSION_STATE_RESTART_ASK 5
#define MENU_MISSION_STATE_RESTART 6
#define MENU_MISSION_STATE_CLOSE 7

    MenuMission(const MenuParams &params);
    virtual ~MenuMission();
    virtual s32 GetMenuId() {
        return MENU_ID_NOTE;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual BOOL HasMission();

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
    MenuRangerTest(const MenuParams &params);
    virtual ~MenuRangerTest() {}
    virtual s32 GetMenuId() {
        return MENU_ID_RANGER_TEST;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual BOOL HasMission();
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
    MenuCaptureCompe(const MenuParams &params);
    virtual ~MenuCaptureCompe() {}
    virtual s32 GetMenuId() {
        return MENU_ID_CAPTURE_COMPE;
    }
    virtual s32 UpdateScreen();
    virtual void SetMissionId(s32 scrollDirection);
    virtual BOOL HasMission();
};

class MenuRankingBase : public MenuBase {
public:
    MenuRankingBase(const MenuParams &params)
        : MenuBase(params), mBgFile(0), mBackBgFile(0), mBg(0), mBackBg(0), mMenuIcons(0, 2), mUnk_4808(0), mChoice(-1),
          mTouchDisabled(0), mFirstDrawPending(1) {}
    virtual ~MenuRankingBase();
    s32 GetRankingIconInput(u16 x, u16 y);
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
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
    /* 3940 */ MenuTitleIcon mTitleIcon;
    /* 4798 */ MenuIconGroup mMenuIcons;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mChoice;
    /* 4810 */ u8 mTouchDisabled;
    /* 4811 */ u8 mFirstDrawPending;
    /* 4812 */ u8 pad_4812[2];
};

BOOL IsMenuPictureAnimDone(MenuMgr *mgr);

class MenuRangerTestRanking : public MenuRankingBase {
public:
    MenuRangerTestRanking(const MenuParams &params);
    virtual ~MenuRangerTestRanking() {}
    virtual s32 GetMenuId() {
        return MENU_ID_RANGER_TEST_RANKING;
    }
    virtual void NopRankingFirstUpdate();
};

class MenuCaptureCompeRanking : public MenuRankingBase {
public:
    MenuCaptureCompeRanking(const MenuParams &params);
    virtual ~MenuCaptureCompeRanking() {}
    virtual s32 GetMenuId() {
        return MENU_ID_CAPTURE_COMPE_RANKING;
    }
    virtual void NopRankingFirstUpdate();
};

class WhitePaletteCursorObj {
public:
    WhitePaletteCursorObj(u32 flags) : mCursorObj(flags) {
        mCursorObj.mShadowObj = NULL;
    }
    WhitePaletteCursorObj(CursorObjBase &source) : mCursorObj(source) {
        mCursorObj.mShadowObj = NULL;
    }
    ~WhitePaletteCursorObj();

    /* 00 */ CursorObjBase mCursorObj;
    /* 84 */ u16 mWhitePalette[16];
};

class MenuSetUpBase : public MenuPlayerSub {
public:
// State of the set-up menus
#define MENU_SET_UP_STATE_INIT 0
#define MENU_SET_UP_STATE_PRINT 3
#define MENU_SET_UP_STATE_INPUT 4

// Step of the set-up menus in the input state
#define MENU_SET_UP_INPUT_STEP_CHOOSE 0
#define MENU_SET_UP_INPUT_STEP_PRESS 1
#define MENU_SET_UP_INPUT_STEP_CLOSE 2

    MenuSetUpBase(const MenuParams &params);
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
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_SET_UP;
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
    MenuSetUp(const MenuParams &params);
    virtual ~MenuSetUp();
    void LoadSetUpBgs();
    virtual s32 UpdateScreen();
    virtual void SetupHandleBg();
    virtual void ReleaseBg();

    /* 7070 */ MenuIcon mUnk_7070;
};

class MenuSetUpSub : public MenuSetUpBase {
public:
    MenuSetUpSub(const MenuParams &params);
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
    MenuPokemonBase(const MenuParams &params);
    virtual ~MenuPokemonBase();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual BOOL IsMenuChoiceOpen() {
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
    /* 50d8 */ MenuIconGroup mMenuIcons;
    /* 5148 */ s32 mChoice;
    /* 514c */ ZukanList mZukanList;
    /* 5164 */ MenuTitleIcon mTitleIcon;
    /* 5fbc */ u8 mFirstDrawPending;
    /* 5fbd */ u8 mChoiceOpen;
};

class MenuPokemon : public MenuPokemonBase {
public:
// Profile page scroll of the Pokemon menu
#define MENU_POKEMON_SCROLL_STATE_NONE 0
#define MENU_POKEMON_SCROLL_STATE_HIDDEN 1
#define MENU_POKEMON_SCROLL_STATE_HIDE 2
#define MENU_POKEMON_SCROLL_STATE_OUT 3
#define MENU_POKEMON_SCROLL_STATE_IN 4

// State of the Pokemon menu
#define MENU_POKEMON_STATE_FADE_IN 0
#define MENU_POKEMON_STATE_INPUT 1
#define MENU_POKEMON_STATE_CLOSE 4

    MenuPokemon(const MenuParams &params, s32 menuId, s32 returnMenuId);
    virtual ~MenuPokemon();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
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
    /* 5ff0 */ MenuIconGroup mYesNoIcons;
    /* 6060 */ MenuIconGroup mActionIcons;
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
// State of the tapped Pokemon menu
#define MENU_POKEMON_TAP_STATE_IDLE 0
#define MENU_POKEMON_TAP_STATE_CHOOSE 1
#define MENU_POKEMON_TAP_STATE_CHOSEN 2
#define MENU_POKEMON_TAP_STATE_CLOSE 3

    MenuPokemonTap(const MenuParams &params, s32 menuId);
    virtual ~MenuPokemonTap();
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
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
void SetSetUpButtonPressed(MenuSetUpBase *menu, s32 button, BOOL pressed);

class MenuPokemonNewEntry : public MenuPokemonBase {
public:
    MenuPokemonNewEntry(const MenuParams &params);
    virtual ~MenuPokemonNewEntry();
    virtual s32 GetMenuId() {
        return MENU_ID_POKEMON_NEW_ENTRY;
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
    MenuYakumono(const MenuParams &params);
    virtual ~MenuYakumono();
    virtual s32 GetMenuId() {
        return MENU_ID_YAKUMONO;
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
// State of the file menu
#define MENU_FILE_STATE_INIT 0
#define MENU_FILE_STATE_RUN 4

// Page button animation of the file menu
#define MENU_FILE_PAGE_STATE_NONE 0
#define MENU_FILE_PAGE_STATE_SLIDE_IN 1
#define MENU_FILE_PAGE_STATE_SLIDE_IN_WAIT 3
#define MENU_FILE_PAGE_STATE_INPUT 4
#define MENU_FILE_PAGE_STATE_PRESS_WAIT 5
#define MENU_FILE_PAGE_STATE_GATHER 6
#define MENU_FILE_PAGE_STATE_SETUP_NEXT 7
#define MENU_FILE_PAGE_STATE_NEXT_WAIT 8
#define MENU_FILE_PAGE_STATE_FOURTH_SLIDE 9
#define MENU_FILE_PAGE_STATE_FOURTH_WAIT 10
#define MENU_FILE_PAGE_STATE_RETURN 11
#define MENU_FILE_PAGE_STATE_RETURN_WAIT 12
#define MENU_FILE_PAGE_STATE_SLIDE_SIDEWAYS 13
#define MENU_FILE_PAGE_STATE_SLIDE_OUT 14
#define MENU_FILE_PAGE_STATE_SLIDE_OUT_WAIT 15

// Slide of the file menu's detail screen
#define MENU_FILE_DETAIL_SLIDE_STATE_NONE 0
#define MENU_FILE_DETAIL_SLIDE_STATE_OUT 1
#define MENU_FILE_DETAIL_SLIDE_STATE_IN 2
#define MENU_FILE_DETAIL_SLIDE_STATE_SWAP 3
#define MENU_FILE_DETAIL_SLIDE_STATE_HIDE 4
#define MENU_FILE_DETAIL_SLIDE_STATE_HIDDEN 5

// Sideways slide of the file menu's list
#define MENU_FILE_LIST_SLIDE_STATE_NONE 0
#define MENU_FILE_LIST_SLIDE_STATE_OUT 1
#define MENU_FILE_LIST_SLIDE_STATE_IN 2

    void PrintFileYakumonoDetail(u16 entry);
    void PrintFilePokemonDetail(s32 entry);
    void ShowSelectedWazaIcons();
    void ShowSelectedPicture();
    void PlaceDetailObjs();
    void StartDetailSlide(u8 slideState);
    void UpdateDetailSlide();
    void PrintSelectedDetail();
    void LoadFileDetailBg();
    BOOL IsFileYakumonoReactionSeen(s32 entry);
    BOOL IsFileYakumonoSeen(s32 entry);
    BOOL IsFilePokemonCaptured(s32 entry);
    BOOL IsFilePokemonSeenOnly(s32 entry);
    void UpdateListSlide();
    void BuildListKind17(ZukanSortRow *sortRows);
    void BuildListKind16(ZukanSortRow *sortRows);
    void BuildYakumonoWazaList();
    void BuildYakumonoGroupList(ZukanSortRow *sortRows);
    void BuildYakumonoList();
    void BuildListKind10(ZukanSortRow *sortRows);
    void BuildPokemonWazaList();
    void BuildPokemonLineTypeList();
    void BuildPokemonTypeList();
    void BuildListKind9(ZukanSortRow *sortRows);
    void BuildListKind8(ZukanSortRow *sortRows);
    void BuildPokemonGroupList(ZukanSortRow *sortRows);
    void BuildPokemonList(ZukanSortRow *sortRows);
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
    MenuFile(const MenuParams &params);
    virtual ~MenuFile();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_PLAYER;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void SetupHandleBg();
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
    /* 7168 */ MenuTitleIcon mTitleIcon;
    /* 7fc0 */ MenuIcon *mUnk_7fc0;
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

struct MenuYakumonoWazaKinds {
    /* 00 */ u8 mWazaKinds[4];
};

s32 GetPokemonTapIconInput(MenuPokemonTap *menu, s32 x, s32 y);

class CaptureWinObj {
public:
// State of a capture window
#define CAPTURE_WIN_STATE_IDLE 0
#define CAPTURE_WIN_STATE_OPEN_WAIT 1
#define CAPTURE_WIN_STATE_SLIDE_IN 2
#define CAPTURE_WIN_STATE_OPEN_ANIM 3
#define CAPTURE_WIN_STATE_SHOWN 4
#define CAPTURE_WIN_STATE_CLOSE 5
#define CAPTURE_WIN_STATE_CLOSE_ANIM 6
#define CAPTURE_WIN_STATE_SLIDE_OUT 7

    CaptureWinObj();
    CaptureWinObj(s16 x, s16 y);
    virtual ~CaptureWinObj();
    virtual void ShowContents() {}
    virtual void HideContents() {}
    virtual void UpdateContents() {}

    void SetStateAndTarget(s32 state, s32 targetX, s32 targetY);
    void LoadWindow(const char *fileName);
    void OpenWindowNow(s32 x, s32 y);
    void OpenWindow(s32 x, s32 y, s32 delayTimer, u8 animated);
    void UpdateWindow();

    /* 04 */ Obj *mWindowObj;
    /* 08 */ void *mFile;
    /* 0c */ s16 mState;
    /* 0e */ s16 mX;
    /* 10 */ s16 mY;
    /* 12 */ s16 mTargetX;
    /* 14 */ s16 mTargetY;
    /* 16 */ s16 mOffsetX;
    /* 18 */ s16 mOffsetY;
    /* 1a */ s8 mDelayTimer;
};

class CaptureNameWinObj : public CaptureWinObj {
public:
    CaptureNameWinObj(s16 x, s16 y);
    virtual ~CaptureNameWinObj();
    virtual void ShowContents();
    virtual void HideContents();
    virtual void UpdateContents();

    void LoadNameWindow();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mPaletteFile;
    /* 20 */ u8 **mPalettes;
    /* 24 */ s16 mFlashFrames;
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

    void SetShownTime(u32 shownTime);
    void PlaceTimeDigits();
    void OpenTimeWindowForKind(s32 x, s32 y, s32 delayTimer, u32 lineType, u8 animated);
    void LoadTimeWindow();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mFile;
    /* 20 */ Obj *mDigitObjs[5];
    /* 34 */ u32 mShownTime;
};

class CaptureExpWinObj : public CaptureWinObj {
public:
    CaptureExpWinObj(s16 x, s16 y);
    virtual ~CaptureExpWinObj();
    virtual void ShowContents();
    virtual void HideContents();
    virtual void UpdateContents();

    void OpenExpWindowForKind(s32 x, s32 y, s32 delayTimer, s32 lineType, u8 animated);
    void LoadExpWindow();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mIconFile;
    /* 20 */ Obj *mIconObj;
    /* 24 */ void *mPaletteFile;
    /* 28 */ u8 **mPalettes;
    /* 2c */ s16 mFlashFrames;
};

u8 GetPlayerIconInput(MenuPlayer *menu, s32 x, s32 y);
void OpenPlayerMenuIcons(MenuPlayer *menu);

struct MapIconPosition {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
};

class MenuCapture : public MenuBase {
public:
// State of the capture menu
#define MENU_CAPTURE_STATE_INIT 0
#define MENU_CAPTURE_STATE_INPUT 1
#define MENU_CAPTURE_STATE_CLOSE 2

// State of the Pokemon picture in the capture menu
#define MENU_CAPTURE_PICTURE_STATE_NONE 0
#define MENU_CAPTURE_PICTURE_STATE_ENTER 1
#define MENU_CAPTURE_PICTURE_STATE_HOP 2
#define MENU_CAPTURE_PICTURE_STATE_TO_STAND 3
#define MENU_CAPTURE_PICTURE_STATE_SHOWN 4
#define MENU_CAPTURE_PICTURE_STATE_LEAVE 5
#define MENU_CAPTURE_PICTURE_STATE_TO_WALK 6

    MenuCapture(const MenuParams &params);
    virtual ~MenuCapture();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_CAPTURE;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual void SlideInMenuIcon(s32 iconKind);
    virtual void SlideOutMenuIcon(s32 iconKind);
    virtual void SlideOutMenuEscapeIcons();
    virtual void ShowMenuEscapeIcons();
    virtual void SetMenuShownTime(s32 shownTime);
    virtual void SetMenuIconKindParked(s32 iconKind, BOOL parked);
    virtual BOOL IsMenuChoiceOpen() {
        return IsAnyMenuIconUsed(&mYesNoIcons);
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
    /* 3cca */ u16 mShownSpeciesNo;
    /* 3ccc */ u16 mPendingSpeciesNo;
    /* 3cce */ u16 mShownPokemonId;
    /* 3cd0 */ u16 mPendingPokemonId;
    /* 3cd2 */ u16 mPictureBobY;
    /* 3cd4 */ u16 mBobFrames;
    /* 3cd6 */ u16 mBobbingUp;
    /* 3cd8 */ MenuIconGroup mMenuIcons;
    /* 3d48 */ MenuIconGroup mYesNoIcons;
    /* 3db8 */ s32 mChoice;
    /* 3dbc */ s32 mPickedIcon;
    /* 3dc0 */ s32 mNextMenuId;
    /* 3dc4 */ u8 mState;
    /* 3dc5 */ u8 mWindowOffsetSet;
    /* 3dc6 */ u8 pad_3dc6[2];
};

class MenuContest : public MenuBase {
public:
    MenuContest(const MenuParams &params);
    virtual ~MenuContest();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_CONTEST;
    }
    virtual s32 GetMenuPick(s32 x, s32 y);
    virtual void OpenMenuIconSet(s32 setIndex);
    virtual void CloseMenuIconSet(s32 setIndex);
    virtual void SlideInMenuIcon(s32 iconKind);
    virtual void SlideOutMenuIcon(s32 iconKind);
    virtual void SlideOutMenuEscapeIcons();
    virtual void ShowMenuEscapeIcons() {}
    virtual BOOL IsMenuChoiceOpen() {
        return IsAnyMenuIconUsed(&mYesNoIcons);
    }
    virtual s32 GetMenuChoice() {
        return mChoice;
    }
    virtual void AddMenuContestAmount(s32 amount);

    void UpdateContestRemovedDisplay();
    void UpdateContestScoreDisplay();
    void UpdateContestTimeDisplay();
    u32 *GetLabelPixels() {
        return mLabelPixels;
    }

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mLabelPixels[0x2b0];
    /* 0b04 */ TextPrinter mTextPrinter;
    /* 0b28 */ u32 mScreenMap;
    /* 0b2c */ u8 pad_0b2c[0x7fc];
    /* 1328 */ void *mBgFile;
    /* 132c */ Bg mBg;
    /* 1354 */ MenuIconGroup mMenuIcons;
    /* 13c4 */ MenuIconGroup mYesNoIcons;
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

void ReleaseSubTextureObj(SubTextureObj *obj);
void SetSubTextureObjDesc(SubTextureObj *obj, s32 paletteCount);
void LoadSubTextureObj(SubTextureObj *obj, const char *path, s32 paletteCount);
void LoadSubTextureObjEntry(SubTextureObj *obj, const char *path, const char *entryName, s32 paletteCount);
void ClearCursorObjRestorePaletteOffset(CursorObjBase *cursor);
void SetCursorObjPaletteOffset(CursorObjBase *cursor, s32 paletteOffset);
void SetCursorObjPressHold(CursorObjBase *cursor, BOOL holdsPress);
void PressCursorObj(CursorObjBase *cursor, s32 targetOffsetX, s32 targetOffsetY, signed char paletteOffset,
                    signed char restorePaletteOffset, u8 holdsPress);
void CreateCursorObjShadow(CursorObjBase *cursor, s32 shadowOffsetX, s32 shadowOffsetY, s32 animId);
void SetCursorObjParked(CursorObjBase *cursor, s32 parked);
void InitCursorObj(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow);
void InitCursorObjWithWhitePalette(WhitePaletteCursorObj *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY,
                                   s32 paletteCount, u8 upload, u8 hasShadow);
void SetCursorObjPriority(CursorObjBase *cursor, u32 priority, BOOL offsetShadowPriority);
void SetCursorObjPosition(CursorObjBase *cursor, s32 x, s32 y);
void SetCursorObjAnim(CursorObjBase *cursor, s32 animId);
void PressZukanIcon(ZukanIcon *icon, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                    signed char returnFrameCount);
void InitZukanIcon(ZukanIcon *icon, u8 *desc, s32 paletteCount);
void SetZukanIconPriority(ZukanIcon *icon, u8 priority);
void SetZukanIconPosition(ZukanIcon *icon, s32 x, s32 y);
void SetZukanIconParked(ZukanIcon *icon, s32 parked);
void SetZukanIconAnim(ZukanIcon *icon, s32 animId);
void SetCursorObjFollowObj(CursorObjBase *cursor, Obj *followObj, s32 offsetX, s32 offsetY);
void StopCursorObjMove(CursorObjBase *cursor);
void StartCursorObjMove(CursorObjBase *cursor, s16 x, s16 y, u8 delayTimer, s16 moveSpeed);
void SetMenuTitleIconTarget(MenuTitleIcon *icon, s16 targetX, s16 targetY);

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

void PrintClearCheckerValue(MenuClearChecker *menu, s32 row, signed char lineIndex);
void PrintClearCheckerButtonLabel(MenuClearChecker *menu);
void PrintClearCheckerTitle(MenuClearChecker *menu);
void LoadClearCheckerBg(MenuClearChecker *menu);
void LoadClearCheckerIcons(MenuClearChecker *owner);

struct InputState {
    InputState();
    ~InputState();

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
    /* 0x14 */ ScreenPoint mTouchPos;
};

struct InputMgr {
    InputMgr();
    ~InputMgr();

    /* 00 */ InputState mUnk_00;
    /* 1c */ InputState mInput;
    /* 38 */ InputState mDirectInput;
    /* 54 */ InputState mCaptureLineInput;
    /* 70 */ InputState mPlayerTouchInputs[1];
    /* 8c */ InputState mPlayerPadInputs[1];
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
// State of the clear checker menu
#define MENU_CLEAR_CHECKER_STATE_INIT 0
#define MENU_CLEAR_CHECKER_STATE_INPUT 2
#define MENU_CLEAR_CHECKER_STATE_PRESS 3
#define MENU_CLEAR_CHECKER_STATE_CLOSE 4

// Row scroll of the clear checker menu
#define MENU_CLEAR_CHECKER_SCROLL_STATE_NONE 0
#define MENU_CLEAR_CHECKER_SCROLL_STATE_PREV 1
#define MENU_CLEAR_CHECKER_SCROLL_STATE_NEXT 2

    MenuClearChecker(const MenuParams &params);
    virtual ~MenuClearChecker();
    virtual void SetupHandleBg();
    virtual void ReleaseBg();

    BOOL IsClearCheckerCloseChosen(s32 touchX, s32 touchY);
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_CLEAR_CHECKER;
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
    /* 87a0 */ MenuTitleIcon mTitleIcon;
    /* 95f8 */ MenuIcon mUnk_95f8;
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
void FadeInMenuScreens(MenuBase *menu, s32 frames);
void operator delete(void *block);
void DeactivateBgHandle(BgHandle &handle);
void SetObjAnim(Obj *obj, s32 anim);

class MenuDictionary : public MenuBase, public BgHandle {
public:
// State of the dictionary menu, in its list and in an entry
#define MENU_DICTIONARY_STATE_INIT 0
#define MENU_DICTIONARY_STATE_FADE_IN 1
#define MENU_DICTIONARY_STATE_INPUT 2
#define MENU_DICTIONARY_STATE_PRESS 3
#define MENU_DICTIONARY_STATE_FADE_OUT 4
#define MENU_DICTIONARY_STATE_CLOSE_PRESS 5
#define MENU_DICTIONARY_STATE_CLOSE 6

    s32 UpdateDictionaryList(u16 touchX, u16 touchY);
    MenuDictionary(const MenuParams &params);
    virtual ~MenuDictionary();
    virtual s32 UpdateMenu();
    virtual void DrawMenu() {}
    virtual void StartMenuClose();
    virtual BOOL IsMenuCloseDone();
    virtual s32 GetMenuId() {
        return MENU_ID_DICTIONARY;
    }
    virtual void SetupHandleBg();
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
    /* 7538 */ BgDesc *mListBgDesc;
    /* 753c */ BgDesc *mEntryBgDesc;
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

void SetMenuPictureParked(MenuMgr *mgr, BOOL parked);
s32 GetMenuPictureY(MenuMgr *mgr);
s32 GetMenuPictureX(MenuMgr *mgr);
void ShowMenuHpGauge(MenuMgr *mgr);
void CloseMenuIcons(MenuIconGroup *group, signed char kind, s32 chosenState, s32 otherState, signed char pressOffset,
                    signed char pressFrames, signed char returnFrames);
s32 UpdateMenuIcons(MenuIconGroup *group);
u8 GetTouchedMenuIcon(MenuIconGroup *group, s32 x, s32 y);
BOOL UpdateMenuIcon(MenuIcon *icon);

typedef struct MenuMgr : public ModeFade {
    MenuMgr();
    virtual ~MenuMgr();

    /* 004 */ HSN::HeapExpBuf mHeap;
    /* 03c */ BgMgr mBgMgr;
    /* 08c */ HSN::FgmHandle mFgm;
    /* 09c */ MenuBase *mMenu;
    /* 0a0 */ u32 mMenuId;
    /* 0a4 */ s32 mNextMenuId;
    /* 0a8 */ SubTextureObj *mPicture;
    /* 0ac */ s32 mPokemonPictureId;
    /* 0b0 */ s32 mYakumonoPictureId;
    /* 0b4 */ InfoHpGauge mHpGauge;
    /* 204 */ s32 mHp;
    /* 208 */ MenuCompeTimer mCompeTimer;
    /* 270 */ u32 mCapturedSpeciesNos[7];
    /* 28c */ u32 mCapturedScores[7];
    /* 2a8 */ u16 mCapturedCount;
    /* 2aa */ u8 mCapturedChanged;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ MenuParams mParams;
    /* 2d0 */ u8 mMenuRequested;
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
