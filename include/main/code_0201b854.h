#pragma once

#include "types.h"
#include "main/code_0201c184.h"

struct MissionState;
struct Unk02003260A;
struct MissionData;
class Unk02040018E;

struct Unk0201b854A {
    /* 0x0000 */ u8 pad_0000[0x1544];
    /* 0x1544 */ u32 mUnk_1544[32];
    /* 0x15c4 */ u32 mUnk_15c4[32];
};

#define AREA_TRIGGER_INSIDE 1
#define AREA_TRIGGER_LEAVE 2
// mKind values of an area trigger
#define AREA_TRIGGER_ENTER 0
struct AreaTrigger {
    /* 0x00 */ s32 mEventId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mKind;
    /* 0x08 */ s32 mCorners[8];
    /* 0x28 */ Condition mUnk_28;
    /* 0x34 */ Condition mUnk_34;
    /* 0x40 */ Condition mUnk_40;
    /* 0x4c */ Condition mUnk_4c;
};

struct Unk02056854B;

struct Unk0201b854G {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ Unk02056854B *mUnk_14;
    /* 0x18 */ s32 mUnk_18;
};

void DeleteDeliveryMission(MissionData *missionData);
void UnloadMissionFile(MissionData *missionData);
MissionData *ReleaseMissionData(MissionData *missionData);
MissionData *InitMissionData(MissionData *missionData);
void CopyMissionVariablesFromSaveData(MissionData *missionData, Unk0201b854A *save);
void ClearMissionVariables(MissionData *missionData);
Vec3 FindStartPosition(Unk02040018E *map);
s32 func_0201bc7c(MissionState *a, s32 playerIndex, Unk02040018E *map, Vec3 *position);
s32 CheckMoveTriggers(MissionState *a, s32 playerIndex, Unk02040018E *map, Vec3 *oldPos, Vec3 *newPos, s32 fire);
BOOL AreTriggerConditionsMet(void *a, AreaTrigger *trigger);
