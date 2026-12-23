#pragma once

#include "types.h"
#include "Sprite/obj_mgr.h"
#include "Yakumono/yakumono_csv.h"
#include "Sprite/obj_matrix.h"
#include "Graphics/obj_chars_vram_mgr.h"
#include "Graphics/obj_palette_vram_mgr.h"
#include "Memory/region_allocator.h"
#include "Memory/range_allocator.h"
#include "Graphics/bg_handle.h"
#include "Graphics/screen_fade.h"
#include "Graphics/call_queue.h"
#include "Sound/waza_sound.h"
#include "Save/play_stats.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Sound/mode_sound_load.h"
#include "Mission/mission_data.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "registers.h"

#define ARRIVAL_KIND_FALL 1
// Telop numbers passed to StartScreenTelop
#define TELOP_ID_NONE 0
#define TELOP_ID_MISSION_CLEAR 6
#define TELOP_ID_CLASSUP 7
#define TELOP_ID_COUNTDOWN 1
#define TELOP_ID_TIME_UP 5
#define TELOP_ID_ROUND 8
#define TELOP_ID_COUNTDOWN_END 9
#define TELOP_ID_FAILURE_TIME 10
#define TELOP_ID_FAILURE 11
#define TELOP_ID_SUCCESS 12
#define TELOP_ID_LEVEL_UP 13
#define TELOP_ID_LEVEL_MAX 14
extern "C" char SDK_OVERLAY_OV014_ID[];

extern "C" char SDK_OVERLAY_OV015_ID[];

extern "C" char SDK_OVERLAY_OV013_ID[];

extern "C" char SDK_OVERLAY_OV012_ID[];

extern "C" char SDK_OVERLAY_OV009_ID[];

extern "C" char SDK_OVERLAY_OV008_ID[];

extern "C" char SDK_OVERLAY_OV011_ID[];

extern "C" char SDK_OVERLAY_OV010_ID[];

extern "C" char SDK_OVERLAY_OV001_ID[];

extern "C" char SDK_OVERLAY_OV006_ID[];

extern "C" char SDK_OVERLAY_OV007_ID[];

extern "C" char SDK_OVERLAY_OV005_ID[];

extern "C" char SDK_OVERLAY_OV002_ID[];

extern "C" char SDK_OVERLAY_OV000_ID[];

class Character;
struct TrialParams;
struct TrialResult;
struct CaptureResults;
struct CompeResult;
class Pokemon;
struct ModeBank;
struct TrialTableEntry;
struct TrialGroup;
struct TrialSummary;
class Mode;
class CaptureRequest;

void QueueClearVideoMemory(ModeBank &bank);

void QueueDisableVramBanks(ModeBank *bank);

typedef struct MicrophoneHistory {
    MicrophoneHistory();
    ~MicrophoneHistory();
    /* 00 */ u8 mLevels[0x1e];
    /* 1e */ u8 mLevelChanges[0x1e];
    /* 3c */ u32 mLastQueryVBlank;
    /* 40 */ u32 mWriteIndex;
    /* 44 */ u32 mLevelSum;
    /* 48 */ u32 mPeakLevel;
    /* 4c */ u8 mSumsValid;
    /* 4d */ u8 mMicrophoneDisabled;
} MicrophoneHistory;

typedef struct TrialData {
    TrialData();
    ~TrialData();
    /* 00 */ s32 mTrialCount;
    /* 04 */ s32 mGroupIdLimit;
    /* 08 */ void *mFile;
    /* 0c */ TrialTableEntry *mTable;
    /* 10 */ TrialSummary *mSummaries;
    /* 14 */ TrialGroup *mGroups;
} TrialData;

