#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202ad04.h"
#include "main/code_0206facc.h"
#include "main/code_0201f8d4.h"

class CommuSetString {
public:
    class CommuCursor;
    class CommuCursorSub;
};

class CommuEggCtrl {
public:
    class CommuEgg;
};

class CommuMachineCtrl {
public:
    class CommuMachine;
};

class CommuCharCtrl {
public:
    class CommuChar;
};

class CommuSetString::CommuCursorSub : public Obj {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    CommuCursorSub(u8 *a);
    virtual ~CommuCursorSub();
};

#include "main/code_0206fd84.h"
#include "main/code_02007048.h"
#include "main/code_02048acc.h"
#include "main/code_0206a318.h"

struct ObjDescEntry;

class CommuSetString::CommuCursor : public Billboard {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    CommuCursor(ObjDescEntry *a);
    virtual ~CommuCursor();
    void Place(u8 a, s32 b, s32 c, s32 d, s8 e);
    void DrawWithAlpha();
    void Update(s32 a);

    /* 2b0 */ s16 mUnk_2b0;
    /* 2b2 */ s16 mUnk_2b2;
    /* 2b4 */ s16 mUnk_2b4;
    /* 2b6 */ s8 mUnk_2b6;
    /* 2b7 */ s8 mUnk_2b7;
    /* 2b8 */ u8 mUnk_2b8;
};

// Which link level the antenna shows.
#define COMMU_ANTENNA_BEACON 0
#define COMMU_ANTENNA_PEER 1
// sprite showing the wireless link level
class CommuAntennaObj : public Obj {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    CommuAntennaObj(u16 a) : Obj(a) {
        mKind = COMMU_ANTENNA_BEACON;
        mVisible = 0;
    }
    virtual ~CommuAntennaObj() {}
    void SetVisible(u8 a);
    virtual void UpdateObj();

    /* 4c */ u8 mKind;
    /* 4d */ u8 mVisible;
};

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = 0;
}
#define CHAR_STATE_STOP 0
#define CHAR_STATE_ENTER 1
#define CHAR_STATE_WANDER 2
#define CHAR_STATE_HURIMUKI 3
#define CHAR_STATE_KYOROKYORO 4
#define CHAR_STATE_MITSUKETA 5
#define CHAR_STATE_JUNBI 6
#define CHAR_STATE_BIRIBIRI 7
#define CHAR_STATE_YATTA 8
#define CHAR_STATE_ZANNEN 9
#define CHAR_STATE_LEAVE 10
#define CHAR_DESC_WALK 0
#define CHAR_DESC_RUN 1
#define CHAR_DESC_HURIMUKI 2
#define CHAR_DESC_KYOROKYORO 3
#define CHAR_DESC_MITSUKETA 4
#define CHAR_DESC_JUNBI 5
#define CHAR_DESC_BIRIBIRI 6
#define CHAR_DESC_YATTA 7
#define CHAR_DESC_ZANNEN 8

// a character of the delivery screen: it walks in, wanders and reacts
class CommuCharCtrl::CommuChar : public Billboard {
public:
    CommuChar(s32 a);
    virtual ~CommuChar();
    void SetMirrored(s32 a);
    void SetDesc(s8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    void DrawWithMaterial();
    void Update();
    BOOL IsTapped(s32 a, s32 b);
    void StartMove(s32 b, s32 c, s32 d);

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ ObjDescEntry *mUnk_2b4[9];
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ u8 mUnk_2e8;
    /* 2e9 */ u8 mUnk_2e9;
    /* 2ea */ u8 mUnk_2ea;
};

// one of the two machine sprites
class CommuMachineCtrl::CommuMachine : public Billboard {
public:
    CommuMachine(s32 a);
    virtual ~CommuMachine();
    void SetDescAndLevel(s32 a, s32 b);
    void StartMove(s32 a);
    void SetDesc(s8 a);
    void DrawWithMaterial();
    void Update();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ ObjDescEntry *mUnk_2b4[2];
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ u8 mUnk_2c4;
    /* 2c5 */ u8 mUnk_2c5;
};

class CommuScrollBarCtrl : public ScrollBarBase {
public:
    class CommuArrowObj : public ScrollBarBase::ArrowObj {
    public:
        static void operator delete(void *a) {
            ::operator delete(a);
        }
        CommuArrowObj(u16 a) : ArrowObj(a) {
            mUnk_70 = 0;
        }
        CommuArrowObj(CommuArrowObj &a) : ArrowObj(a) {
            mUnk_70 = a.mUnk_70;
        }
        virtual ~CommuArrowObj() {}
        virtual void UpdateObj();
        void ShowBriefly();

