#pragma once

class Map;
struct MapRecord;

#include "types.h"

class ModeField;

class Character;
struct FieldPlayer;
struct MapRecord;
struct MissionState;
class Player;
class Pokemon;

s32 RemapMapId(s32 mapId);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void SetPartnerState107(s32 playerIndex);
Pokemon *FindRidePokemon(Map *map);
void StopPartyRide(s32 playerIndex, Vec3 pos, u8 isAnimated, u8 ridePokemonLeaves);
void StartPartyRide(s32 playerIndex, Character *character);
BOOL IsPlayerControlDone(s32 playerIndex);
void RunPlayerInCurve(s32 playerIndex, Vec3 *unusedPos);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);
void SetPlayerProbeDisabled(s32 playerIndex, u8 disabled);
void RunPlayerTo(s32 playerIndex, Vec3 *pos);
void TurnPlayerTo(s32 playerIndex, Character *character);

struct Unk0210a8c0B {
    /* 00 */ s32 mWords[4];
};

struct Unk0210b130C {
    /* 00 */ s32 mWords[13];
};

struct Unk0210b130B {
    /* 00 */ u8 mIsPlayer;
    /* 01 */ u8 mRecalled;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ Unk0210b130C mMemberWords;
    /* 38 */ s16 mTalkScriptId;
    /* 3a */ u16 mSpawnCharacterId;
    /* 3c */ s32 mUnk_3c;
};

struct SaveDataView {
    void ResetForNextMission(s32 b);
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mIsPartyWritten;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mMemberCount;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ Unk0210b130B mMembers[24];
    /* 14e0 */ u8 mIsFieldPlayerWritten;
    /* 14e1 */ u8 pad_14e1[0x2b];
    /* 150c */ u8 mIsSoundSeqsWritten;
    /* 150d */ u8 pad_150d[0xf];
    /* 151c */ u8 mIsMissionStateWritten;
    /* 151d */ u8 pad_151d[0x3];
    /* 1520 */ s32 mMissionId;
    /* 1524 */ s32 mMissionInfoIndex;
    /* 1528 */ s32 mMapId;
    /* 152c */ u8 mIsFreeMode;
    /* 152d */ u8 mUnk_152d;
    /* 152e */ u8 pad_152e[0x2];
    /* 1530 */ s32 mUnk_1530;
    /* 1534 */ s32 mUnk_1534;
    /* 1538 */ s32 mUnk_1538;
    /* 153c */ s32 mRestartScriptId;
    /* 1540 */ s32 mRestartMessageId;
    /* 1544 */ s32 mVariables[32];
    /* 15c4 */ s32 mPlayerVariables[32];
    /* 1644 */ u8 mHasMapObjectRecords;
    /* 1645 */ u8 pad_1645[0x803];
    /* 1e48 */ u8 mIsMapStateWritten;
};

#include "main/code_02003260G.h"
#include "main/code_02045bc0.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"
#include "main/code_020d59ac.h"

struct Billboard;
class Item;
namespace HSN {
class HeapExpBase;
}

struct EncountWipeNames {
    /* 00 */ const char *mNames[3];
};

struct TrialHeapSettings {
    /* 00 */ u8 mAllocFromLow;
    /* 01 */ u8 mAlignment;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HSN::HeapExpBase *mHeap;
    /* 08 */ u8 mSavedAlignment;
    /* 09 */ u8 mSavedAllocFromLow;
};

inline ClearedCharacterHandle::ClearedCharacterHandle() {
    mCharacter = 0;
}

class CharacterJump : public ClearedCharacterHandle {
public:
    CharacterJump();
    ~CharacterJump();
    void Update();
    void Start(Character *a, Vec3 *b, s16 c);

    /* 08 */ u8 mDone;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mJumpIndex;
    /* 0c */ s16 mJumpFrames;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mStartPos;
    /* 1c */ Vec3 mEndPos;
    /* 28 */ s32 mHeightPerFrame;
    /* 2c */ s32 mHeight;
    /* 30 */ HSN::FgmHandle mFgmHandle;
};

struct EncountWipeParams {
    /* 00 */ s32 mKind;
    /* 04 */ Map *mMap;
    /* 08 */ Map *mCaptureMap;
    /* 0c */ s32 mSoundSeqId;
    /* 10 */ s32 mPosX;
    /* 14 */ s32 mPosY;
    /* 18 */ s32 mPosZ;
    /* 1c */ s32 mSpeciesNo;
    /* 20 */ s32 mTextId;
};