// Third argument of AddUsedPokemon: whether the lineup entry is a party member.
#define LINEUP_ENTRY_MEMBER 1
#define LINEUP_ENTRY_NOT_MEMBER 2
// request values of RequestMenu in the field mode
#define FIELD_MENU_REQUEST_NONE 0
#define FIELD_MENU_REQUEST_POKEMON_CHANGE 2
#define FIELD_MENU_REQUEST_PLAYER_NO_MENU 3
#define FIELD_MENU_REQUEST_POKEMON 5
#define FIELD_MENU_REQUEST_HIDDEN_POKEMON 6
#define FIELD_MENU_REQUEST_PARTY_POKEMON 7
#define FIELD_MENU_REQUEST_YAKUMONO 8
#define FIELD_MENU_REQUEST_CLOSE 9
#define FIELD_MENU_REQUEST_PLAYER 10
#define FIELD_MENU_REQUEST_POKEMON_FROM_MAP 11
class ModeBase {
public:
    ModeBase();
    s32 NopModeBaseIndexedMapChange();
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
    virtual BOOL RequestMemberAsk(s32 player, u32 memberIndex, BOOL enabled);
    virtual BOOL StartSoloAction(s32 player, s32 memberIndex);
    virtual BOOL RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex);
    virtual BOOL RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind);
    virtual BOOL RequestMapChangeWithCharacter(s32 player, s32 mapId, Character *character, bool fades,
                                               u8 isolatesCharacter);
    virtual BOOL RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord);
    virtual BOOL RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex);
    virtual BOOL RequestCompe(s32 player, s32 scriptId);
    virtual BOOL CancelCompe(s32 player);
    virtual BOOL IsCompeRunning(s32 player);
    virtual s32 GetCompeScore(s32 player);
    virtual s32 GetCompeTimer(s32 player);
    virtual BOOL IsKeepingBestResults(s32 player);
    virtual s32 GetTrialScore(s32 player);
    virtual void AddTrialScore(s32 player, s32 score);
    virtual s32 GetTrialRemovedCount(s32 player);
    virtual s32 GetPlayerTrialTime(s32 player);
    virtual void NopModeBase(s32 player, s32 unused);
    virtual BOOL StartTalk(s32 playerIndex, s32 messageId, Character *character);
    virtual BOOL AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter);
    virtual BOOL SetHelpMessage(s32 player, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                                Character *thirdCharacter);
    virtual BOOL SetHelpDoneScript(s32 player, s32 scriptId);
    virtual BOOL RequestMenuOpen(s32 player, BOOL open);
    virtual BOOL StopMenuTint(s32 player);
    virtual void SetMenuBlocked(s32 player, bool blocked);
    virtual BOOL RequestReload(s32 player);
    virtual BOOL ShowCharacterInMenu(s32 player, Character *character);
    virtual BOOL OpenPlayerCaptureMenu(s32 player);
    virtual BOOL OpenPlayerNoteTapMenu(s32 player);
    virtual BOOL CloseLocalMenu(s32 player);
    virtual BOOL SetupCaptureMenuButtons(s32 player);
    virtual BOOL SetMenuItem19Enabled(s32 player, BOOL enabled);
    virtual BOOL SetMenuItem18Enabled(s32 player, BOOL enabled);
    virtual BOOL SetCaptureMenuLocked(s32 player, BOOL locked);
    virtual BOOL SetEnabledFlag1(BOOL enabled);
    virtual BOOL SetEnabledFlag2(BOOL enabled);
    virtual BOOL SetEnabledFlag4(BOOL enabled);
    virtual BOOL SetFreezeFlag4(BOOL frozen);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *pos, Character *character);
    virtual BOOL TryRequestCaptureAt(s32 player, Vec3 *position, Character *character);
    virtual BOOL ForceCaptureAt(s32 player, Vec3 *position, Character *character);
    virtual BOOL RequestCapture(CaptureRequest *request);
    virtual CaptureResults *GetCaptureResult(s32 player);
    virtual BOOL RequestTrial(TrialParams *params);
    virtual TrialResult *GetTrialResult(s32 player);
    virtual CompeResult *GetCompeResult(s32 player);
    virtual void RequestTelop(s32 player, s32 telopCode);
    virtual BOOL IsTelopDone(s32 player);
    virtual void RequestMissionClearTelop(s32 player, BOOL requested);
    virtual void RequestItem(s32 player, s32 itemKind);
    virtual void RequestEffects(s32 player, s32 effectCount);
    virtual BOOL IsIdle(s32 player);
    virtual BOOL IsCaptureRequested(s32 player);
    virtual BOOL IsTrialRequested(s32 player);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 player);
    virtual void SetCaptureEndScript(s32 player, s32 scriptId, bool keepsScript);
    virtual s32 GetCaptureEndScript(s32 player);
    virtual void SetIdleScript(s32 player, s32 scriptId, s32 delayFrames, bool cancelsOnMove);
    virtual s32 GetIdleScript(s32 player);
    virtual void SetDelayedScript(s32 player, s32 scriptId, s32 delayFrames);
    virtual s32 GetDelayedScript(s32 player);
    virtual void SetMenuCloseScript(s32 player, s32 scriptId);
    virtual void SetCaptureBlockScript(s32 player, s32 scriptId);
    virtual BOOL PickLineupPokemon(s32 player, Pokemon *character);
    virtual BOOL AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind);
    virtual BOOL ShowMenuCapturePokemon(s32 player, Pokemon *character);
    virtual BOOL HideMenuCapturePokemon(s32 player);
    virtual void RequestLineupToggle(s32 player);
    virtual void RequestCaptureEnd(s32 player);
    virtual void SetOverrideSoundSeq(s32 groupNo, s32 seqNo);
    virtual void SetBaseSoundSeq(s32 groupNo, s32 seqNo);
    virtual void StartSoundSeqById(s32 seqId, s32 fadeFrames);
    virtual void StopCurrentSoundSeq(s32 fadeFrames);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 player, u32 memberIndex);
    virtual s32 GetCaptureTime(s32 player);
    virtual BOOL IsCaptureTimed(s32 player);
    virtual BOOL IsPointOnCaptureMenu(s32 x, s32 y);
    virtual void StartScreenTelop(s32 rowId, s32 variant);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 playerIndex);
    virtual void ResetCameraToPlayer(s32 player, s32 frames);
    virtual BOOL RequestSave(s32 saveKind, s32 saveArgument);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *save);
    virtual void RequestStaffroll(s32 player);
    virtual void SetMenuOpenMode(s32 openMode);
    virtual void SetTouchDragDisabled(bool disabled);
    virtual void SetMessagesDisabled(bool disabled);
    virtual void SetMessageCharacter(Character *character);
    virtual void SetHpGaugeEnabled(BOOL enabled);
    virtual void SetHpGaugeShowNowRequested(bool requested);
    virtual void SetMenuSaveEnabled(bool value);
    virtual BOOL IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 player, s32 amount, bool showsEffect);
    virtual BOOL IsHealDone(s32 player);
    virtual void SetRestartScript(s32 player);
    virtual void StartScriptThread(s32 playerIndex, s32 script, Character *owner);
    virtual void QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority);
    virtual BOOL RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3);
    virtual s32 GetReleaseCount(s32 player);
    virtual void RequestRecall(s32 playerIndex);

    /* 04 */ s32 mSoundSeqId;
};

