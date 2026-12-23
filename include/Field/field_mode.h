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
void WalkPlayerBack(s32 playerIndex);
void SetPlayerProbeDisabled(s32 playerIndex, u8 disabled);
void RunPlayerTo(s32 playerIndex, Vec3 *pos);
void TurnPlayerTo(s32 playerIndex, Character *character);

struct MemberWords {
    /* 00 */ s32 mWords[13];
};

struct SavedMember {
    /* 00 */ u8 mIsPlayer;
    /* 01 */ u8 mRecalled;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ MemberWords mMemberWords;
    /* 38 */ s16 mTalkScriptId;
    /* 3a */ u16 mSpawnCharacterId;
    /* 3c */ s32 mUnk_3c;
};

struct SaveDataView {
    void ResetForNextMission(s32 missionId);
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mIsPartyWritten;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mMemberCount;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ SavedMember mMembers[24];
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

#include "Character/character_handle_struct.h"
#include "Input/tp_target_mgr.h"
#include "Camera/map_camera_class.h"
#include "Map/map_bg.h"
#include "Message/text_printer.h"
#include "Sound/fgm_handle.h"
#include "Runtime/string_copy.h"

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

class CharacterJump : public ClearedCharacterHandle {
public:
    CharacterJump();
    ~CharacterJump();
    void Update();
    void Start(Character *character, Vec3 *endPos, s16 jumpIndex);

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
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    EncountWipe(EncountWipeParams *params);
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

#include "Script/script_threads.h"
#include "Trial/trial.h"
#include "Capture/capture_results.h"
#include "Mode/capture_request.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Yakumono/yakumono.h"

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

struct QueuedScript {
    /* 00 */ u8 mLowPriority;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mScript;
    /* 08 */ Character *mOwner;
};

struct FieldPlayer {
    FieldPlayer(u8 playerIndex, ModeField *modeField);
    ~FieldPlayer();
    void MoveCharacterNear(Character *character, Character *anchor);
    void MoveCharacterTo(Character *character, Character *anchor);

