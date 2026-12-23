#pragma once

#include "types.h"

// Results of LoadRequestedMission and LoadMissionFile
#define MISSION_LOAD_NONE 0
#define MISSION_LOAD_OK 1
#define MISSION_LOAD_FAILED 2
#define MISSION_LOAD_SAVE_UNUSABLE 3
struct ScenarioListEntry;
struct MissionDataView;
struct CharacterSpawn;

struct CharacterSpawnFormat0 {
    /* 00 */ u32 mPlayerId;
    /* 04 */ u32 mMapId;
    /* 08 */ u32 mX;
    /* 0c */ u32 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ u32 mScriptId;
    /* 20 */ u32 mConditionWords[4][3];
};

struct CharacterSpawnFormat1 {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mSpecies;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mSpawnCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u32 mTalkScriptId;
    /* 1c */ u32 mScriptId;
    /* 20 */ u32 mConditionWords[4][3];
};

struct CharacterSpawnFormat2 {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mSpecies;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mSpawnCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u32 mAltTalkMessageId;
    /* 1c */ u32 mTalkScriptId;
    /* 20 */ u32 mScriptId;
    /* 24 */ u32 mConditionWords[4][3];
};

struct MissionData {
    MissionData();
    ~MissionData();
    s32 GetMapMissionId(s32 missionId);
    BOOL IsMissionNonFreeBySecondFlag();
    BOOL IsMissionNonFreeByIdOrFirstFlag();

    /* 000 */ s16 mMissionId;
    /* 002 */ s16 mRequestedId;
    /* 004 */ u32 mVariables[32];
    /* 084 */ u32 mPlayerVariables[1][32];
    /* 104 */ u8 *mMissionInfo;
    /* 108 */ u8 *mMapEvents;
    /* 10c */ u8 *mYakuMessages;
    /* 110 */ u8 *mMissionTricks;
    /* 114 */ u8 *mMissionScores;
    /* 118 */ u8 *mPointList;
    /* 11c */ u8 *mEventList;
    /* 120 */ u8 *mNpcList;
    /* 124 */ u8 *mNpcParams;
    /* 128 */ u16 mMissionTrickCount;
    /* 12a */ u16 mMissionScoreCount;
    /* 12c */ u16 mEventCount;
    /* 12e */ u16 mMapEventCount;
    /* 130 */ u16 mYakuMessageCount;
    /* 132 */ u16 mNpcCount;
    /* 134 */ MissionDataView *mLoadedData;
    /* 138 */ u8 *mMissionFile;
    /* 13c */ CharacterSpawn *mConvertedNpcList;
    /* 140 */ u8 *mScenarioFile;
    /* 144 */ ScenarioListEntry *mScenarioList;
    /* 148 */ s32 mMissionMax;
    /* 14c */ u8 *mScriptData;
    /* 150 */ u8 *mParamData;
    /* 154 */ u8 *mMessages;
    /* 158 */ u32 mScriptDataSize;
    /* 15c */ u32 mParamDataSize;
    /* 160 */ u32 mUnk_160;
    /* 164 */ char mFilePath[0x40];
    /* 1a4 */ char mScriptFilePath[0x40];
    /* 1e4 */ char mParamFilePath[1];
};

s32 LoadMissionFile(MissionData *missionData);

#include "Mission/mission_condition.h"

// a map event that matches every record or exit
#define MAP_EVENT_ANY -2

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
    /* 0x02 */ u16 mSpawnCharacterIdOrSpecies;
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