#include "Mode/mode_bank.h"
#include "Graphics/line_scroll_mgr.h"

class ModeTitle;
class ModeField;
class ModeNameselect;
class ModeDistselect;
class ModeLetter;
class ModeWarning;
class ModeCopyright;
class ModeTravel;
class ModeStaffroll;
class ModeSaveComplete;
class ModeCheckSystem;
class ModeCommu;
class ModeDictionary;

class FactoryBase {
public:
    virtual Mode *CreateMode() = 0;
    virtual s32 GetOverlayId() = 0;
};

template <class F, class M> class Factory : public FactoryBase {
public:
    Factory(F **factory) {
        *factory = (F *) this;
    }
    virtual Mode *CreateMode();
};

class FactoryModeTitle : public Factory<FactoryModeTitle, ModeTitle> {
public:
    inline FactoryModeTitle();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV000_ID;
    }
};

class FactoryModeField : public Factory<FactoryModeField, ModeField> {
public:
    inline FactoryModeField();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV002_ID;
    }
};

class FactoryModeNameselect : public Factory<FactoryModeNameselect, ModeNameselect> {
public:
    inline FactoryModeNameselect();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV005_ID;
    }
};

class FactoryModeDistselect : public Factory<FactoryModeDistselect, ModeDistselect> {
public:
    inline FactoryModeDistselect();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV007_ID;
    }
};

