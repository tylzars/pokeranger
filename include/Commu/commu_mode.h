#pragma once

#include "types.h"
#include "Sprite/obj.h"
#include "Graphics/bg.h"
#include "Effect/flying_effect.h"
#include "Graphics/screen_fade.h"
#include "Sound/fgm_handle.h"

// the keyboard that types a password
class CommuSetString {
public:
    class CommuCursor;
    class CommuCursorSub;

    CommuSetString(u8 maxLength);
    ~CommuSetString();
    void Draw();
    BOOL Update(u16 *text, s32 scrollY, s32 scrollX);
    void Reset();

    /* 00 */ HSN::FgmHandle mFgmHandle;
    /* 10 */ CommuCursor *mKeyCursor;
    /* 14 */ CommuCursorSub *mPosCursor;
    /* 18 */ CommuCursorSub *mPosObj;
    /* 1c */ CommuCursorSub *mTextObj;
    /* 20 */ void *mCursorFile;
    /* 24 */ void *mPasswordCursorFile;
    /* 28 */ s8 mMaxLength;
    /* 29 */ s8 mPos;
    /* 2a */ u8 mEnabled;
    /* 2b */ u8 mTextChanged;
    /* 2c */ s8 mUnk_2c;
};

class CommuSetString::CommuCursorSub : public Obj {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    CommuCursorSub(u8 *desc);
    virtual ~CommuCursorSub();
};

#include "Menu/menu_screens.h"
#include "Sprite/billboard.h"
#include "Math/random.h"
#include "Effect/polygon_effect.h"
#include "Effect/effect_color_anim.h"
#include "Effect/effect_sound_queue.h"
#include "Effect/effect_sequence.h"
#include "Effect/effect_emitter.h"

class CommuSetString::CommuCursor : public Billboard {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    CommuCursor(ObjDescEntry *desc);
    virtual ~CommuCursor();
    void Place(u8 animId, s32 x, s32 y, s32 z, s8 frames);
    void DrawWithAlpha();
    void Update(s32 scrollY);

    /* 2b0 */ s16 mX;
    /* 2b2 */ s16 mY;
    /* 2b4 */ s16 mZ;
    /* 2b6 */ s8 mAnimId;
    /* 2b7 */ s8 mTimer;
    /* 2b8 */ u8 mAlpha;
};

// Which link level the antenna shows.
#define COMMU_ANTENNA_BEACON 0
#define COMMU_ANTENNA_PEER 1
// sprite showing the wireless link level
class CommuAntennaObj : public Obj {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    CommuAntennaObj(u16 flags) : Obj(flags) {
        mKind = COMMU_ANTENNA_BEACON;
        mVisible = 0;
    }
    virtual ~CommuAntennaObj() {}
    void SetVisible(BOOL visible);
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

class CommuCharCtrl {
public:
    class CommuChar;

    CommuCharCtrl();
    ~CommuCharCtrl();
    void SetAllStates(s32 state);
    BOOL DoPathsCross(s32 fromX, s32 fromY, s32 toX, s32 toY, s32 otherFromX, s32 otherFromY, s32 otherToX,
                      s32 otherToY);
    void SetState(s32 state, s32 index);
    void Draw();
    void Update(s32 touchX, s32 touchY);

    /* 00 */ RandomState *mRandom;
    /* 04 */ CommuChar *mCommuChars[2];
    /* 0c */ u8 mStates[2];
    /* 0e */ u8 mPrevStates[2];
};

// a character of the delivery screen: it walks in, wanders and reacts
class CommuCharCtrl::CommuChar : public Billboard {
public:
    CommuChar(s32 charIndex);
    virtual ~CommuChar();
    void SetMirrored(s32 mirrored);
    void SetDesc(s8 descIndex);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    void DrawWithMaterial();
    void Update();
    BOOL IsTapped(s32 touchX, s32 touchY);
    void StartMove(s32 endX, s32 endY, s32 speed);

    /* 2b0 */ void *mFile;
    /* 2b4 */ ObjDescEntry *mDescs[9];
    /* 2d8 */ s32 mEndX;
    /* 2dc */ s32 mEndY;
    /* 2e0 */ s32 mXPerFrame;
    /* 2e4 */ s32 mYPerFrame;
    /* 2e8 */ u8 mDescIndex;
    /* 2e9 */ u8 mMoving;
    /* 2ea */ u8 mTappable;
};

// one machine and its display board (hyouji)
class CommuMachineCtrl {
public:
    // one of the two machine sprites
    class CommuMachine : public Billboard {
    public:
        CommuMachine(s32 machineKind);
        virtual ~CommuMachine();
        void SetDescAndLevel(s32 descIndex, s32 level);
        void StartMove(s32 endY);
        void SetDesc(s8 descIndex);
        void DrawWithMaterial();
        void Update();

