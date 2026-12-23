#pragma once

#include "types.h"

struct SaveData;
struct ScriptMgr;
struct MissionDataView;
struct MissionRequest;
struct AreaTrigger;

struct MissionState {
    MissionState(MissionRequest *request, SaveData *save);
    ~MissionState();
    s32 GetMissionId();
    BOOL AreTriggerConditionsMet(AreaTrigger *trigger);

    /* 00 */ s32 mMissionId;
    /* 04 */ s32 mMissionInfoIndex;
    /* 08 */ s32 mMapId;
    /* 0c */ u8 mIsFreeMode;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ MissionDataView *mLoadedData;
    /* 14 */ ScriptMgr *mScriptMgr;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mRestartScriptId;
    /* 28 */ s32 mRestartMessageId;
    /* 2c */ s32 mMoveEventId;
    /* 30 */ s32 mMoveEventDistance;
    /* 34 */ Vec3 mMoveStartPosition;
};

class Map;

extern MissionState *gMissionState;

void SaveMissionState(MissionState *state, SaveData *save);
s32 DirectionToAngle(s32 direction);
Map *CreateMissionMap(MissionState *state);
s32 GetMissionSoundSeqId(MissionState *state);
void UpdateMissionScripts(MissionState *state);

struct MissionInfo {
    /* 00 */ s32 mMapId;
    /* 04 */ s32 mSoundSeqId;
    /* 08 */ s32 mStartEventId;
    /* 0c */ s32 mStartPointIds[5];
};