        /* 70 */ s32 mUnk_70;
    };

    CommuScrollBarCtrl(s32 a);
    ~CommuScrollBarCtrl();
    virtual void InitArrows();
    virtual void SetParked(s32 parked);
    virtual void UpdateParts(s32 input, s32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mFile;
    /* 20 */ CommuArrowObj *mArrowObjs[4];
};

#include "ov015/code_02108400.h"

struct WirelessGameParameter;

struct PeerPlayerInfo {
    /* 00 */ u16 mName[12];
    /* 18 */ u16 mIdText[12];
};

struct WirelessGameParameter {
    /* 0x00 */ WirelessTag mGameTag;
    /* 0x04 */ u16 *mSecondWords;
    /* 0x08 */ u16 *mFirstWords;
};

#include "main/code_0201f150.h"

void ReceiveBeaconEvent(u32 event);

struct TitleBodyIds {
    /* 00 */ u32 mTitleId;
    /* 04 */ u32 mBodyId;
};

#include "main/code_02096248.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"

#include "sound_archive_load.h"

static inline u32 GetCommuObjBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

struct SubBgFileNames {
    /* 00 */ const char *mSubBg0Name;
    /* 04 */ const char *mSubBg1Name;
};

class EffectMgr;

void ModeCommuVBlank();
void ShowObjAt(Obj *obj, s8 number, s32 x, s32 y);

#include "main/code_020b7ac8.h"

// the keyboard that types a password
class UnkStruct_021048b0 {
public:
    UnkStruct_021048b0(u8 a);
    ~UnkStruct_021048b0();
    void Draw();
    BOOL Update(u16 *a, s32 b, s32 c);
    void Reset();

    /* 00 */ HSN::FgmHandle mFgmHandle;
    /* 10 */ CommuSetString::CommuCursor *mKeyCursor;
    /* 14 */ CommuSetString::CommuCursorSub *mPosCursor;
    /* 18 */ CommuSetString::CommuCursorSub *mPosObj;
    /* 1c */ CommuSetString::CommuCursorSub *mTextObj;
    /* 20 */ void *mCursorFile;
    /* 24 */ void *mPasswordCursorFile;
    /* 28 */ s8 mMaxLength;
    /* 29 */ s8 mPos;
    /* 2a */ u8 mEnabled;
    /* 2b */ u8 mTextChanged;
    /* 2c */ s8 mUnk_2c;
};

class UnkStruct_02105784 {
public:
    UnkStruct_02105784();
    ~UnkStruct_02105784();
    void ResetPosition(s32 a);
    void SetAllScripts(s32 a);
    void SetState(s32 a, s32 b);
    void Draw();
    void Update();
    void SetAllStates(s32 b);

    /* 00 */ void *mFile;
    /* 04 */ ObjDescEntry *mDescs[2];
    /* 0c */ CommuEggCtrl::CommuEgg *mEggs[2];
    /* 14 */ u8 mStates[2];
    /* 16 */ u8 mPrevStates[2];
};

struct EggCommand {
    /* 00 */ u16 mCommand;
    /* 02 */ u16 mFrameCount;
    /* 04 */ s32 mFirstArg;
    /* 08 */ s32 mSecondArg;
};

// an egg that runs a table of scale, fade, turn, effect and sound commands
class CommuEggCtrl::CommuEgg : public Billboard {
public:
    CommuEgg(u8 a);
    virtual ~CommuEgg() {}
    void ExecScript();
    void SetScript(s32 a);
    void StartMove(s32 a);
    void SetDesc(ObjDescEntry *a);
    void Update();
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    void StartAngle(s32 a, s32 b);
    void StartScale(s32 a, s32 b, s32 c);
    void StartAlpha(s32 a, s32 b);
    void DrawWithAlpha();