class EncountWipe : public EncountWipeParams {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    EncountWipe(EncountWipeParams *a);
    void Draw();
    void Update();
    BOOL IsDone();
    ~EncountWipe();

    /* 24 */ Billboard *mCharBillboard;
    /* 28 */ Billboard *mBgBillboard;
    /* 2c */ Billboard *mMirroredBgBillboard;
    /* 30 */ Billboard *mStandBillboard;
    /* 34 */ u8 *mEncountFile;
    /* 38 */ u8 *mCaptureonFile;
    /* 3c */ ZSortCamera mCamera;
    /* 9c */ s32 mWipeFrames;
    /* a0 */ u8 mConfirmPressed;
};

#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct SaveData;
struct SaveDataView;
struct GameData;
class MapSnatch;

struct EffectOrbit;
class MapCamera;
class EncountWipe;

struct HelperSlot {
    HelperSlot() {
        mCharacter.mCharacter = 0;
    }

    /* 00 */ CharacterHandle mCharacter;
    /* 08 */ s32 mStartDelay;
};

struct UsedPokemon {
    /* 00 */ s16 mMemberIndex;
    /* 02 */ u16 mPokemonId;
};

struct MessagePair {
    /* 00 */ s32 mFirstNameId;
    /* 04 */ s32 mSecondNameId;
};

class Unk0210b9d8C {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17(s32 a, s32 b);
};

struct QueuedScript {
    /* 00 */ u8 mLowPriority;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mScript;
    /* 08 */ Character *mOwner;
};

struct FieldPlayer {
    FieldPlayer(u8 b, ModeField *c);
    ~FieldPlayer();

    void ClearNextRecordName() {
        strcpy(mNextRecordName, "");
    }
    void SetRestartScript();
    void NopFieldPlayer(s32 b);
    s32 GetReleaseCount();
    void CreatePartyMap();
    void CreateTrial();
    void RequestAllStopFollowing();
    void RequestRecall();
    BOOL StartQueuedScripts();
    BOOL HasQueuedScript();
    void ClearQueuedScripts(BOOL a);
    void QueueScript(s32 a, Character *b, u8 c);
    BOOL UpdateSoloAction();
    BOOL SpawnCarriedPokemon(MapRecord *a, MapSnatch *b);
    BOOL SetEnabledFlag16(s32 a);
    BOOL SetEnabledFlag8(s32 a);
    BOOL SetEnabledFlag4(s32 a);
    BOOL SetEnabledFlag2(s32 a);
    BOOL SetEnabledFlag32(s32 a);
    BOOL SetEnabledFlag1(s32 a);
    void NopMissionClearTelop();
    void RequestMissionClearTelop(s32 a);
    BOOL IsTelopDone();
    void RequestTelop(s32 a);
    BOOL RequestReload();
    BOOL StopMenuTint();
    void SetMenuBlocked(bool a);
    BOOL RequestMenuOpen(s32 a);
    BOOL SetHelpDoneScript(s32 a);
    BOOL SetHelpMessage(s32 a, Character *b, Character *c, Character *d);
    BOOL AddMessagePair(Pokemon *a, Pokemon *b);
    BOOL StartTalk(s32 a, Character *b);
    BOOL IsCompeRunning();
    BOOL CancelCompe();
    BOOL RequestCompe(s32 a);
    BOOL RequestIndexedMapChangeNoScript(s32 a, s32 b);
    BOOL RequestMapChangeWithArrival(s32 a, const char *b, s32 c);
    BOOL RequestIndexedMapChange(s32 a, s32 b, bool c);
    BOOL RequestMapChangeWithCharacter(s32 a, Character *b, bool c, u8 d);
    BOOL RequestMapChangeByName(s32 a, const char *b, s32 c);
    BOOL RequestMapChangeByEntry(s32 a, s32 b);
    BOOL StartSoloAction(u32 a);
    BOOL RequestMemberAsk(u32 a, s32 b);
    Map *CreateCaptureMap();
    BOOL RecordNewPokemon();
    void StartCapture();
    void EndEncountWipe();
    BOOL UpdateEncountWipe();
    s32 GetPlayerTrialTime();
    s32 GetTrialRemovedCount();
    void AddTrialScore(s32 b);
    s32 GetTrialScore();
    u8 IsKeepingBestResults();
    BOOL UpdateCompeTimer();
    void AddCompeScore(s32 b);
    void InitCompe(s32 b);
    BOOL IsSaveDone();
    BOOL RequestSave(s32 b, s32 c);
    void RequestTrial(TrialParams *b);
    BOOL UpdateSelectionTimer();
    BOOL UpdateDelayedScripts();
    BOOL TryStartMemberAction();
    Character *FindActionObject(s32 b, s32 c);
    void SetOtherCharactersHidden(s32 b, Character *c, Character *d, s32 f, s32 e);
    BOOL SetMenuItem18Enabled(s32 b);
    BOOL SetMenuItem19Enabled(s32 b);
    BOOL PickRandomMember(s32 *b, s32 c);
    void AddLeavingMember(u32 b);
    BOOL TryRemoveMember(u32 b, s32 c);
    s32 RequestRemoveMember(u32 b);
    void SetPartyCyanOutline(s32 b);
    BOOL CanRemoveHelper(Character *b);
    BOOL IsHelper(Character *b);
    void RemoveHelper(Character *b);
    s32 AddHelper(Character *b);
    BOOL CanAddHelper();
    BOOL IsNotHelping();
    BOOL IsHelpRunning();
    void ApplyCaptureResult();
    void StartEncountWipe();
    void EndCapturePokemon(s32 b);
    BOOL StartCapturePokemon();
    void RequestCapture(CaptureRequest *b, u8 c);
    void RequestCaptureAt(Vec3 *b, Character *c, u8 d);
    BOOL IsHelpIdle();
    BOOL AreHelpersReady();
    s32 GetHelpActionKind();
    BOOL IsDraggingOrHelping();
    BOOL IsIdle();
    void Draw();
    void PrepareDraw();
    void NopByState();
    BOOL IsAutoMode();
    void UpdateHealing();
    void UpdateTelop();
    BOOL IsMosaicShakeRequested();
    void RequestMapLoad();
    void ReleaseMap();
    void LoadScriptFields(SaveData *b);
    void StoreScriptFields(SaveData *b);
    s32 ResetCameraToPlayer(s32 frames);
    void ClearSelectionsIfIdle(s32 b);
    void ClearSelections(u32 b);
    s32 UpdateLeavingCharacters();
    void UpdateHelpers();