        /* 2b0 */ void *mFile;
        /* 2b4 */ ObjDescEntry *mDescs[2];
        /* 2bc */ s32 mEndY;
        /* 2c0 */ s32 mYPerFrame;
        /* 2c4 */ u8 mDescIndex;
        /* 2c5 */ u8 mMoving;
    };

    CommuMachineCtrl();
    void SetMachineDesc(s32 descIndex);
    void Lower(BOOL atOnce);
    void Draw();
    void Update();

    /* 000 */ CommuMachine mHyouji;
    /* 2c8 */ CommuMachine mMachine;
};

class CommuScrollBarCtrl : public ScrollBarBase {
public:
    class CommuArrowObj : public ScrollBarBase::ArrowObj {
    public:
        static void operator delete(void *block) {
            ::operator delete(block);
        }
        CommuArrowObj(u16 flags) : ArrowObj(flags) {
            mShowTimer = 0;
        }
        CommuArrowObj(CommuArrowObj &source) : ArrowObj(source) {
            mShowTimer = source.mShowTimer;
        }
        virtual ~CommuArrowObj() {}
        virtual void UpdateObj();
        void ShowBriefly();

        /* 70 */ s32 mShowTimer;
    };

    CommuScrollBarCtrl(s32 pageRows);
    ~CommuScrollBarCtrl();
    virtual void InitArrows();
    virtual void SetParked(BOOL parked);
    virtual void UpdateParts(s32 input, u32 touchY);
    virtual void RefreshKnob();
    virtual s32 GetInput(s32 touchX, s32 touchY);
    virtual s32 GetDraggedScroll(u32 touchX, u32 touchY);

    /* 1c */ void *mFile;
    /* 20 */ CommuArrowObj *mArrowObjs[4];
};

#include "Wireless/beacon_download.h"
#include "Wireless/wireless_link.h"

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

#include "Mode/mode_bank.h"
#include "Mode/mode_mgr.h"

void ReceiveBeaconEvent(u32 event);

struct TitleBodyIds {
    /* 00 */ u32 mTitleId;
    /* 04 */ u32 mBodyId;
};

#include "Message/text_printer.h"
#include "File/compressible_file.h"
#include "file_open_read_and_seek.h"
#include "Character/character_mgr.h"

struct SubBgFileNames {
    /* 00 */ const char *mSubBg0Name;
    /* 04 */ const char *mSubBg1Name;
};

void ModeCommuVBlank();
void ShowObjAt(Obj *obj, s8 number, s32 x, s32 y);

// States of one egg of CommuEggCtrl; states 2 to 7 start one of its scripts
#define COMMU_EGG_STATE_RESET 0
#define COMMU_EGG_STATE_MOVE_IN 1
#define COMMU_EGG_STATE_MOVE_OUT 8
#define COMMU_EGG_STATE_STAY 9
class CommuEggCtrl {
public:
    class CommuEgg;

    CommuEggCtrl();
    ~CommuEggCtrl();
    void ResetPosition(s32 index);
    void SetAllScripts(s32 scriptIndex);
    void SetState(s32 state, s32 index);
    void Draw();
    void Update();
    void SetAllStates(s32 state);

    /* 00 */ void *mFile;
    /* 04 */ ObjDescEntry *mDescs[2];
    /* 0c */ CommuEgg *mEggs[2];
    /* 14 */ u8 mStates[2];
    /* 16 */ u8 mPrevStates[2];
};

// EggCommand::mCommand values
#define COMMU_EGG_COMMAND_WAIT 0
#define COMMU_EGG_COMMAND_SCALE 1
#define COMMU_EGG_COMMAND_ALPHA 2
#define COMMU_EGG_COMMAND_ANGLE 3
#define COMMU_EGG_COMMAND_EFFECT 4
#define COMMU_EGG_COMMAND_FGM 5
#define COMMU_EGG_COMMAND_LOOP 6
#define COMMU_EGG_COMMAND_SET_SCRIPT 7
#define COMMU_EGG_COMMAND_END 8
struct EggCommand {
    /* 00 */ u16 mCommand;
    /* 02 */ u16 mFrameCount;
    /* 04 */ s32 mFirstArg;
    /* 08 */ s32 mSecondArg;
};

// an egg that runs a table of scale, fade, turn, effect and sound commands
class CommuEggCtrl::CommuEgg : public Billboard {
public:
    CommuEgg(u8 eggIndex);
    virtual ~CommuEgg() {}
    void ExecScript();
    void SetScript(s32 scriptIndex);
    void StartMove(s32 endY);
    void SetDesc(ObjDescEntry *desc);
    void Update();
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    void StartAngle(s32 angle, s32 frames);
    void StartScale(s32 scaleX, s32 scaleY, s32 frames);
    void StartAlpha(s32 alpha, s32 frames);
    void DrawWithAlpha();

