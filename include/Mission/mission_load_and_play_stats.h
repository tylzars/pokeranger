#pragma once

#include "types.h"
#include "Mission/mission_condition.h"
// a map event that matches every record or exit
#define MAP_EVENT_ANY -2
#include "Mission/mission_file_load.h"

class Character;
struct SaveData;
struct StoredPlayStats;
struct PlayStats;
struct Yakumono;
struct MissionDataView;
class Character;

struct ScenarioListEntry {
    /* 0x00 */ u8 mName[32];
    /* 0x20 */ u8 mFirstNonFreeFlag;
    /* 0x21 */ u8 mSecondNonFreeFlag;
    /* 0x22 */ u16 pad_22;
    /* 0x24 */ u32 mScenarioNameId;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u16 mMapMissionId;
    /* 0x2c */ char mFileStem[32];
    /* 0x4c */ u16 mMissionInfoIndex;
    /* 0x4e */ u16 pad_4e;
    /* 0x50 */ u32 mTitleId;
    /* 0x54 */ u32 mTextId;
    /* 0x58 */ u32 mPlaceId;
    /* 0x5c */ u16 mClientCharacterIndex;
    /* 0x5e */ u16 pad_5e;
    /* 0x60 */ u32 mClientId;
};

struct YakuMessageEntry {
    /* 0x00 */ u16 mYakumonoId;
    /* 0x02 */ u16 mPokemonId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mMessageId;
    /* 0x08 */ u16 mScriptId;
    /* 0x0a */ u16 mQueuedScriptId;
    /* 0x0c */ u16 mHelpDoneScriptId;
    /* 0x0e */ u16 mSpawnCharacterId;
    /* 0x10 */ Condition mFirstCondition;
    /* 0x1c */ Condition mSecondCondition;
    /* 0x28 */ Condition mThirdCondition;
    /* 0x34 */ Condition mFourthCondition;
};

struct MapEventEntry {
    /* 0x00 */ u16 mMapId;
    /* 0x02 */ u16 mScriptId;
    /* 0x04 */ s16 mArrivalRecordIndex;
    /* 0x06 */ s16 mExitEntryIndex;
    /* 0x08 */ u16 mAllowsMapChange;
    /* 0x0a */ u8 pad_0a[0x2];
    /* 0x0c */ Condition mFirstCondition;
    /* 0x18 */ Condition mSecondCondition;
    /* 0x24 */ Condition mThirdCondition;
    /* 0x30 */ Condition mFourthCondition;
};

void LoadPlayStats(PlayStats *stats, SaveData *save);
void SavePlayStats(PlayStats *stats, SaveData *save);
void ClearStoredPlayStats(StoredPlayStats *stored);
s32 ConvertLineLength(s64 value);
s32 ConvertRiddenDistance(s64 value);
s32 ConvertWalkedDistance(s64 value);

void CopyDeliveriesToScenarioList(MissionData *data);
BOOL DoesMissionPathDiffer(MissionData *data, s32 playerIndex, s32 mapId, s32 newMapId);
s32 GetMissionFilePaths(MissionData *data, s32 playerIndex, s32 mapId, char *path, char *scriptPath, char *paramPath);
s32 FindYakuHelpDoneScriptId(MissionData *data, Yakumono *yakumono);
s32 FindYakuQueuedScriptId(MissionData *data, Character *character);
s32 FindYakuMessageId(MissionData *data, Character *character);
s32 FindYakuScriptId(MissionData *data, Character *character);
BOOL FindMapExitScript(MissionData *data, s32 mapId, s32 exitIndex, u32 *scriptId, u8 *allowsChange);
BOOL FindMapArrivalScript(MissionData *data, s32 mapId, s32 arrivalIndex, u32 *scriptId);
void LoadMapMission(MissionData *data, s32 playerIndex, s32 mapId);
s32 LoadRequestedMission(MissionData *data);