    /* 000 */ ModeField *mModeField;
    /* 004 */ s32 mState;
    /* 008 */ s32 mStep;
    /* 00c */ u8 mPlayerIndex;
    /* 00d */ u8 mDisabledFlags;
    /* 00e */ u8 mDraggingMember;
    /* 00f */ u8 mPrevDraggingMember;
    /* 010 */ u8 mCaptureRequested;
    /* 011 */ u8 mCaptureForced;
    /* 012 */ u8 mMenuOpenRequested;
    /* 013 */ u8 mMenuBlocked;
    /* 014 */ u8 mReloadRequested;
    /* 015 */ u8 mRecallRequested;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    union {
        /* 01c */ Map *mMap;
        /* 01c */ MapSnatch *mMapSnatch;
    };
    /* 020 */ MapCamera *mCamera;
    /* 024 */ HSN::FgmHandle mFgmHandles[4];
    /* 064 */ s32 mPrevMapId;
    /* 068 */ s32 mNextMapId;
    /* 06c */ char mNextRecordName[0x10];
    /* 07c */ u8 mFadesOnExit;
    /* 07d */ u8 mMapExitKind;
    /* 07e */ u8 mExitFgmSequenceId;
    /* 07f */ u8 mCarryAwayRequested;
    /* 080 */ BgAnimCommand *mExitBgAnim;
    /* 084 */ s16 mExitKind;
    /* 086 */ s16 mNextArrivalKind;
    /* 088 */ ClearedCharacterHandle mCarriedCharacter;
    /* 090 */ Vec3 mExitPos;
    /* 09c */ s32 mNextMapIndex;
    /* 0a0 */ s8 mNextRecordIndex;
    /* 0a1 */ u8 mArrivalDelay;
    /* 0a2 */ s16 mArrivalKind;
    /* 0a4 */ s32 mCarriedPokemonId;
    /* 0a8 */ u8 mUsesArrivalRecord;
    /* 0a9 */ u8 mRunsEntryScript;
    /* 0aa */ u8 mCompeStartRequested;
    /* 0ab */ u8 mFollowersRecalled;
    /* 0ac */ s32 mTalkMessageId;
    /* 0b0 */ ClearedCharacterHandle mTalkCharacter;
    /* 0b8 */ ClearedCharacterHandle mTalkPlayerCharacter;
    /* 0c0 */ s32 mMessagePairCount;
    /* 0c4 */ MessagePair mMessagePairs[0x18];
    /* 184 */ u8 mCancelsIdleScript;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mIdleScriptId;
    /* 18c */ s32 mIdleScriptDelay;
    /* 190 */ s32 mIdleScriptTimer;
    /* 194 */ s32 mDelayedScriptTimer;
    /* 198 */ s32 mDelayedScriptId;
    /* 19c */ QueuedScript mQueuedScripts[4];
    /* 1cc */ u8 mKeepsCaptureEndScript;
    /* 1cd */ u8 pad_1cd[0x3];
    /* 1d0 */ s32 mCaptureEndScriptId;
    /* 1d4 */ u8 mEndRequested;
    /* 1d5 */ u8 pad_1d5[0x3];
    /* 1d8 */ Map *mCaptureMap;
    /* 1dc */ u8 pad_1dc[0xc];
    /* 1e8 */ EncountWipe *mEncountWipe;
    /* 1ec */ CaptureRequest mCaptureOwner;
    /* 2bc */ CaptureResults mCaptureResults;
    /* 34c */ s16 mUsedPokemonCount;
    /* 34e */ u16 mNewPokemonCount;
    /* 350 */ s32 mNewPokemonIds[8];
    /* 370 */ UsedPokemon mUsedPokemon[32];
    /* 3f0 */ u8 mTrialRequested;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ TrialParams mTrialParams;
    /* 414 */ Unk020346f0F mTrialResult;
    /* 424 */ s32 mTrialTime;
    /* 428 */ Trial *mTrial;
    /* 42c */ s32 mTrialSoundSeqId;
    /* 430 */ s32 mSavedPriorityLimit;
    /* 434 */ ClearedCharacterHandle mUnk_434;
    /* 43c */ ClearedCharacterHandle mPressedCharacter;
    /* 444 */ ClearedCharacterHandle mPointedCharacter;
    /* 44c */ ClearedCharacterHandle mSelectedMember;
    /* 454 */ ClearedCharacterHandle mActionObject;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ MapFgmHandle mFgmHandle;
    /* 488 */ u16 mSelectionTimer;
    /* 48a */ u16 mCyanOutlineTimer;
    /* 48c */ HelperSlot mHelpers[6];
    /* 4d4 */ s32 mHelpState;
    /* 4d8 */ Yakumono *mActionYakumono;
    /* 4dc */ u8 mHelpDoneRequested;
    /* 4dd */ u8 mHelpSucceeded;
    /* 4de */ u8 mCameraMoved;
    /* 4df */ u8 mHelpFrames;
    /* 4e0 */ s32 mHelpMessageId;
    /* 4e4 */ s32 mHelpMessageArg3;
    /* 4e8 */ s32 mHelpMessageArg4;
    /* 4ec */ s32 mHelpMessageArg2;
    /* 4f0 */ s32 mHelpDoneScriptId;
    /* 4f4 */ CharacterJump mJumps[2];
    /* 574 */ Vec3 mJumpEndPos;
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mRemoveMemberIndex;
    /* 58c */ ClearedCharacterHandle mLeavingCharacters[8];
    /* 5cc */ s16 mLeavingFrames[8];
    /* 5dc */ Map *mPartyMap;
    /* 5e0 */ u8 mPartyOverLimit;
    /* 5e1 */ u8 pad_5e1;
    /* 5e2 */ s16 mRemoveMemberTimer;
    /* 5e4 */ s32 mEntryScriptId;
    /* 5e8 */ GameData *mLoadedSave;
    /* 5ec */ s32 mRestartScriptId;
    /* 5f0 */ u8 mStaffrollRequested;
    /* 5f1 */ u8 mDeliveryFinishRequested;
    /* 5f2 */ u8 mMemberAskRequested;
    /* 5f3 */ u8 pad_5f3;
    /* 5f4 */ s16 mAskedMemberIndex;
    /* 5f6 */ u8 pad_5f6[0x2];
    /* 5f8 */ ClearedCharacterHandle mSoloMember;
    /* 600 */ Yakumono *mSoloActionObject;
    /* 604 */ s32 mCompeTimer;
    /* 608 */ s32 mCompeScriptId;
    /* 60c */ CompeResult mCompeResult;
    /* 618 */ u8 mMissionClearTelopRequested;
    /* 619 */ u8 mTelopRequested;
    /* 61a */ u8 mItemRequested;
    /* 61b */ u8 mEffectRequested;
    /* 61c */ u8 mEffectCount;
    /* 61d */ u8 pad_61d;
    /* 61e */ u16 mUnk_61e;
    /* 620 */ EffectOrbit *mEffects;
    /* 624 */ s32 mPrevHeading;
    /* 628 */ u16 mTelopCode;
    /* 62a */ u16 mTelopStep;
    /* 62c */ s32 mItemKind;
    /* 630 */ Item *mItem;
    /* 634 */ s32 mMenuCloseScriptId;
    /* 638 */ s32 mCaptureBlockScriptId;
    /* 63c */ s32 mHealAmount;
    /* 640 */ s16 mHealTimer;
    /* 642 */ u8 mHealShowsEffect;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mSaveKind;
    /* 648 */ u32 mNextMissionId;
    /* 64c */ s32 mSavedSoundSeqId;
    /* 650 */ GameData *mSaveCommonData;
    union {
        /* 654 */ SaveData *mSaveData;
        /* 654 */ SaveDataView *mSaveDataView;
    };
    /* 658 */ u8 pad_658[0x4];
};