class FactoryModeLetter : public Factory<FactoryModeLetter, ModeLetter> {
public:
    inline FactoryModeLetter();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV006_ID;
    }
};

class FactoryModeWarning : public Factory<FactoryModeWarning, ModeWarning> {
public:
    inline FactoryModeWarning();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV001_ID;
    }
};

class FactoryModeCopyright : public Factory<FactoryModeCopyright, ModeCopyright> {
public:
    inline FactoryModeCopyright();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV010_ID;
    }
};

class FactoryModeTravel : public Factory<FactoryModeTravel, ModeTravel> {
public:
    inline FactoryModeTravel();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV011_ID;
    }
};

class FactoryModeStaffroll : public Factory<FactoryModeStaffroll, ModeStaffroll> {
public:
    inline FactoryModeStaffroll();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV008_ID;
    }
};

class FactoryModeSaveComplete : public Factory<FactoryModeSaveComplete, ModeSaveComplete> {
public:
    inline FactoryModeSaveComplete();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV009_ID;
    }
};

class FactoryModeCheckSystem : public Factory<FactoryModeCheckSystem, ModeCheckSystem> {
public:
    inline FactoryModeCheckSystem();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV012_ID;
    }
};

class FactoryModeCommu : public Factory<FactoryModeCommu, ModeCommu> {
public:
    inline FactoryModeCommu();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV013_ID;
    }
};

class FactoryModeDictionary : public Factory<FactoryModeDictionary, ModeDictionary> {
public:
    inline FactoryModeDictionary();
    virtual s32 GetOverlayId() {
        return (s32) SDK_OVERLAY_OV014_ID;
    }
};

extern FactoryModeDictionary *gFactoryModeDictionary;
extern FactoryModeCommu *gFactoryModeCommu;
extern FactoryModeCheckSystem *gFactoryModeCheckSystem;
extern FactoryModeSaveComplete *gFactoryModeSaveComplete;
extern FactoryModeStaffroll *gFactoryModeStaffroll;
extern FactoryModeTravel *gFactoryModeTravel;
extern FactoryModeCopyright *gFactoryModeCopyright;
extern FactoryModeWarning *gFactoryModeWarning;
extern FactoryModeLetter *gFactoryModeLetter;
extern FactoryModeDistselect *gFactoryModeDistselect;
extern FactoryModeNameselect *gFactoryModeNameselect;
extern FactoryModeField *gFactoryModeField;
extern FactoryModeTitle *gFactoryModeTitle;

// The object managers of the two screens.
struct ObjMgrPair {
    ObjMgrPair() : mObjMainMgr(0x10000), mObjSubMgr(0x4000) {}

    /* 0000 */ ObjMainMgr mObjMainMgr;
    /* 5a78 */ ObjSubMgr mObjSubMgr;
};

class Mode : public ModeBank, public ModeBase, public ModeFade {
public:
    Mode();
    virtual ~Mode();
    virtual FactoryBase *UpdateMode() = 0;
    virtual void DrawMode();
};

typedef struct LineScrollMgr {
    LineScrollMgr();
    ~LineScrollMgr();
    /* 00 */ u32 mLayerPriority[8];
    /* 20 */ s32 mSplitOffset;
    /* 24 */ u8 mHBlankEnabled;
} LineScrollMgr;

extern LineScrollMgr *gLineScrollMgr;

