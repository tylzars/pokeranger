#pragma once

#include "types.h"
#include "main/code_0202aab8.h"
#include "main/code_02090c28.h"
#include "main/code_02029640.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"
#include "main/code_0202ac88.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201d4e4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020b6508.h"
#include "main/code_020a5c54.h"
#include "main/code_0201a5c8.h"
#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
#include "main/code_0201e754.h"
#include "main/code_0201b174.h"
#include "code_020c22f0.h"
#include "registers.h"

extern "C" char SDK_OVERLAY_OV014_ID[];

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
struct SaveData;
struct TrialParams;
struct Unk020346f0F;
struct CaptureResults;
struct CompeResult;
class MapCamera;
class Pokemon;
struct ModeBank;
struct TrialTableEntry;
struct TrialGroup;
struct TrialSummary;
class Mode;
class CaptureRequest;

void QueueClearVideoMemory(ModeBank &bank);

void QueueDisableVramBanks(ModeBank *bank);

struct Unk0201e330 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mMapId;
    /* 0c */ u8 mIsFreeMode;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

void SetupGameForMission(void *unused, s32 missionId);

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
class ModeBase {
public:
    ModeBase();
    s32 NopModeBaseIndexedMapChange();
    virtual s32 SetPlayerDragVisible(s32 b, u8 c);
    virtual s32 SetPlayerPriorityLimit(s32 b, s32 c);
    virtual void RequestMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 b, s32 c);
    virtual void FinishAndStartMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual BOOL RequestMemberAsk(s32 a, u32 b, s32 c);
    virtual BOOL StartSoloAction(s32 a, s32 b);
    virtual BOOL RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex);
    virtual BOOL RequestMapChangeByName(s32 a, s32 b, const char *c, s32 d);
    virtual BOOL RequestMapChangeWithCharacter(s32 a, s32 b, Character *c, bool d, u8 e);
    virtual BOOL RequestIndexedMapChange(s32 a, s32 b, s32 c, bool d);
    virtual BOOL RequestMapChangeWithArrival(s32 a, s32 b, const char *c, s32 d);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 a, s32 b, s32 c);
    virtual BOOL RequestCompe(s32 a, s32 b);
    virtual BOOL CancelCompe(s32 a);
    virtual BOOL IsCompeRunning(s32 a);
    virtual s32 GetCompeScore(s32 a);
    virtual s32 GetCompeTimer(s32 a);
    virtual s32 IsKeepingBestResults(s32 a);
    virtual s32 GetTrialScore(s32 a);
    virtual void AddTrialScore(s32 a, s32 b);
    virtual s32 GetTrialRemovedCount(s32 a);
    virtual s32 GetPlayerTrialTime(s32 a);
    virtual void NopModeBase(s32 a, s32 b);
    virtual BOOL StartTalk(s32 playerIndex, s32 messageId, Character *character);
    virtual BOOL AddMessagePair(s32 a, Pokemon *b, Pokemon *c);
    virtual BOOL SetHelpMessage(s32 a, s32 b, Character *c, Character *d, Character *e);
    virtual BOOL SetHelpDoneScript(s32 a, s32 b);
    virtual BOOL RequestMenuOpen(s32 a, s32 b);
    virtual BOOL StopMenuTint(s32 a);
    virtual void SetMenuBlocked(s32 a, bool b);
    virtual BOOL RequestReload(s32 a);
    virtual BOOL ShowCharacterInMenu(s32 a, Character *b);
    virtual BOOL OpenPlayerCaptureMenu(s32 a);
    virtual BOOL OpenPlayerNoteTapMenu(s32 a);
    virtual BOOL CloseLocalMenu(s32 a);
    virtual BOOL SetupCaptureMenuButtons(s32 a);
    virtual BOOL SetMenuItem19Enabled(s32 a, s32 b);
    virtual BOOL SetMenuItem18Enabled(s32 a, s32 b);
    virtual BOOL SetCaptureMenuLocked(s32 a, s32 b);
    virtual BOOL SetEnabledFlag1(s32 a);
    virtual BOOL SetEnabledFlag2(s32 a);
    virtual BOOL SetEnabledFlag4(s32 a);
    virtual BOOL SetFreezeFlag4(s32 a);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *a, Character *b);
    virtual BOOL TryRequestCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL ForceCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL RequestCapture(CaptureRequest *b);
    virtual CaptureResults *GetCaptureResult(s32 a);
    virtual BOOL RequestTrial(TrialParams *b);
    virtual Unk020346f0F *GetTrialResult(s32 a);
    virtual CompeResult *GetCompeResult(s32 a);
    virtual void RequestTelop(s32 a, s32 b);
    virtual BOOL IsTelopDone(s32 a);
    virtual void RequestMissionClearTelop(s32 a, s32 b);
    virtual void RequestItem(s32 a, s32 b);
    virtual void RequestEffects(s32 a, s32 b);
    virtual BOOL IsIdle(s32 a);
    virtual BOOL IsCaptureRequested(s32 a);
    virtual BOOL IsTrialRequested(s32 a);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 a);
    virtual void SetCaptureEndScript(s32 a, s32 b, bool c);
    virtual s32 GetCaptureEndScript(s32 a);
    virtual void SetIdleScript(s32 a, s32 b, s32 c, bool d);
    virtual s32 GetIdleScript(s32 a);
    virtual void SetDelayedScript(s32 a, s32 b, s32 c);
    virtual s32 GetDelayedScript(s32 a);
    virtual void SetMenuCloseScript(s32 a, s32 b);
    virtual void SetCaptureBlockScript(s32 a, s32 b);
    virtual BOOL PickLineupPokemon(s32 a, Pokemon *b);
    virtual BOOL AddUsedPokemon(s32 a, Pokemon *b, s32 c);
    virtual BOOL func_v78(s32 a, Pokemon *b);
    virtual BOOL func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void RequestCaptureEnd(s32 a);
    virtual void SetOverrideSoundSeq(s32 a, s32 b);
    virtual void SetBaseSoundSeq(s32 a, s32 b);
    virtual void StartSoundSeqById(s32 a, s32 b);
    virtual void StopCurrentSoundSeq(s32 a);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 a, u32 b);
    virtual s32 GetCaptureTime(s32 a);
    virtual BOOL IsCaptureTimed(s32 a);
    virtual BOOL IsPointOnCaptureMenu(s32 a, s32 b);
    virtual void StartScreenTelop(s32 a, s32 b);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 playerIndex);
    virtual void ResetCameraToPlayer(s32 a, s32 b);
    virtual BOOL RequestSave(s32 b, s32 c);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *b);
    virtual void RequestStaffroll(s32 a);
    virtual void SetMenuOpenMode(s32 a);
    virtual void SetTouchDragDisabled(bool a);
    virtual void SetMessagesDisabled(bool a);
    virtual void SetMessageCharacter(Character *a);
    virtual void SetHpGaugeEnabled(u8 enabled);
    virtual void SetHpGaugeShowNowRequested(bool a);
    virtual void SetMenuSaveEnabled(bool a);
    virtual u8 IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 a, s32 b, bool c);
    virtual BOOL IsHealDone(s32 a);
    virtual void SetRestartScript(s32 a);
    virtual void StartScriptThread(s32 playerIndex, s32 script, Character *owner);
    virtual void func_v112(s32 playerIndex, s32 script, Character *owner, u8 lowPriority);
    virtual BOOL RequestMenu(s32 b, s32 c, s32 d, s32 e);
    virtual s32 GetReleaseCount(s32 b);
    virtual void RequestRecall(s32 playerIndex);

    /* 04 */ s32 mSoundSeqId;
};

