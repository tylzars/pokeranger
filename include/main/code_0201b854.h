#pragma once

#include "types.h"
#include "main/code_0201c184.h"

struct MissionState;
struct Unk02003260A;
struct MissionData;
class Map;

struct SavedVariablesView {
    /* 0x0000 */ u8 pad_0000[0x1544];
    /* 0x1544 */ u32 mVariables[32];
    /* 0x15c4 */ u32 mUnk_15c4[32];
};

#define AREA_TRIGGER_INSIDE 1
#define AREA_TRIGGER_LEAVE 2
// mKind values of an area trigger
#define AREA_TRIGGER_ENTER 0
#define AREA_TRIGGER_TOUCH 3
struct AreaTrigger {
    /* 0x00 */ s32 mEventId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mKind;
    /* 0x08 */ s32 mCorners[8];
    /* 0x28 */ Condition mFirstCondition;
    /* 0x34 */ Condition mSecondCondition;
    /* 0x40 */ Condition mThirdCondition;
    /* 0x4c */ Condition mFourthCondition;
};

struct MapRecord;

void DeleteDeliveryMission(MissionData *missionData);
void UnloadMissionFile(MissionData *missionData);
MissionData *ReleaseMissionData(MissionData *missionData);
MissionData *InitMissionData(MissionData *missionData);
void CopyMissionVariablesFromSaveData(MissionData *missionData, SavedVariablesView *save);
void ClearMissionVariables(MissionData *missionData);
Vec3 FindStartPosition(Map *map);
s32 CheckTouchTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *position);
s32 CheckMoveTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *oldPos, Vec3 *newPos, s32 fire);
BOOL AreTriggerConditionsMet(void *missionState, AreaTrigger *trigger);