void MakeRoomInParty(s32 playerIndex);
Vec3 RoundDownVec(Vec3 *pos);

#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

Vec3 FindFreePosBeside(Map *map, Vec3 *from, Vec3 *center);
void FinishFieldYakumonoAbility(Yakumono *yakumono, Character *character);
BOOL IsFieldYakumonoAbilityDone(Yakumono *yakumono);
void StartFieldYakumonoAbility(Yakumono *yakumono, Character *character);
void MoveCharacterTo(void *unused, Character *character, Character *anchor);
void MoveCharacterNear(void *unused, Character *character, Character *anchor);

void MakeRoomInParty(s32 playerIndex);

#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_020148d4.h"
#include "main/code_020b20b0.h"

struct EncountHeapSettings {
    /* 00 */ u8 mAllocFromLow;
    /* 01 */ u8 mAlignment;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HSN::HeapExpBase *mHeap;
    /* 08 */ u8 mSavedAlignment;
    /* 09 */ u8 mSavedAllocFromLow;
};

struct Unk020ffd24A {
    /* 00 */ s32 mWords[3];
};

class Unk0210b9d8C;

s32 UpdateFieldPlayer(FieldPlayer *fieldPlayer);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void SetPartnerState107(s32 playerIndex);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);

class MapMgr;
struct Party;
struct PlayerRecord;
struct PlayStats;
class MapYakumonoList;
class MapItemList;
class EffectMgr;
class CharacterList;
struct InfoHpGauge;
struct MissionData;
struct MenuMgr;
struct StreamSound;
struct TrialData;
struct InputMgr;
class ModeMgr;