    /* 2b0 */ EggCommand *mUnk_2b0;
    /* 2b4 */ EffectEmitter *mUnk_2b4;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ HSN::FgmHandle mUnk_2bc;
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ s32 mUnk_2ec;
    /* 2f0 */ s32 mUnk_2f0;
    /* 2f4 */ s32 mUnk_2f4;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ u16 mUnk_300;
    /* 302 */ s16 mUnk_302;
    /* 304 */ u8 mUnk_304;
    /* 305 */ u8 mUnk_305;
};

// one machine and its display board (hyouji)
class UnkStruct_02105e88 {
public:
    UnkStruct_02105e88();
    void SetMachineDesc(s32 a);
    void Lower(s32 a);
    void Draw();
    void Update();

    /* 000 */ CommuMachineCtrl::CommuMachine mHyouji;
    /* 2c8 */ CommuMachineCtrl::CommuMachine mMachine;
};

struct RandomState;

class UnkStruct_02106a30 {
public:
    UnkStruct_02106a30();
    ~UnkStruct_02106a30();
    void SetAllStates(s32 a);
    BOOL DoPathsCross(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    void SetState(s32 a, s32 b);
    void Draw();
    void Update(s32 a, s32 b);

    /* 00 */ RandomState *mRandom;
    /* 04 */ CommuCharCtrl::CommuChar *mCommuChars[2];
    /* 0c */ u8 mStates[2];
    /* 0e */ u8 mPrevStates[2];
};

#define COMMU_STATE_TOP_MENU 0
#define COMMU_STATE_DELIVERY_LIST 1
#define COMMU_STATE_BEACON_SEARCH 2
#define COMMU_STATE_BEACON_INFO 3
#define COMMU_STATE_DOWNLOAD 4
#define COMMU_STATE_CARTRIDGE_READ 5
#define COMMU_STATE_CARTRIDGE_GAUGE 6
#define COMMU_STATE_DELIVERY_SAVE 7
#define COMMU_STATE_WEAK_LINK 8
#define COMMU_STATE_ERROR 9
#define COMMU_STATE_SAVE_ERROR 10
#define COMMU_STATE_EGG_REPORT 11
#define COMMU_STATE_PEER_SEARCH 12
#define COMMU_STATE_PEER_LIST 13
#define COMMU_STATE_PEER_CONFIRM 14
#define COMMU_STATE_PEER_SEND 15
#define COMMU_STATE_PASSWORD_ENTRY 16
#define COMMU_STATE_PASSWORD_ACCEPT 17
#define COMMU_STATE_PASSWORD_SAVE 18
#define BEACON_STATUS_SEARCHING 1
#define BEACON_STATUS_FOUND 2
#define BEACON_STATUS_RECEIVED 3
#define BEACON_STATUS_DONE 4
#define BEACON_STATUS_FAILED 5
#define BEACON_STATUS_ENDED 6
#define SCROLL_STATE_OUT 1
#define SCROLL_STATE_IN 2
#define PROMPT_ANSWER_NONE -1
#define PROMPT_ANSWER_YES 0
#define PROMPT_ANSWER_NO 1
class ModeCommuInit : public Mode {
public:
    ModeCommuInit();
};

class ModeCommu;

#include "main/code_02014158.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02097f4c.h"
#include "main/code_02053f40.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02096af4.h"
#include "main/code_02098a3c.h"
#include "main/code_020697bc.h"

struct BgDesc;
class CursorObjBase;
class SubTextureObj;
class UnkStruct_0208e818;

class CommuAntennaObj;

// the wireless menu: gets deliveries by wireless or from the cartridge, trades player IDs for the egg and takes a
// password
class ModeCommu : public ModeCommuInit {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeCommu();
    virtual ~ModeCommu();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    void RequestSeq(s32 a, s32 b);
    void CopyDeliveryText(DeliveryMissionFile *a);
    s32 ParseDeliveryIndex(u8 *a);
    BOOL IsLeapYear(s32 a);
    s32 CountDaysInMonths(s32 a, s32 b, s32 c);
    void SetBeaconStatus(s32 a);
    void PlaceCharacterObj();
    BOOL UpdatePrompt();
    void ShowTextWindow(s32 a, s32 b, s32 c, s32 d, s32 e);
    void HideTextWindow();
    void SetSaveErrorState();
    void SetErrorState(u8 a);
    void SetState(u8 a);
    BOOL IsBackPressed(s32 a, s32 b);
    void PrintGuideText(u16 *a);
    void PrintMessageText(u16 *a);
    void PrintDayCountText();
    void PrintStartButtonText();
    void PrintConfirmButtonText(u32 a);
    void PrintListButtonText(u32 a, u16 *b);
    void PrintMenuButtonText(u32 a, u16 *b, s32 c);
    void PrintBackButtonText(u32 a);
    void ReleaseRnet9UpObj();
    void ReleaseDayCountObj();
    void ReleaseStartButton();
    void ReleaseConfirmButton();
    void ReleaseListButtons();
    void ReleaseMenuButtons();
    void InitListButtons();
    void LoadSubBg0And1(s32 a);
    void LoadMainBg1(const char *a, s16 b, s32 c);
    void SetupWireless();
    s32 CountDaysSinceStoredDate();
    void ShowCharacterObj(s32 b);
    void UpdateList(s32 b, s32 c, u16 **d);
    void SetupList(u32 b, u16 **c);
    void ReturnToTopMenu();
    FactoryBase *UpdatePasswordSaveState(s32 b, s32 c);
    FactoryBase *UpdatePasswordAcceptState(s32 b, s32 c);
    FactoryBase *UpdatePasswordEntryState(s32 b, s32 c);
    FactoryBase *UpdatePeerSendState(s32 b, s32 c);
    FactoryBase *UpdatePeerConfirmState(s32 b, s32 c);
    FactoryBase *UpdatePeerListState(s32 b, s32 c);
    FactoryBase *UpdatePeerSearchState(s32 b, s32 c);
    FactoryBase *UpdateEggReportState(s32 b, s32 c);
    FactoryBase *UpdateSaveErrorState(s32 b, s32 c);
    FactoryBase *UpdateErrorState(s32 b, s32 c);
    FactoryBase *UpdateWeakLinkState(s32 b, s32 c);
    FactoryBase *UpdateDeliverySaveState(s32 b, s32 c);
    FactoryBase *UpdateCartridgeGaugeState(s32 b, s32 c);
    FactoryBase *UpdateCartridgeReadState(s32 b, s32 c);
    FactoryBase *UpdateDownloadState(s32 b, s32 c);
    FactoryBase *UpdateBeaconInfoState(s32 b, s32 c);
    FactoryBase *UpdateBeaconSearchState(s32 b, s32 c);
    FactoryBase *UpdateDeliveryListState(s32 b, s32 c);
    FactoryBase *UpdateTopMenuState(s32 b, s32 c);
    void UpdateSubBlend();
    void UpdateSubScroll();
    void UpdateMainScroll();
    s32 GetTouchedListButton(s32 b, s32 c);
    s32 GetTouchedMenuButton(s32 b, s32 c);
    void PrintPasswordTitle();
    void PrintPeerSendText(s32 b);
    void PrintTitleAndBody(s32 b, s32 c);
    void PrintDeliveryDetail(s32 b);
    void PrintTitleText(u16 *b);
    void PrintPeerInfoText(s32 b);
    void PrintStatusText(u16 *b);
    void PrintPasswordText(u16 *b);
    void PrintYesNoText();
    void PlaceAntennaIcon();
    void PlaceRnet9UpObj();
    void PlaceDayCountObj();
    void PlaceStartButton();
    void PlaceConfirmButton(s32 b, s32 c);
    void InitRnet9UpObj();
    void InitDayCountObj();
    void InitStartButton();
    void InitConfirmButton(u32 b, s32 c, s32 d, u32 e);
    void InitEggMenuButtons();
    void InitMenuButtons();
    void InitIcons();
    void QueueSubBgPalettes(s32 b);
    void LoadSubBgPalettes();
    void LoadSubBg2And3();
    void LoadMainBg3(const char *b);
    void LoadMainBg2(u32 b);