    void ClearNextRecordName() {
        strcpy(mNextRecordName, "");
    }
    void SetRestartScript();
    void NopFieldPlayer(s32 unused);
    s32 GetReleaseCount();
    void CreatePartyMap();
    void CreateTrial();
    void RequestAllStopFollowing();
    void RequestRecall();
    BOOL StartQueuedScripts();
    BOOL HasQueuedScript();
    void ClearQueuedScripts(BOOL lowPriorityOnly);
    void QueueScript(s32 script, Character *owner, u8 lowPriority);
    BOOL UpdateSoloAction();
    BOOL SpawnCarriedPokemon(MapRecord *recordIndex, MapSnatch *mapSnatch);
    BOOL SetEnabledFlag16(BOOL enabled);
    BOOL SetEnabledFlag8(BOOL enabled);
    BOOL SetEnabledFlag4(BOOL enabled);
    BOOL SetEnabledFlag2(BOOL enabled);
    BOOL SetEnabledFlag32(BOOL enabled);
    BOOL SetEnabledFlag1(BOOL enabled);
    void NopMissionClearTelop();
    void RequestMissionClearTelop(BOOL requested);
    BOOL IsTelopDone();
    void RequestTelop(s32 telopCode);
    BOOL RequestReload();
    BOOL StopMenuTint();
    void SetMenuBlocked(bool blocked);
    BOOL RequestMenuOpen(BOOL open);
    BOOL SetHelpDoneScript(s32 scriptId);
    BOOL SetHelpMessage(s32 messageId, Character *firstCharacter, Character *secondCharacter,
                        Character *thirdCharacter);
    BOOL AddMessagePair(Pokemon *firstCharacter, Pokemon *secondCharacter);
    BOOL StartTalk(s32 messageId, Character *character);
    BOOL IsCompeRunning();
    BOOL CancelCompe();
    BOOL RequestCompe(s32 scriptId);
    BOOL RequestIndexedMapChangeNoScript(s32 mapIndex, s32 recordIndex);
    BOOL RequestMapChangeWithArrival(s32 mapId, const char *recordName, s32 arrivalKind);
    BOOL RequestIndexedMapChange(s32 mapIndex, s32 recordIndex, bool usesRecord);
    BOOL RequestMapChangeWithCharacter(s32 mapId, Character *character, bool fades, u8 setsFlag);
    BOOL RequestMapChangeByName(s32 mapId, const char *recordName, s32 exitKind);
    BOOL RequestMapChangeByEntry(s32 mapId, s32 recordIndex);
    BOOL StartSoloAction(u32 memberIndex);
    BOOL RequestMemberAsk(u32 memberIndex, BOOL enabled);
    Map *CreateCaptureMap();
    BOOL RecordNewPokemon();
    void StartCapture();
    void EndEncountWipe();
    BOOL UpdateEncountWipe();
    s32 GetPlayerTrialTime();
    s32 GetTrialRemovedCount();
    void AddTrialScore(s32 score);
    s32 GetTrialScore();
    BOOL IsKeepingBestResults();
    BOOL UpdateCompeTimer();
    void AddCompeScore(s32 geneId);
    void InitCompe(s32 mapId);
    BOOL IsSaveDone();
    BOOL RequestSave(s32 saveKind, s32 saveArgument);
    void RequestTrial(TrialParams *params);
    BOOL UpdateSelectionTimer();
    BOOL UpdateDelayedScripts();
    BOOL TryStartMemberAction();
    Character *FindActionObject(s32 actionKind, s32 actionParam);
    void SetOtherCharactersHidden(BOOL set, Character *keptObject, Character *keptCharacter, s32 unused,
                                  BOOL includesAllKinds);
    BOOL SetMenuItem18Enabled(BOOL enabled);
    BOOL SetMenuItem19Enabled(BOOL enabled);
    BOOL PickRandomMember(s32 *removedIndex, BOOL withEffect);
    void AddLeavingMember(u32 memberIndex);
    BOOL TryRemoveMember(u32 memberIndex, BOOL withEffect);
    s32 RequestRemoveMember(u32 memberIndex);
    void SetPartyCyanOutline(BOOL set);
    BOOL CanRemoveHelper(Character *character);
    BOOL IsHelper(Character *character);
    void RemoveHelper(Character *character);
    s32 AddHelper(Character *character);
    BOOL CanAddHelper();
    BOOL IsNotHelping();
    BOOL IsHelpRunning();
    void ApplyCaptureResult();
    void StartEncountWipe();
    void EndCapturePokemon(s32 captureResult);
    BOOL StartCapturePokemon();
    void RequestCapture(CaptureRequest *request, u8 forced);
    void RequestCaptureAt(Vec3 *pos, Character *character, u8 singlePokemon);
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
    void LoadScriptFields(SaveData *saveData);
    void StoreScriptFields(SaveData *saveData);
    s32 ResetCameraToPlayer(s32 frames);
    void ClearSelectionsIfIdle(s32 mode);
    void ClearSelections(u32 mode);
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
    /* 414 */ TrialResult mTrialResult;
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
    /* 650 */ CommonData *mSaveCommonData;
    union {
        /* 654 */ SaveData *mSaveData;
        /* 654 */ SaveDataView *mSaveDataView;
    };
    /* 658 */ u8 pad_658[0x4];
};

void MakeRoomInParty(s32 playerIndex);
Vec3 RoundDownVec(Vec3 *pos);

#include "Graphics/screen_point.h"
#include "Sound/stream_and_waza_sound.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/move_target_view_and_spawn.h"

Vec3 FindFreePosBeside(Map *map, Vec3 *from, Vec3 *center);
void FinishFieldYakumonoAbility(Yakumono *yakumono, Character *character);
BOOL IsFieldYakumonoAbilityDone(Yakumono *yakumono);
void StartFieldYakumonoAbility(Yakumono *yakumono, Character *character);

void MakeRoomInParty(s32 playerIndex);

#include "Mission/mission_load_and_play_stats.h"
#include "Menu/menu_screens.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Save/game_data.h"
#include "Memory/new_and_delete.h"

struct EncountHeapSettings {
    /* 00 */ u8 mAllocFromLow;
    /* 01 */ u8 mAlignment;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HSN::HeapExpBase *mHeap;
    /* 08 */ u8 mSavedAlignment;
    /* 09 */ u8 mSavedAllocFromLow;
};

s32 UpdateFieldPlayer(FieldPlayer *fieldPlayer);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void SetPartnerState107(s32 playerIndex);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerBack(s32 playerIndex);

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
void SetMapTint0Disabled(Character *character, BOOL enabled);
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

BOOL IsTouchPathBlocked(s32 playerIndex, ScreenPoint *touchPos, Character *character);
BOOL IsAllowedCharacter(Character *character);

#include "Character/character_mgr.h"
#include "Player/player_pad.h"
#include "Yakumono/map_object_records.h"
#include "Input/touch_line.h"
#include "Sprite/billboard_and_telop.h"
#include "Message/msg_window_and_script.h"
#include "Player/player_data.h"
#include "Message/message_window.h"
#include "Message/message_text_mgr.h"
#include "Effect/effect_csv_tables.h"
#include "File/data_file_cache.h"

// FieldPlayer::mMapExitKind and mExitKind
#define MAP_EXIT_KIND_FADE_OUT 103
#define MAP_EXIT_KIND_SPIN_OUT 104
#define MAP_EXIT_KIND_PARTY_RIDE 105
#define EXIT_KIND_WALK 1
#define EXIT_KIND_DELAYED_WALK 2
#define MAP_EXIT_KIND_RIDE_X 2
#define MAP_EXIT_KIND_RIDE_Z 4
struct MissionState;
struct TrialParams;
struct MapRecord;

void DetachAllPartiesFromSpawns();
void ModeFieldVBlank();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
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
        virtual BOOL ContainsPoint(s32 touchX, s32 touchY);
        virtual BOOL TryTouch(s32 playerIndex, s32 mode);
    };