    /* 2b0 */ EggCommand *mScript;
    /* 2b4 */ EffectEmitter *mEffectEmitter;
    /* 2b8 */ s32 mEffectSerial;
    /* 2bc */ HSN::FgmHandle mFgmHandle;
    /* 2cc */ s32 mEndY;
    /* 2d0 */ s32 mYPerFrame;
    /* 2d4 */ s32 mScaleX;
    /* 2d8 */ s32 mScaleY;
    /* 2dc */ s32 mEndScaleX;
    /* 2e0 */ s32 mEndScaleY;
    /* 2e4 */ s32 mScaleTimer;
    /* 2e8 */ s32 mAlpha;
    /* 2ec */ s32 mEndAlpha;
    /* 2f0 */ s32 mAlphaTimer;
    /* 2f4 */ s32 mCurrentAngle;
    /* 2f8 */ s32 mEndAngle;
    /* 2fc */ s32 mAngleTimer;
    /* 300 */ u16 mScriptPos;
    /* 302 */ s16 mScriptTimer;
    /* 304 */ u8 mIndex;
    /* 305 */ u8 mMoving;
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
#define COMMU_PEER_STEP_CONNECT_WAIT 1
#define COMMU_PEER_STEP_CONNECTED 2
#define COMMU_PEER_STEP_READY_WAIT 4
#define COMMU_PEER_STEP_READY_PRESS_WAIT 5
#define COMMU_PEER_STEP_NONE_FOUND 6
#define COMMU_PEER_STEP_READY_FAILED 7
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

#include "Player/player_pad.h"
#include "File/data_file_cache.h"
#include "Message/message_text_mgr.h"
#include "Camera/map_camera_class.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Message/msg_window_and_script.h"
#include "Message/message_window.h"
#include "Effect/effect_csv_tables.h"

class CommuAntennaObj;

// the wireless menu: gets deliveries by wireless or from the cartridge, trades player IDs for the egg and takes a
// password
class ModeCommu : public ModeCommuInit {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    ModeCommu();
    virtual ~ModeCommu();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    void RequestSeq(s32 seqId, s32 fadeFrames);
    void CopyDeliveryText(DeliveryMissionFile *entry);
    s32 ParseDeliveryIndex(u8 *text);
    BOOL IsLeapYear(s32 year);
    s32 CountDaysInMonths(s32 year, s32 month, s32 endMonth);
    void SetBeaconStatus(s32 event);
    void PlaceCharacterObj();
    BOOL UpdatePrompt();
    void ShowTextWindow(BOOL showButtons, s32 left, s32 top, s32 right, s32 bottom);
    void HideTextWindow();
    void SetSaveErrorState();
    void SetErrorState(u8 errorIndex);
    void SetState(u8 state);
    BOOL IsBackPressed(s32 touchX, s32 touchY);
    void PrintGuideText(u16 *text);
    void PrintMessageText(u16 *text);
    void PrintDayCountText();
    void PrintStartButtonText();
    void PrintConfirmButtonText(u32 textId);
    void PrintListButtonText(u32 index, u16 *text);
    void PrintMenuButtonText(u32 index, u16 *text, BOOL oneLine);
    void PrintBackButtonText(u32 textId);
    void ReleaseRnet9UpObj();
    void ReleaseDayCountObj();
    void ReleaseStartButton();
    void ReleaseConfirmButton();
    void ReleaseListButtons();
    void ReleaseMenuButtons();
    void InitListButtons();
    void LoadSubBg0And1(s32 index);
    void LoadMainBg1(const char *path, s16 scrollY, s32 charCount);
    void SetupWireless();
    s32 CountDaysSinceStoredDate();
    void ShowCharacterObj(s32 deliveryIndex);
    void UpdateList(s32 touchX, s32 touchY, u16 **names);
    void SetupList(u32 count, u16 **names);
    void ReturnToTopMenu();
    FactoryBase *UpdatePasswordSaveState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePasswordAcceptState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePasswordEntryState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePeerSendState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePeerConfirmState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePeerListState(s32 touchX, s32 touchY);
    FactoryBase *UpdatePeerSearchState(s32 touchX, s32 touchY);
    FactoryBase *UpdateEggReportState(s32 touchX, s32 touchY);
    FactoryBase *UpdateSaveErrorState(s32 touchX, s32 touchY);
    FactoryBase *UpdateErrorState(s32 touchX, s32 touchY);
    FactoryBase *UpdateWeakLinkState(s32 touchX, s32 touchY);
    FactoryBase *UpdateDeliverySaveState(s32 touchX, s32 touchY);
    FactoryBase *UpdateCartridgeGaugeState(s32 touchX, s32 touchY);
    FactoryBase *UpdateCartridgeReadState(s32 touchX, s32 touchY);
    FactoryBase *UpdateDownloadState(s32 touchX, s32 touchY);
    FactoryBase *UpdateBeaconInfoState(s32 touchX, s32 touchY);
    FactoryBase *UpdateBeaconSearchState(s32 touchX, s32 touchY);
    FactoryBase *UpdateDeliveryListState(s32 touchX, s32 touchY);
    FactoryBase *UpdateTopMenuState(s32 touchX, s32 touchY);
    void UpdateSubBlend();
    void UpdateSubScroll();
    void UpdateMainScroll();
    s32 GetTouchedListButton(s32 touchX, s32 touchY);
    s32 GetTouchedMenuButton(s32 touchX, s32 touchY);
    void PrintPasswordTitle();
    void PrintPeerSendText(s32 peer);
    void PrintTitleAndBody(s32 pairIndex, s32 number);
    void PrintDeliveryDetail(s32 deliveryIndex);
    void PrintTitleText(u16 *text);
    void PrintPeerInfoText(s32 peer);
    void PrintStatusText(u16 *text);
    void PrintPasswordText(u16 *text);
    void PrintYesNoText();
    void PlaceAntennaIcon();
    void PlaceRnet9UpObj();
    void PlaceDayCountObj();
    void PlaceStartButton();
    void PlaceConfirmButton(s32 x, s32 y);
    void InitRnet9UpObj();
    void InitDayCountObj();
    void InitStartButton();
    void InitConfirmButton(u32 textId, s32 x, s32 y, u32 priority);
    void InitEggMenuButtons();
    void InitMenuButtons();
    void InitIcons();
    void QueueSubBgPalettes(s32 row);
    void LoadSubBgPalettes();
    void LoadSubBg2And3();
    void LoadMainBg3(const char *path);
    void LoadMainBg2(u32 guideTextId);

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
    /* b540 */ MenuIconGroup mPromptButtons;
    /* b5b0 */ MenuTitleIcon *mHaishinIcon;
    /* b5b4 */ void *mRnetBase3File;
    /* b5b8 */ void *mRnetBase1File;
    /* b5bc */ void *mRnetBase2File;
    /* b5c0 */ void *mRnetBase4File;
    /* b5c4 */ void *mRnet6File;
    /* b5c8 */ void *mWirelessStrengthFile;
    /* b5cc */ void *mWirelessOnFile;
    /* b5d0 */ void *mRnet5File;
    /* b5d4 */ void *mRnet9UpFile;
    /* b5d8 */ WhitePaletteCursorObj *mMenuButtons[3];
    /* b5e4 */ WhitePaletteCursorObj *mListButtons[5];
    /* b5f8 */ WhitePaletteCursorObj *mConfirmButton;
    /* b5fc */ WhitePaletteCursorObj *mStartButton;
    /* b600 */ WhitePaletteCursorObj *mBackButton;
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
    /* b678 */ CommuCharCtrl mCommuChars;
    /* b688 */ CommuMachineCtrl mMachines;
    /* bc18 */ CommuEggCtrl mEggs;
    /* bc30 */ RandomState *mRandom;
    /* bc34 */ CommuSetString *mPasswordKeys;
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
    /* bd98 */ CommonData *mSaveCopy;
    /* bd9c */ s32 mSaveEntryIndex;
// never set, so the save wait does not run
    /* bda0 */ u8 mSaveRunning;
    /* bda1 */ u8 mHasAnyDelivery;
    /* bda2 */ u8 mPasswordUnlocked;
};