class ModeMgr : public ModeBase, public ModeFade, public ModeSoundLoad {
public:
    ModeMgr();
    void SetupGameForMission(s32 missionId);
    virtual s32 SetPlayerDragVisible(s32 player, BOOL visible);
    virtual void RequestMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex);
    virtual void FinishAndStartMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual BOOL RequestMemberAsk(s32 player, u32 memberIndex, BOOL enabled);
    virtual BOOL StartSoloAction(s32 player, s32 memberIndex);
    virtual BOOL RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex);
    virtual BOOL RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind);
    virtual BOOL RequestMapChangeWithCharacter(s32 player, s32 mapId, Character *character, bool fades,
                                               u8 isolatesCharacter);
    virtual BOOL RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord);
    virtual BOOL RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex);
    virtual BOOL RequestCompe(s32 player, s32 scriptId);
    virtual BOOL CancelCompe(s32 player);
    virtual BOOL IsCompeRunning(s32 player);
    virtual s32 GetCompeScore(s32 player);
    virtual s32 GetCompeTimer(s32 player);
    virtual BOOL IsKeepingBestResults(s32 player);
    virtual s32 GetTrialScore(s32 player);
    virtual void AddTrialScore(s32 player, s32 score);
    virtual s32 GetTrialRemovedCount(s32 player);
    virtual s32 GetPlayerTrialTime(s32 player);
    virtual void NopModeBase(s32 player, s32 unused);
    virtual BOOL StartTalk(s32 playerIndex, s32 messageId, Character *character);
    virtual BOOL AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter);
    virtual BOOL SetHelpMessage(s32 player, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                                Character *thirdCharacter);
    virtual BOOL SetHelpDoneScript(s32 player, s32 scriptId);
    virtual BOOL RequestMenuOpen(s32 player, BOOL open);
    virtual BOOL StopMenuTint(s32 player);
    virtual void SetMenuBlocked(s32 player, bool blocked);
    virtual BOOL RequestReload(s32 player);
    virtual BOOL ShowCharacterInMenu(s32 player, Character *character);
    virtual BOOL OpenPlayerCaptureMenu(s32 player);
    virtual BOOL OpenPlayerNoteTapMenu(s32 player);
    virtual BOOL CloseLocalMenu(s32 player);
    virtual BOOL SetupCaptureMenuButtons(s32 player);
    virtual BOOL SetMenuItem19Enabled(s32 player, BOOL enabled);
    virtual BOOL SetMenuItem18Enabled(s32 player, BOOL enabled);
    virtual BOOL SetCaptureMenuLocked(s32 player, BOOL locked);
    virtual BOOL SetEnabledFlag1(BOOL enabled);
    virtual BOOL SetEnabledFlag2(BOOL enabled);
    virtual BOOL SetEnabledFlag4(BOOL enabled);
    virtual BOOL SetFreezeFlag4(BOOL frozen);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *pos, Character *character);
    virtual BOOL TryRequestCaptureAt(s32 player, Vec3 *position, Character *character);
    virtual BOOL ForceCaptureAt(s32 player, Vec3 *position, Character *character);
    virtual BOOL RequestCapture(CaptureRequest *request);
    virtual CaptureResults *GetCaptureResult(s32 player);
    virtual BOOL RequestTrial(TrialParams *params);
    virtual TrialResult *GetTrialResult(s32 player);
    virtual CompeResult *GetCompeResult(s32 player);
    virtual void RequestTelop(s32 player, s32 telopCode);
    virtual BOOL IsTelopDone(s32 player);
    virtual void RequestMissionClearTelop(s32 player, BOOL requested);
    virtual void RequestItem(s32 player, s32 itemKind);
    virtual void RequestEffects(s32 player, s32 effectCount);
    virtual BOOL IsIdle(s32 player);
    virtual BOOL IsCaptureRequested(s32 player);
    virtual BOOL IsTrialRequested(s32 player);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 player);
    virtual void SetCaptureEndScript(s32 player, s32 scriptId, bool keepsScript);
    virtual s32 GetCaptureEndScript(s32 player);
    virtual void SetIdleScript(s32 player, s32 scriptId, s32 delayFrames, bool cancelsOnMove);
    virtual s32 GetIdleScript(s32 player);
    virtual void SetDelayedScript(s32 player, s32 scriptId, s32 delayFrames);
    virtual s32 GetDelayedScript(s32 player);
    virtual void SetMenuCloseScript(s32 player, s32 scriptId);
    virtual void SetCaptureBlockScript(s32 player, s32 scriptId);
    virtual BOOL PickLineupPokemon(s32 player, Pokemon *character);
    virtual BOOL AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind);
    virtual BOOL ShowMenuCapturePokemon(s32 player, Pokemon *character);
    virtual BOOL HideMenuCapturePokemon(s32 player);
    virtual void RequestLineupToggle(s32 player);
    virtual void RequestCaptureEnd(s32 player);
    virtual void SetOverrideSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void SetBaseSoundSeq(s32 seqId, s32 fadeFrames);
    virtual void StartSoundSeqById(s32 seqId, s32 fadeFrames);
    virtual void StopCurrentSoundSeq(s32 fadeFrames);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 player, u32 memberIndex);
    virtual s32 GetCaptureTime(s32 player);
    virtual BOOL IsCaptureTimed(s32 player);
    virtual BOOL IsPointOnCaptureMenu(s32 x, s32 y);
    virtual void StartScreenTelop(s32 rowId, s32 variant);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 playerIndex);
    virtual void ResetCameraToPlayer(s32 player, s32 frames);
    virtual BOOL RequestSave(s32 saveKind, s32 saveArgument);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *save);
    virtual void RequestStaffroll(s32 player);
    virtual void SetMenuOpenMode(s32 openMode);
    virtual void SetTouchDragDisabled(bool disabled);
    virtual void SetMessagesDisabled(bool disabled);
    virtual void SetMessageCharacter(Character *character);
    virtual void SetHpGaugeEnabled(BOOL enabled);
    virtual void SetHpGaugeShowNowRequested(bool requested);
    virtual void SetMenuSaveEnabled(bool value);
    virtual BOOL IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 player, s32 amount, bool showsEffect);
    virtual BOOL IsHealDone(s32 player);
    virtual void SetRestartScript(s32 player);
    virtual void StartScriptThread(s32 playerIndex, s32 script, Character *owner);
    virtual void QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority);
    virtual BOOL RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3);
    virtual s32 GetReleaseCount(s32 player);
    virtual void RequestRecall(s32 value);
    virtual ~ModeMgr();
    void Update();
    BOOL SetMenuPriorityLimitRaised(s32 player, BOOL raised);
    BOOL SetAllPriorityLimitsRaised(BOOL raised);
    BOOL SetPlayerPriorityLimitRaised(s32 player, BOOL raised);

    /* 00064 */ Mode *mCurrentMode;
    /* 00068 */ FactoryBase *mCurrentFactory;
    /* 0006c */ FactoryBase *mNextFactory;
    /* 00070 */ BgHandleTable mBgHandleTable;
    /* 00170 */ RegionAllocator mRegionAllocator;
    /* 01030 */ RangeAllocator mRangeAllocator;
    /* 01360 */ ObjMgrPair mObjMgrs;
    /* 0c850 */ WazaSound mWazaSound;
    /* 0c9a4 */ PlayStats mPlayStats;
    /* 0ce6c */ u8 pad_0ce6c[0x30];
    /* 0ce9c */ PokemonDataTable mPokemonDataTable;
    /* 0ceac */ YakumonoCsv mYakumonoCsv;
    /* 0cec0 */ ItemTable mItemTable;
    /* 0ced4 */ TrialData mTrialData;
    /* 0ceec */ LineScrollMgr mLineScrollMgr;
    /* 0cf14 */ MicrophoneHistory mMicrophoneHistory;
    /* 0cf64 */ GameData mGameData;
    /* 143e0 */ MissionData mMissionData;
    /* 145c8 */ u8 pad_145c8[0x3c];
    /* 14604 */ u8 mResetEnabled;
    /* 14605 */ u8 mSleepEnabled;
    /* 14606 */ u8 mPauseTimer;
    /* 14607 */ u8 mPauseDelayTimer;
    /* 14608 */ u8 mPendingPauseFrameCount;
};

void ClearMemoryFast(void *dest, u32 size);
void FillMemoryFast(void *dest, u32 value, u32 size);

extern ModeMgr *gModeMgr;

void RequestFirstFactory(ModeMgr *modeMgr, FactoryBase *factory);
void RequestNextFactory(ModeMgr *modeMgr, FactoryBase *factory);
void CreateModeFactories(ModeMgr *modeMgr);