StreamSound *GetStreamSound();
ModeMgr *GetModeMgr();
void SetMapTint0Disabled(Character *character, s32 enabled);
void SetWeatherLayersHidden(Map *character, u8 value);
MenuMgr *GetMenuMgr();
MapMgr *GetMapMgr();
MissionData *GetMissionData();
MissionState *GetMissionState();
PlayStats *GetPlayStats();
TrialData *GetTrialData();
void SetHitDisabled(Player *character, u8 value);
Party *GetPartyAt(Party *parties, s32 playerIndex);
Party *GetParties(GameData *gameData);
u16 GetPlayerInputIndex(GameData *gameData, s32 playerIndex);
InputMgr *GetInputMgr();
PlayerRecord *GetPlayerRecord(GameData *gameData, s32 playerIndex);
GameData *GetGameData();
void LoadPlayerMap(FieldPlayer *fieldPlayer, SaveData *saveData);

BOOL IsTouchPathBlocked(s32 playerIndex, Unk020346f0D *touchPos, Character *character);
BOOL IsAllowedCharacter(Character *character);

#include "main/code_02003260.h"
#include "main/code_02014158.h"
#include "main/code_02095958.h"
#include "main/code_02046ed8.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_020697bc.h"
#include "main/code_02064648.h"

struct MissionState;
struct TrialParams;
struct MapRecord;

void DetachAllPartiesFromSpawns();
void ModeFieldVBlank();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeFieldInit();
    virtual ~ModeFieldInit() {}
};

class ModeField : public ModeFieldInit, public TPTargetMgr {
public:
    class TPTargetHpgauge : public TPTarget {
    public:
        TPTargetHpgauge();
        virtual ~TPTargetHpgauge();
        virtual s32 func_v4(s32 touchX, s32 touchY);
        virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    };