    ModeField();
    virtual ~ModeField();
    virtual s32 SetPlayerDragVisible(s32 player, BOOL visible);
    virtual s32 SetPlayerPriorityLimit(s32 player, s32 limit);
    virtual void RequestMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex);
    virtual void FinishAndStartMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual BOOL RequestMemberAsk(s32 playerIndex, u32 memberIndex, BOOL enabled);
    virtual BOOL StartSoloAction(s32 playerIndex, s32 memberIndex);
    virtual BOOL RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex);
    virtual BOOL RequestMapChangeByName(s32 playerIndex, s32 mapId, const char *recordName, s32 exitKind);
    virtual BOOL RequestMapChangeWithCharacter(s32 playerIndex, s32 mapId, Character *character, bool fades,
                                               u8 isolatesCharacter);
    virtual BOOL RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord);
    virtual BOOL RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 playerIndex, s32 mapIndex, s32 recordIndex);
    virtual BOOL RequestCompe(s32 playerIndex, s32 scriptId);
    virtual BOOL CancelCompe(s32 playerIndex);
    virtual BOOL IsCompeRunning(s32 playerIndex);
    virtual s32 GetCompeScore(s32 playerIndex);
    virtual s32 GetCompeTimer(s32 playerIndex);
    virtual BOOL IsKeepingBestResults(s32 playerIndex);
    virtual s32 GetTrialScore(s32 playerIndex);
    virtual void AddTrialScore(s32 playerIndex, s32 score);
    virtual s32 GetTrialRemovedCount(s32 playerIndex);
    virtual s32 GetPlayerTrialTime(s32 playerIndex);
    virtual void NopModeBase(s32 playerIndex, s32 unused);
    virtual BOOL StartTalk(s32 playerIndex, s32 messageId, Character *character);
    virtual BOOL AddMessagePair(s32 playerIndex, Pokemon *firstCharacter, Pokemon *secondCharacter);
    virtual BOOL SetHelpMessage(s32 playerIndex, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                                Character *thirdCharacter);
    virtual BOOL SetHelpDoneScript(s32 playerIndex, s32 scriptId);
    virtual BOOL RequestMenuOpen(s32 playerIndex, BOOL open);
    virtual BOOL StopMenuTint(s32 playerIndex);
    virtual void SetMenuBlocked(s32 playerIndex, bool blocked);
    virtual BOOL RequestReload(s32 playerIndex);
    virtual BOOL ShowCharacterInMenu(s32 playerIndex, Character *character);
    virtual BOOL OpenPlayerCaptureMenu(s32 playerIndex);
    virtual BOOL OpenPlayerNoteTapMenu(s32 playerIndex);
    virtual BOOL CloseLocalMenu(s32 playerIndex);
    virtual BOOL SetupCaptureMenuButtons(s32 playerIndex);
    virtual BOOL SetMenuItem19Enabled(s32 playerIndex, BOOL enabled);
    virtual BOOL SetMenuItem18Enabled(s32 playerIndex, BOOL enabled);
    virtual BOOL SetCaptureMenuLocked(s32 playerIndex, BOOL locked);
    virtual BOOL SetEnabledFlag1(BOOL enabled);
    virtual BOOL SetEnabledFlag2(BOOL enabled);
    virtual BOOL SetEnabledFlag4(BOOL enabled);
    virtual BOOL SetFreezeFlag4(BOOL enable);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *center, Character *character);
    virtual BOOL TryRequestCaptureAt(s32 playerIndex, Vec3 *position, Character *character);
    virtual BOOL ForceCaptureAt(s32 playerIndex, Vec3 *position, Character *character);
    virtual BOOL RequestCapture(CaptureRequest *request);
    virtual CaptureResults *GetCaptureResult(s32 playerIndex);
    virtual BOOL RequestTrial(TrialParams *params);
    virtual TrialResult *GetTrialResult(s32 playerIndex);
    virtual CompeResult *GetCompeResult(s32 playerIndex);
    virtual void RequestTelop(s32 playerIndex, s32 telopCode);
    virtual BOOL IsTelopDone(s32 playerIndex);
    virtual void RequestMissionClearTelop(s32 playerIndex, BOOL requested);
    virtual void RequestItem(s32 playerIndex, s32 itemKind);
    virtual void RequestEffects(s32 playerIndex, s32 effectCount);
    virtual BOOL IsIdle(s32 playerIndex);
    virtual BOOL IsCaptureRequested(s32 playerIndex);
    virtual BOOL IsTrialRequested(s32 playerIndex);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 playerIndex);
    virtual void SetCaptureEndScript(s32 playerIndex, s32 scriptId, bool keepsScript);
    virtual s32 GetCaptureEndScript(s32 playerIndex);
    virtual void SetIdleScript(s32 playerIndex, s32 scriptId, s32 delayFrames, bool cancelsOnMove);
    virtual s32 GetIdleScript(s32 playerIndex);
    virtual void SetDelayedScript(s32 playerIndex, s32 scriptId, s32 delayFrames);
    virtual s32 GetDelayedScript(s32 playerIndex);
    virtual void SetMenuCloseScript(s32 playerIndex, s32 scriptId);
    virtual void SetCaptureBlockScript(s32 playerIndex, s32 scriptId);
    virtual BOOL PickLineupPokemon(s32 playerIndex, Pokemon *character);
    virtual BOOL AddUsedPokemon(s32 playerIndex, Pokemon *pokemon, s32 entryKind);
    virtual BOOL ShowMenuCapturePokemon(s32 playerIndex, Pokemon *pokemon);
    virtual BOOL HideMenuCapturePokemon(s32 playerIndex);
    virtual void RequestLineupToggle(s32 playerIndex);
    virtual void RequestCaptureEnd(s32 playerIndex);
    virtual void SetOverrideSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void SetBaseSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void StartSoundSeqById(s32 seqId, s32 fadeFrames);
    virtual void StopCurrentSoundSeq(s32 fadeFrames);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 playerIndex, u32 memberIndex);
    virtual s32 GetCaptureTime(s32 playerIndex);
    virtual BOOL IsCaptureTimed(s32 playerIndex);
    virtual BOOL IsPointOnCaptureMenu(s32 x, s32 y);
    virtual void StartScreenTelop(s32 rowId, s32 variant);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 playerIndex);
    virtual void ResetCameraToPlayer(s32 playerIndex, s32 frames);
    virtual BOOL RequestSave(s32 saveKind, s32 saveArgument);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *saveData);
    virtual void RequestStaffroll(s32 playerIndex);
    virtual void SetMenuOpenMode(s32 openMode);
    virtual void SetTouchDragDisabled(bool disabled);
    virtual void SetMessagesDisabled(bool disabled);
    virtual void SetMessageCharacter(Character *character);
    virtual void SetHpGaugeEnabled(BOOL enabled);
    virtual void SetHpGaugeShowNowRequested(bool requested);
    virtual void SetMenuSaveEnabled(bool enabled);
    virtual BOOL IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 playerIndex, s32 amount, bool showsEffect);
    virtual BOOL IsHealDone(s32 playerIndex);
    virtual void SetRestartScript(s32 playerIndex);
    virtual void StartScriptThread(s32 playerIndex, s32 script, Character *owner);
    virtual void QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority);
    virtual BOOL RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 flag);
    virtual s32 GetReleaseCount(s32 playerIndex);
    virtual void RequestRecall(s32 playerIndex);
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    virtual void StartDrag(s32 index);
    virtual void SetHoldAfterDrag(s32 playerIndex, u8 holdAfterDrag);
    virtual void StopDrag(s32 playerIndex);
    virtual void FinishDrag(s32 playerIndex);
    virtual void SetDragLocked(s32 playerIndex, BOOL isLocked);
    virtual void SetDragStartPoint(s32 playerIndex, Vec3 *point);
    virtual void SetDragEndPoint(s32 playerIndex, Vec3 *point);
    virtual void DrawDrag(s32 playerIndex);
    virtual void NopAfterPlayerTouch(s32 player);
    virtual void SetDragHidden(s32 playerIndex, BOOL isHidden);
    virtual s32 OnTouchPressed(s32 inputIndex, ScreenPoint *touchPos, TPTarget *touched);
    virtual BOOL OnTouchReleased(s32 inputIndex, TPTarget *touched);
    virtual BOOL OnTouchDown(s32 inputIndex, TPTarget *touched);
    void UpdateHpGaugeSlide();
    void SetHpGaugeShowRequested(BOOL requested);
    void SetHpGaugeHideRequestedByFreeze(BOOL requested);
    void SetHpGaugeHideRequested(BOOL requested);
    void ClearHpGaugeHidden();
    BOOL IsFieldDetailMenuOpen(u8 playerIndex);
    BOOL IsPlayerMenuOpen(u8 playerIndex);
    void ClosePlayerMenu(u8 playerIndex);
    void OpenPlayerMenu(u8 playerIndex, BOOL isOverLimit);
    s32 OpenMenuMiniMap(s32 playerIndex, Map *map);
    s32 OpenPlayerContestMenu(s32 playerIndex);
    BOOL SetFreezeFlag16(BOOL enable);
    BOOL SetFreezeFlag2(BOOL enable);
    BOOL SetFreezeFlag1(BOOL enable);
    BOOL SetFreezeFlag8(BOOL enable, BOOL stopsFollowing);
    void ClearFreezeFlags();
    s32 PlacePartyOnMap(s32 playerIndex, MapRecord *arrivalRecord, Map *map, s32 arrivalKind, BOOL usesArrivalRecord);
    void RequestPlayerMapLoads();
    void ReleasePlayerMaps();
    void ReleasePlayers();
    void ApplyPlayerSaveData(SaveData *saveData);
    void CreatePlayers();
    void ResetPlayerValues(s32 playerIndex);
    void RequestMissionReload(s32 player, s32 mapId);
    BOOL IsMenuRequestDone();
    void UpdateMenuRequest();
    s32 StartTouchWhileOnPartyMap(s32 playerIndex, TPTarget *touched);
    BOOL UpdateTouchWhileInTrial(s32 playerIndex, TPTarget *touched);
    BOOL StopTouchWhileInTrial(s32 playerIndex, TPTarget *touched);
    s32 StartTouchWhileInTrial(s32 playerIndex, TPTarget *touched);
    BOOL StopTouchWhileCapturing(s32 playerIndex, TPTarget *touched);
    BOOL UpdateTouchWhileCapturing(s32 playerIndex, TPTarget *touched);
    s32 StartTouchWhileCapturing(s32 playerIndex, TPTarget *touched);
    BOOL StopTouchWhileHelping(s32 playerIndex, TPTarget *target);
    BOOL UpdateTouchWhileHelping(s32 playerIndex, TPTarget *touched);
    s32 StartTouchWhileHelping(s32 playerIndex, TPTarget *touched);
    BOOL StopTouchWhileIdle(s32 playerIndex, TPTarget *touched);
    BOOL UpdateTouchWhileIdle(s32 playerIndex, TPTarget *touched);
    s32 StartTouchWhileIdle(s32 playerIndex, ScreenPoint *touchPos, TPTarget *touched);

    /* 00c8 */ DataFileCache mDataFileCache;
    /* 00d0 */ MissionState *mMissionState;
    /* 00d4 */ PlayerData mPlayerData;
    /* 00e4 */ MapObjectRecordView mMapObjectRecords;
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
    /* b9ac */ CommonData *mSaveBuffer;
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
