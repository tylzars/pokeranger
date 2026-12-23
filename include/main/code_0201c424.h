#pragma once

#include "types.h"

struct SaveData;
struct ScriptMgr;
struct Unk020f18b4B;

struct MissionState {
    /* 00 */ s32 mMissionId;
    /* 04 */ s32 mMissionInfoIndex;
    /* 08 */ s32 mMapId;
    /* 0c */ u8 mIsFreeMode;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Unk020f18b4B *mLoadedData;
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

struct Unk0201c46cA {
    /* 00 */ s32 mMapId;
    /* 04 */ u16 mMapMissionId;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUpdateMode;
    /* 0c */ u8 mReusesLoadedMap;
    /* 0d */ u8 mIsFreeMode;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mIsCompe;
    /* 10 */ u8 mUsesCommonEntry;
};

class Map;

MissionState *InitMissionState(MissionState *state, MissionState *request, SaveData *save);
MissionState *ReleaseMissionState(MissionState *state);
void SaveMissionState(MissionState *state, SaveData *save);
s32 DirectionToAngle(s32 direction);
Map *CreateMissionMap(MissionState *state);
s32 func_0201c43c(MissionState *a);
void UpdateMissionScripts(MissionState *state);

struct MissionInfo {
    /* 00 */ s32 mMapId;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mStartEventId;
    /* 0c */ s32 mStartPointIds[5];
};