#include "main/code_0201f034.h"
#include "main/code_0206672c.h"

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
    Factory(F **p) {
        *p = (F *) this;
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
    virtual s32 SetPlayerDragVisible(s32 b, u8 c);
    virtual void RequestMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 b, s32 c);
    virtual void FinishAndStartMission(s32 missionId, s32 missionInfoIndex);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual BOOL RequestMemberAsk(s32 a, u32 b, s32 c);
    virtual BOOL StartSoloAction(s32 a, s32 b);
    virtual BOOL RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex);
    virtual BOOL RequestMapChangeByName(s32 a, s32 b, const char *c, s32 d);
    virtual BOOL RequestMapChangeWithCharacter(s32 a, s32 b, Character *c, bool d, u8 e);
    virtual BOOL RequestIndexedMapChange(s32 a, s32 b, s32 c, bool d);
    virtual BOOL RequestMapChangeWithArrival(s32 a, s32 b, const char *c, s32 d);
    virtual BOOL RequestIndexedMapChangeNoScript(s32 a, s32 b, s32 c);
    virtual BOOL RequestCompe(s32 a, s32 b);
    virtual BOOL CancelCompe(s32 a);
    virtual BOOL IsCompeRunning(s32 a);
    virtual s32 GetCompeScore(s32 a);
    virtual s32 GetCompeTimer(s32 a);
    virtual s32 IsKeepingBestResults(s32 a);
    virtual s32 GetTrialScore(s32 a);
    virtual void AddTrialScore(s32 a, s32 b);
    virtual s32 GetTrialRemovedCount(s32 a);
    virtual s32 GetPlayerTrialTime(s32 a);
    virtual void NopModeBase(s32 a, s32 b);
    virtual BOOL StartTalk(s32 playerIndex, s32 messageId, Character *character);
    virtual BOOL AddMessagePair(s32 a, Pokemon *b, Pokemon *c);
    virtual BOOL SetHelpMessage(s32 a, s32 b, Character *c, Character *d, Character *e);
    virtual BOOL SetHelpDoneScript(s32 a, s32 b);
    virtual BOOL RequestMenuOpen(s32 a, s32 b);
    virtual BOOL StopMenuTint(s32 a);
    virtual void SetMenuBlocked(s32 a, bool b);
    virtual BOOL RequestReload(s32 a);
    virtual BOOL ShowCharacterInMenu(s32 a, Character *b);
    virtual BOOL OpenPlayerCaptureMenu(s32 a);
    virtual BOOL OpenPlayerNoteTapMenu(s32 a);
    virtual BOOL CloseLocalMenu(s32 a);
    virtual BOOL SetupCaptureMenuButtons(s32 a);
    virtual BOOL SetMenuItem19Enabled(s32 a, s32 b);
    virtual BOOL SetMenuItem18Enabled(s32 a, s32 b);
    virtual BOOL SetCaptureMenuLocked(s32 a, s32 b);
    virtual BOOL SetEnabledFlag1(s32 a);
    virtual BOOL SetEnabledFlag2(s32 a);
    virtual BOOL SetEnabledFlag4(s32 a);
    virtual BOOL SetFreezeFlag4(s32 a);
    virtual CaptureRequest MakeCaptureRequest(const Vec3 *a, Character *b);
    virtual BOOL TryRequestCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL ForceCaptureAt(s32 b, Vec3 *c, Character *d);
    virtual BOOL RequestCapture(CaptureRequest *b);
    virtual CaptureResults *GetCaptureResult(s32 a);
    virtual BOOL RequestTrial(TrialParams *b);
    virtual Unk020346f0F *GetTrialResult(s32 a);
    virtual CompeResult *GetCompeResult(s32 a);
    virtual void RequestTelop(s32 a, s32 b);
    virtual BOOL IsTelopDone(s32 a);
    virtual void RequestMissionClearTelop(s32 a, s32 b);
    virtual void RequestItem(s32 a, s32 b);
    virtual void RequestEffects(s32 a, s32 b);
    virtual BOOL IsIdle(s32 a);
    virtual BOOL IsCaptureRequested(s32 a);
    virtual BOOL IsTrialRequested(s32 a);
    virtual BOOL IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 a);
    virtual void SetCaptureEndScript(s32 a, s32 b, bool c);
    virtual s32 GetCaptureEndScript(s32 a);
    virtual void SetIdleScript(s32 a, s32 b, s32 c, bool d);
    virtual s32 GetIdleScript(s32 a);
    virtual void SetDelayedScript(s32 a, s32 b, s32 c);
    virtual s32 GetDelayedScript(s32 a);
    virtual void SetMenuCloseScript(s32 a, s32 b);
    virtual void SetCaptureBlockScript(s32 a, s32 b);
    virtual BOOL PickLineupPokemon(s32 a, Pokemon *b);
    virtual BOOL AddUsedPokemon(s32 a, Pokemon *b, s32 c);
    virtual BOOL func_v78(s32 a, Pokemon *b);
    virtual BOOL func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void RequestCaptureEnd(s32 a);
    virtual void SetOverrideSoundSeq(s32 a, s32 b);
    virtual void SetBaseSoundSeq(s32 a, s32 b);
    virtual void StartSoundSeqById(s32 a, s32 b);
    virtual void StopCurrentSoundSeq(s32 a);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 a, u32 b);
    virtual s32 GetCaptureTime(s32 a);
    virtual BOOL IsCaptureTimed(s32 a);
    virtual BOOL IsPointOnCaptureMenu(s32 a, s32 b);
    virtual void StartScreenTelop(s32 a, s32 b);
    virtual BOOL IsScreenTelopDone();
    virtual MapCamera *GetCamera(s32 playerIndex);
    virtual void ResetCameraToPlayer(s32 a, s32 b);
    virtual BOOL RequestSave(s32 b, s32 c);
    virtual BOOL IsSaveDone();
    virtual void FillSaveData(SaveData *b);
    virtual void RequestStaffroll(s32 a);
    virtual void SetMenuOpenMode(s32 a);
    virtual void SetTouchDragDisabled(bool a);
    virtual void SetMessagesDisabled(bool a);
    virtual void SetMessageCharacter(Character *a);
    virtual void SetHpGaugeEnabled(u8 a);
    virtual void SetHpGaugeShowNowRequested(bool a);
    virtual void SetMenuSaveEnabled(bool a);
    virtual u8 IsMenuSaveEnabled();
    virtual void AddHealAmount(s32 a, s32 b, bool c);
    virtual BOOL IsHealDone(s32 a);
    virtual void SetRestartScript(s32 a);
    virtual void StartScriptThread(s32 b, s32 c, Character *d);
    virtual void func_v112(s32 playerIndex, s32 script, Character *owner, u8 lowPriority);
    virtual BOOL RequestMenu(s32 b, s32 c, s32 d, s32 e);
    virtual s32 GetReleaseCount(s32 b);
    virtual void RequestRecall(s32 b);
    virtual ~ModeMgr();
    void Update();
    s32 SetMenuPriorityLimitRaised(s32 a, s32 b);
    s32 SetAllPriorityLimitsRaised(s32 a);
    s32 SetPlayerPriorityLimitRaised(s32 a, s32 b);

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
