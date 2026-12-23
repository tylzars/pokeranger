#pragma once

#include "types.h"

struct SaveData;
struct ScriptMgr;
struct Unk020f18b4B;

struct MissionState {
    /* 00 */ s32 mMissionId;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Unk020f18b4B *mUnk_10;
    /* 14 */ ScriptMgr *mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ Vec3 mUnk_34;
};

struct Unk0201c46cA {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10;
};

struct Unk02040018E;

MissionState *InitMissionState(MissionState *state, MissionState *request, SaveData *save);
MissionState *ReleaseMissionState(MissionState *state);
void SaveMissionState(MissionState *state, SaveData *save);
s32 DirectionToAngle(s32 direction);
Unk02040018E *CreateMissionMap(MissionState *state);
s32 func_0201c43c(MissionState *a);
void func_0201c424(MissionState *a);

struct MissionInfo {
    /* 00 */ s32 mMapId;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mStartEventId;
    /* 0c */ s32 mStartPointIds[5];
};