    ModeField();
    virtual ~ModeField();
    virtual s32 SetPlayerDragVisible(s32 b, u8 c);
    virtual s32 SetPlayerPriorityLimit(s32 b, s32 c);
    virtual void RequestMission(s32 b, s32 c);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 b, s32 c);
    virtual void FinishAndStartMission(s32 b, s32 c);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual BOOL RequestMemberAsk(s32 playerIndex, u32 memberIndex, s32 enabled);
    virtual BOOL StartSoloAction(s32 playerIndex, s32 memberIndex);
    virtual BOOL RequestMapChangeByEntry(s32 a, s32 b, s32 c);
    virtual BOOL RequestMapChangeByName(s32 playerIndex, s32 mapId, const char *recordName, s32 exitKind);
    virtual BOOL RequestMapChangeWithCharacter(s32 playerIndex, s32 mapId, Character *character, bool fades,
                                               u8 isolatesCharacter);
    virtual BOOL RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord);
    virtual BOOL RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 a, s32 b, s32 c);
    virtual BOOL RequestCompe(s32 a, s32 b);
    virtual BOOL CancelCompe(s32 a);
    virtual BOOL IsCompeRunning(s32 a);
    virtual s32 GetCompeScore(s32 a);
    virtual s32 GetCompeTimer(s32 a);
    virtual s32 IsKeepingBestResults(s32 a);
    virtual s32 GetTrialScore(s32 a);
    virtual void AddTrialScore(s32 playerIndex, s32 score);
    virtual s32 GetTrialRemovedCount(s32 a);
    virtual s32 GetPlayerTrialTime(s32 a);
    virtual void NopModeBase(s32 playerIndex, s32 unused);
    virtual BOOL StartTalk(s32 a, s32 b, Character *c);
    virtual BOOL AddMessagePair(s32 playerIndex, Pokemon *firstCharacter, Pokemon *secondCharacter);
    virtual BOOL SetHelpMessage(s32 playerIndex, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                                Character *thirdCharacter);
    virtual BOOL SetHelpDoneScript(s32 playerIndex, s32 scriptId);
    virtual BOOL RequestMenuOpen(s32 playerIndex, s32 open);
    virtual BOOL StopMenuTint(s32 a);
    virtual void SetMenuBlocked(s32 playerIndex, bool blocked);
    virtual BOOL RequestReload(s32 a);
    virtual BOOL ShowCharacterInMenu(s32 playerIndex, Character *character);
    virtual BOOL OpenPlayerCaptureMenu(s32 a);
    virtual BOOL OpenPlayerNoteTapMenu(s32 a);
    virtual BOOL CloseLocalMenu(s32 a);
    virtual BOOL SetupCaptureMenuButtons(s32 a);
    virtual BOOL SetMenuItem19Enabled(s32 playerIndex, s32 enabled);
    virtual BOOL SetMenuItem18Enabled(s32 playerIndex, s32 enabled);
    virtual BOOL SetCaptureMenuLocked(s32 playerIndex, s32 locked);
    virtual BOOL SetEnabledFlag1(s32 enabled);
    virtual BOOL SetEnabledFlag2(s32 enabled);
    virtual BOOL SetEnabledFlag4(s32 enabled);
    virtual BOOL SetFreezeFlag4(s32 a);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *a, Character *b);
    virtual BOOL TryRequestCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL ForceCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL RequestCapture(CaptureRequest *request);
    virtual CaptureResults *GetCaptureResult(s32 a);
    virtual BOOL RequestTrial(TrialParams *params);
    virtual Unk020346f0F *GetTrialResult(s32 a);
    virtual CompeResult *GetCompeResult(s32 a);
    virtual void RequestTelop(s32 playerIndex, s32 telopCode);
    virtual BOOL IsTelopDone(s32 a);
    virtual void RequestMissionClearTelop(s32 playerIndex, s32 requested);
    virtual void RequestItem(s32 playerIndex, s32 itemKind);
    virtual void RequestEffects(s32 playerIndex, s32 effectCount);
    virtual BOOL IsIdle(s32 a);
    virtual BOOL IsCaptureRequested(s32 a);
    virtual BOOL IsTrialRequested(s32 a);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 a);
    virtual void SetCaptureEndScript(s32 playerIndex, s32 scriptId, bool keepsScript);
    virtual s32 GetCaptureEndScript(s32 a);
    virtual void SetIdleScript(s32 a, s32 b, s32 c, bool d);
    virtual s32 GetIdleScript(s32 a);
    virtual void SetDelayedScript(s32 playerIndex, s32 scriptId, s32 delayFrames);
    virtual s32 GetDelayedScript(s32 a);
    virtual void SetMenuCloseScript(s32 playerIndex, s32 scriptId);
    virtual void SetCaptureBlockScript(s32 playerIndex, s32 scriptId);
    virtual BOOL PickLineupPokemon(s32 a, Pokemon *b);
    virtual BOOL AddUsedPokemon(s32 a, Pokemon *b, s32 c);
    virtual BOOL func_v78(s32 a, Pokemon *b);
    virtual BOOL func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void RequestCaptureEnd(s32 a);
    virtual void SetOverrideSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void SetBaseSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void StartSoundSeqById(s32 seqId, s32 fadeFrames);
    virtual void StopCurrentSoundSeq(s32 fadeFrames);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 playerIndex, u32 memberIndex);
    virtual s32 GetCaptureTime(s32 a);
    virtual BOOL IsCaptureTimed(s32 a);
    virtual BOOL IsPointOnCaptureMenu(s32 x, s32 y);
    virtual void StartScreenTelop(s32 rowId, s32 variant);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 a);
    virtual void ResetCameraToPlayer(s32 playerIndex, s32 frames);
    virtual BOOL RequestSave(s32 saveKind, s32 saveArgument);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *b);
    virtual void RequestStaffroll(s32 a);
    virtual void SetMenuOpenMode(s32 openMode);
    virtual void SetTouchDragDisabled(bool a);
    virtual void SetMessagesDisabled(bool a);
    virtual void SetMessageCharacter(Character *a);
    virtual void SetHpGaugeEnabled(u8 a);
    virtual void SetHpGaugeShowNowRequested(bool a);
    virtual void SetMenuSaveEnabled(bool a);
    virtual u8 IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 playerIndex, s32 amount, bool showsEffect);
    virtual BOOL IsHealDone(s32 a);
    virtual void SetRestartScript(s32 a);
    virtual void StartScriptThread(s32 b, s32 c, Character *d);
    virtual void func_v112(s32 b, s32 c, Character *d, u8 e);
    virtual BOOL RequestMenu(s32 b, s32 c, s32 d, s32 e);
    virtual s32 GetReleaseCount(s32 b);
    virtual void RequestRecall(s32 b);
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    virtual void StartDrag(s32 a);
    virtual void SetHoldAfterDrag(s32 a, u8 b);
    virtual void StopDrag(s32 a);
    virtual void FinishDrag(s32 a);
    virtual void SetDragLocked(s32 a, u8 b);
    virtual void SetDragStartPoint(s32 a, Vec3 *b);
    virtual void SetDragEndPoint(s32 a, Vec3 *b);
    virtual void DrawDrag(s32 a);
    virtual void NopAfterPlayerTouch(s32 a);
    virtual void SetDragHidden(s32 a, u8 b);
    virtual s32 OnTouchPressed(s32 b, Unk020346f0D *c0, TPTarget *d0);
    virtual s32 OnTouchReleased(s32 b, TPTarget *c0);
    virtual s32 OnTouchDown(s32 b, TPTarget *c0);
    void UpdateHpGaugeSlide();
    void SetHpGaugeShowRequested(u8 b);
    void SetHpGaugeHideRequestedByFreeze(u8 b);
    void SetHpGaugeHideRequested(u8 b);
    void ClearHpGaugeHidden();
    BOOL IsFieldDetailMenuOpen(u8 b);
    BOOL IsPlayerMenuOpen(u8 b);
    void ClosePlayerMenu(u8 b);
    void OpenPlayerMenu(u8 b, s32 c);
    s32 OpenMenuMiniMap(s32 b, Map *c);
    s32 OpenPlayerContestMenu(s32 b);
    BOOL SetFreezeFlag16(s32 b);
    BOOL SetFreezeFlag2(s32 b);
    BOOL SetFreezeFlag1(s32 b);
    BOOL SetFreezeFlag8(s32 b, s32 c);
    void ClearFreezeFlags();
    s32 PlacePartyOnMap(s32 b, MapRecord *c, Map *d, s32 e, s32 f);
    void RequestPlayerMapLoads();
    void ReleasePlayerMaps();
    void ReleasePlayers();
    void ApplyPlayerSaveData(SaveData *b);
    void CreatePlayers();
    void ResetPlayerValues(s32 b);
    void RequestMissionReload(s32 b, s32 c);
    BOOL IsMenuRequestDone();
    void UpdateMenuRequest();
    s32 StartTouchWhileOnPartyMap(s32 b, TPTarget *c);
    s32 UpdateTouchWhileInTrial(s32 b, TPTarget *c);
    s32 StopTouchWhileInTrial(s32 b, TPTarget *c);
    s32 StartTouchWhileInTrial(s32 b, TPTarget *c);
    s32 StopTouchWhileCapturing(s32 b, TPTarget *c);
    s32 UpdateTouchWhileCapturing(s32 b, TPTarget *c);
    s32 StartTouchWhileCapturing(s32 b, TPTarget *c);
    s32 StopTouchWhileHelping(s32 b, TPTarget *c);
    s32 UpdateTouchWhileHelping(s32 b, TPTarget *c);
    s32 StartTouchWhileHelping(s32 b, TPTarget *c);
    s32 StopTouchWhileIdle(s32 b, TPTarget *c);
    s32 UpdateTouchWhileIdle(s32 b, TPTarget *c);
    s32 StartTouchWhileIdle(s32 b, Unk020346f0D *c, TPTarget *d);

    /* 00c8 */ DataFileCache mDataFileCache;
    /* 00d0 */ MissionState *mMissionState;
    /* 00d4 */ PlayerData mPlayerData;
    /* 00e4 */ MapObjectRecordView mMapObjectRecords;
    /* 00f4 */ u8 pad_00f4[0x7f0];
    /* 08e4 */ EffectCsvTables mEffectCsvTables;
    /* 0910 */ MapMgr mMapMgr;
    /* 7ce0 */ MsgWindowMgr mMsgWindowMgr;
    /* b2c4 */ ModeMessageArgs mMessageArgs;
    /* b2f0 */ MessageTextMgr mMessages;
    /* b320 */ MessageWindowMgr mWindowMgr;
    /* b38c */ Telop mTelop;
    /* b974 */ s32 mMenuOpenMode;
    /* b978 */ s32 mReloadPlayer;
    /* b97c */ s32 mReloadMapId;
    /* b980 */ s32 mCurrentSoundSeqId;
    /* b984 */ s32 mBaseSoundSeqId;
    /* b988 */ s32 mOverrideSoundSeqId;
    /* b98c */ u8 mHoldBaseSoundSeq;
    /* b98d */ u8 mMapFrozen;
    /* b98e */ u8 mMapUpdateFrozen;
    /* b98f */ u8 mExitRequested;
    /* b990 */ ClearedCharacterHandle mMessageCharacter;
    /* b998 */ u8 mMessagesDisabled;
    /* b999 */ u8 mTouchDragDisabled;
    /* b99a */ u8 mMenuSaveEnabled;
    /* b99b */ u8 mHpGaugeHidden;
    /* b99c */ u8 mHpGaugeHideRequested;
    /* b99d */ u8 mHpGaugeHideRequestedByFreeze;
    /* b99e */ u8 mHpGaugeShowRequested;
    /* b99f */ u8 mHpGaugeEnabled;
    /* b9a0 */ u8 mHpGaugeShowNowRequested;
    /* b9a1 */ u8 pad_b9a1[0x1];
    /* b9a2 */ u16 mHpGaugeShowTimer;
    /* b9a4 */ u16 mHpGaugeDeleteTimer;
    /* b9a6 */ u8 mFreezeFlags;
    /* b9a7 */ u8 mSaveStep;
    /* b9a8 */ HeapBlock **mPaletteBlock;
    /* b9ac */ void *mSaveBuffer;
    /* b9b0 */ SaveData *mSaveData;
    /* b9b4 */ s32 mLoadResult;
    /* b9b8 */ TouchLine mTouchLines[1];
    /* bf90 */ s32 mState;
    /* bf94 */ u16 mMenuRequestTimer;
    /* bf96 */ u8 pad_bf96[0x2];
    /* bf98 */ s32 mMenuRequest;
    /* bf9c */ union {
        s32 mMenuRequestSpecies;
        u16 mMenuRequestPos[2];
    };
    /* bfa0 */ union {
        s32 mMenuRequestNoInKind;
        u8 mMenuRequestPokeIconOnly;
    };
    /* bfa4 */ FieldPlayer *mPlayers[1];
    /* bfa8 */ MenuMgr *mMenuMgr;
    /* bfac */ TPTargetHpgauge mTPTargetHpgauge;
};