    /* 0034 */ DataFileCache mDataFileCache;
    /* 003c */ BgMgr mBgMgr;
    /* 008c */ HSN::FgmHandle mFgmHandle;
    /* 009c */ HSN::FgmHandle mStateFgmHandle;
    /* 00ac */ ZSortCamera mBillboardCamera;
    /* 010c */ ZSortCamera mEffectCamera;
    /* 016c */ EffectCsvTables mEffectCsvTables;
    /* 0198 */ EffectColorAnimMgr mEffectColorAnimMgr;
    /* 01ac */ EffectSequenceMgr mEffectSequenceMgr;
    /* 0294 */ EffectSoundQueue mEffectSoundQueue;
    /* 02a0 */ PolygonEffectMgr mPolygonEffectMgr;
    /* 1228 */ PlayerData mPlayerData;
    /* 1238 */ u32 mTextBuffer[0x13e0];
    /* 61b8 */ TextPrinter mTextPrinter;
    /* 61dc */ FontHolder mFont;
    /* 61e0 */ MessageTextMgr mMessages;
    /* 6210 */ MessageWindowMgr mWindowMgr;
    /* 627c */ MessageWindow *mMessageWindow;
    /* 6280 */ u16 mPeerIdTexts[5][12];
    /* 62f8 */ u8 pad_62f8[0x108];
    /* 6400 */ u8 mMainBg1ScreenMap[0x1000];
    /* 7400 */ u8 mMainBg2ScreenMap[0x800];
    /* 7c00 */ u8 mMainBg3ScreenMap[0x400];
    /* 8000 */ u8 pad_8000[0x400];
    /* 8400 */ u8 mSubBg0ScreenMap[0x1000];
    /* 9400 */ u8 mSubBg1ScreenMap[0x1000];
    /* a400 */ u8 mSubBg2ScreenMap[0x800];
    /* ac00 */ u8 mSubBg3ScreenMap[0x800];
    /* b400 */ void *mMainBg1File;
    /* b404 */ void *mMainBg2File;
    /* b408 */ void *mMainBg3File;
    /* b40c */ void *mSubBg0File;
    /* b410 */ void *mSubBg1File;
    /* b414 */ void *mSubBg2File;
    /* b418 */ void *mSubBg3File;
    /* b41c */ Bg mMainBg1;
    /* b444 */ Bg mMainBg2;
    /* b46c */ Bg mMainBg3;
    /* b494 */ Bg mSubBg0;
    /* b4bc */ Bg mSubBg1;
    /* b4e4 */ Bg mSubBg2;
    /* b50c */ Bg mSubBg3;
    /* b534 */ BgDesc *mMainBg2Desc;
    /* b538 */ void *mSubBg0Palettes;
    /* b53c */ void *mSubBg1Palettes;
    /* b540 */ UnkStruct_0208eebc mPromptButtons;
    /* b5b0 */ UnkStruct_0208e818 *mHaishinIcon;
    /* b5b4 */ void *mRnetBase3File;
    /* b5b8 */ void *mRnetBase1File;
    /* b5bc */ void *mRnetBase2File;
    /* b5c0 */ void *mRnetBase4File;
    /* b5c4 */ void *mRnet6File;
    /* b5c8 */ void *mWirelessStrengthFile;
    /* b5cc */ void *mWirelessOnFile;
    /* b5d0 */ void *mRnet5File;
    /* b5d4 */ void *mRnet9UpFile;
    /* b5d8 */ CursorObjBase *mMenuButtons[3];
    /* b5e4 */ CursorObjBase *mListButtons[5];
    /* b5f8 */ CursorObjBase *mConfirmButton;
    /* b5fc */ CursorObjBase *mStartButton;
    /* b600 */ CursorObjBase *mBackButton;
    /* b604 */ Obj *mNewMarks[5];
    /* b618 */ CommuAntennaObj *mAntennaIcon;
    /* b61c */ CommuAntennaObj *mWeakLinkIcon;
    /* b620 */ Obj *mWirelessOnIcon;
    /* b624 */ Obj *mDayCountObj;
    /* b628 */ Obj *mRnet9UpObj;
    /* b62c */ SubTextureObj *mCharacterObj;
    /* b630 */ u8 *mRnetBase1Desc;
    /* b634 */ u8 *mRnetBase2Desc;
    /* b638 */ u8 *mRnetBase4Desc;
    /* b63c */ u8 *mRnet6Desc;
    /* b640 */ u8 *mRnet5Desc;
    /* b644 */ u8 *mRnet9UpDesc;
    /* b648 */ CommuScrollBarCtrl mScrollBar;
    /* b678 */ UnkStruct_02106a30 mCommuChars;
    /* b688 */ UnkStruct_02105e88 mMachines;
    /* bc18 */ UnkStruct_02105784 mEggs;
    /* bc30 */ RandomState *mRandom;
    /* bc34 */ UnkStruct_021048b0 *mPasswordKeys;
    /* bc38 */ u16 *mPassword;
    /* bc3c */ s32 mBeaconStatus;
    /* bc40 */ s32 mDownloadTimer;
    /* bc44 */ void *mBeaconWork;
    /* bc48 */ u8 *mDataBuffer;
    /* bc4c */ u32 mDataSize;
    /* bc50 */ u8 mCartridgeReadOk;
    /* bc51 */ u8 pad_bc51[0x3];
    /* bc54 */ void *mWirelessWork;
    /* bc58 */ PeerPlayerInfo *mReceiveBuffer;
    /* bc5c */ PeerPlayerInfo *mSendBuffer;
// ready peers when more than one, else 0; on the peer list, the picked row
    /* bc60 */ s32 mPeerCount;
    /* bc64 */ u8 mWirelessRunning;
    /* bc65 */ u8 pad_bc65;
    /* bc66 */ u16 mDeliveryText[101];
    /* bd30 */ u16 **mListNames;
    /* bd34 */ s32 mDeliveryIndices[8];
    /* bd54 */ u8 mHasCartridgeDelivery;
    /* bd55 */ u8 pad_bd55[0x3];
    /* bd58 */ u32 *mPeerIds;
    /* bd5c */ s32 mEntryIndex;
// counts down, except in the password accept state, which counts it up
    /* bd60 */ u16 mTimer;
    /* bd62 */ u16 mWeakLinkTimer;
    /* bd64 */ s16 mMainScrollY;
    /* bd66 */ s16 mSubScrollX;
    /* bd68 */ u8 mMainScrollState;
    /* bd69 */ u8 mSubScrollState;
    /* bd6a */ s8 mSubBlend;
    /* bd6b */ s8 mSubBlendEnd;
    /* bd6c */ u8 mState;
    /* bd6d */ u8 mPrevState;
    /* bd6e */ u8 mStep;
    /* bd6f */ u8 mPeerStep;
    /* bd70 */ s32 mGaugeLevel;
    /* bd74 */ s8 mErrorIndex;
    /* bd75 */ u8 pad_bd75[0x3];
    /* bd78 */ u32 mListCount;
    /* bd7c */ u8 mScroll;
    /* bd7d */ u8 mListMoving;
    /* bd7e */ u8 pad_bd7e[0x2];
    /* bd80 */ s32 mAnswer;
    /* bd84 */ s32 mSeqId;
    /* bd88 */ s32 mNextSeqId;
    /* bd8c */ s32 mSeqFadeFrameCount;
    /* bd90 */ s32 mDayCount;
    /* bd94 */ u8 mEggKind;
    /* bd95 */ u8 pad_bd95[0x3];
    /* bd98 */ GameData *mSaveCopy;
    /* bd9c */ s32 mSaveEntryIndex;
// never set, so the save wait does not run
    /* bda0 */ u8 mSaveRunning;
    /* bda1 */ u8 mHasAnyDelivery;
    /* bda2 */ u8 mPasswordUnlocked;
};
