#include "main/code_0201c424.h"
#include "main/code_0201dba4.h"
#include "main/code_0201c21c.h"
#include "main/code_0201b854.h"
#include "main/code_020b20e8.h"
#include "main/code_02003260.h"
#include "main/code_0209b2f0.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_02003e88.h"
#include "main/code_020147d4.h"
#include "main/code_0201b174.h"
#include "main/code_02047210.h"
#include "main/code_02096248.h"
#include "main/code_0209b0fc.h"
#include "main/code_0201a654.h"
#include "main/code_0200f410.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02056854.h"

MissionState *gMissionState;

#pragma thumb on

// Sets up the state of a starting mission: its script manager and its variables.
MissionState *InitMissionState(MissionState *state, MissionRequest *request, SaveData *save) {
    state->mScriptMgr = NULL;
    state->mUnk_18 = 0;
    state->mUnk_1c = 0;
    state->mUnk_20 = 0;
    state->mRestartScriptId = 0;
    state->mRestartMessageId = 0;
    gMissionState = state;
    state->mLoadedData = NULL;
    state->mMapId = 0;
    state->mUnk_18 = 0x29;
    state->mUnk_1c = 1;
    state->mUnk_20 = 0;
    state->mMoveEventId = 0;
    state->mMissionId = request->mMissionId;
    state->mMissionInfoIndex = request->mMissionInfoIndex;
    state->mMapId = request->mMapId;
    state->mIsFreeMode = request->mIsFreeMode;
    state->mUnk_0d = request->mUnk_0d;
    // Scenario numbers take their mission details from the scenario list.
    if (request->mMissionId >= 0x1000) {
        MissionData *missionData = gMissionData;
        s32 scenarioIndex = request->mMissionId - 0x1000;
        ScenarioListEntry *scenario;
        if (scenarioIndex < 0) {
            scenarioIndex = 0;
        }
        scenario = missionData->mScenarioList + scenarioIndex;
        state->mMissionInfoIndex = scenario->mMissionInfoIndex;
        state->mIsFreeMode = scenario->mFirstNonFreeFlag == 0 && scenario->mSecondNonFreeFlag == 0;
    }
    state->mLoadedData = gMissionData->mLoadedData;
    if (state->mLoadedData != NULL) {
        ScriptMgr *scriptMgr = (ScriptMgr *) ::operator new(0x46c);
        if (scriptMgr != NULL) {
            s16 missionId = gMissionData->mMissionId;
            if (missionId == -1) {
                missionId = 0;
            }
            scriptMgr = InitScriptMgr(scriptMgr, 5, missionId);
        }
        state->mScriptMgr = scriptMgr;
    }
    if (save != NULL && save->mMissionState.mIsWritten != 0) {
        state->mUnk_18 = save->mMissionState.mUnk_14;
        state->mUnk_1c = save->mMissionState.mUnk_18;
        state->mUnk_20 = save->mMissionState.mUnk_1c;
        state->mRestartScriptId = save->mMissionState.mRestartScriptId;
        state->mRestartMessageId = save->mMissionState.mRestartMessageId;
        CopyMissionVariablesFromSaveData(gMissionData, save);
    } else if (state->mIsFreeMode == 0) {
        ClearMissionVariables(gMissionData);
    }
    // Some missions report another mission's number to the script.
    u32 variableMissionId = request->mMissionId;
    switch (request->mMissionId) {
        case 0x1027:
            variableMissionId = 0x1011;
            break;
        case 0x1028:
            variableMissionId = 0x1013;
            break;
        case 0x1029:
            variableMissionId = 0x1014;
            break;
        case 0x102a:
            variableMissionId = 0x1015;
            break;
        case 0x102b:
            variableMissionId = 0x1016;
            break;
        case 0x102c:
            variableMissionId = 0x1017;
            break;
        case 0x102d:
            variableMissionId = 0x1018;
            break;
        case 0x102e:
            variableMissionId = 0x1019;
            break;
        case 0x102f:
            variableMissionId = 0x101a;
            break;
        case 0x1030:
            variableMissionId = 0x101a;
            break;
        case 0x1031:
            variableMissionId = 0x101b;
            break;
        case 0x1032:
            variableMissionId = 0x101c;
            break;
        case 0x1033:
            variableMissionId = 0x101d;
            break;
        case 0x1034:
            variableMissionId = 0x101e;
            break;
    }
    SetVariable(state, 0x1000d5, variableMissionId);
    return state;
}

MissionState *ReleaseMissionState(MissionState *state) {
    ScriptMgr *scriptMgr;
    gMissionState = NULL;
    scriptMgr = state->mScriptMgr;
    if (scriptMgr != NULL) {
        if (scriptMgr != NULL) {
            ReleaseScriptMgr(scriptMgr);
            ::operator delete(scriptMgr);
        }
    }
    return state;
}

void SaveMissionState(MissionState *state, SaveData *save) {
    s32 i;
    save->mMissionState.mIsWritten = 1;
    save->mMissionState.mMissionId = state->mMissionId;
    save->mMissionState.mMissionInfoIndex = state->mMissionInfoIndex;
    save->mMissionState.mMapId = state->mMapId;
    save->mMissionState.mIsFreeMode = state->mIsFreeMode;
    save->mMissionState.mUnk_11 = state->mUnk_0d;
    save->mMissionState.mUnk_14 = state->mUnk_18;
    save->mMissionState.mUnk_18 = state->mUnk_1c;
    save->mMissionState.mUnk_1c = state->mUnk_20;
    save->mMissionState.mRestartScriptId = state->mRestartScriptId;
    save->mMissionState.mRestartMessageId = state->mRestartMessageId;
    for (i = 0; i < 32; i++) {
        save->mMissionState.mVariables[i] = gMissionData->mVariables[i & 0xffff];
    }
    for (i = 0; i < 32; i++) {
        save->mMissionState.mPlayerVariables[i] = gMissionData->mPlayerVariables[0][i & 0xffff];
    }
}

s32 DirectionToAngle(s32 direction) {
    direction = -direction * 3217;
    if (direction < -12868) {
        return direction + 25736;
    }
    if (direction > 12868) {
        direction -= 25736;
    }
    return direction;
}

void ModeBase::StartScriptThread(s32 playerIndex, s32 script, Character *owner) {}

void ModeMgr::StartScriptThread(s32 b, s32 c, Character *d) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StartScriptThread(b, c, d);
    }
}

// Loads the field map a mission starts on, puts every player at a start point and runs any start event.
Map *CreateMissionMap(MissionState *state) {
    Party *party;
    Vec3 zero;
    MapLoadParams params;
    Map *map;
    MissionInfo *info;
    s32 player;
    s32 entry = state->mMissionInfoIndex;
    MissionData *missionData = gMissionData;
    s32 hasInfo = 0;
    if (missionData->mLoadedData != NULL) {
        hasInfo = missionData->mLoadedData->mMissionInfo != NULL;
    }
    if (hasInfo != 0) {
        info = &missionData->mLoadedData->mMissionInfo[entry];
    } else {
        info = NULL;
    }
    if (state->mMapId != 0) {
        params.mMapId = state->mMapId;
    } else if (info != NULL) {
        params.mMapId = info->mMapId;
    } else {
        params.mMapId = 0x1d;
    }
    params.mUpdateMode = 2;
    params.mReusesLoadedMap = 1;
    params.mIsFreeMode = state->mIsFreeMode;
    params.mIsCompe = 0;
    if (state->mUnk_0d != 0) {
        params.mUnk_0e = 1;
        params.mMapMissionId = state->mMissionId;
        params.mUsesCommonEntry = state->mMissionId == 0;
    } else {
        s32 number;
        params.mUnk_0e = 0;
        number = missionData->mMissionId;
        if (number >= 0x1000) {
            number = (s32) (number - 0x1000);
            if (number < 0) {
                number = 0;
            }
            number = gMissionData->mScenarioList[number].mMapMissionId;
        }
        params.mMapMissionId = number;
        params.mUsesCommonEntry = 0;
    }
    map = LoadFieldMap(gMapMgr, &params, 0);
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    if (info != NULL) {
        for (player = 0; player < gGameData->mPlayerCount; player++) {
            MapRecord *point = NULL;
            s32 pointId = info->mStartPointIds[player];
            if (pointId != ~zero.z) {
                if (pointId == 0) {
                    pointId = 1;
                }
                point = map->GetMapRecord(pointId);
            }
            if (point != NULL) {
                Vec3 startPosition = GetMapRecordPosition(map, point);
                party = &gGameData->mParties[player];
                SetPartyPosition(party, &startPosition, DirectionToAngle(point->mDirection));
            } else {
                Vec3 fallbackPosition = FindStartPosition(map);
                SetPartyPosition(&gGameData->mParties[player], &fallbackPosition, zero.y);
            }
        }
        if (info->mStartEventId != 0) {
            gModeMgr->StartScriptThread(gGameData->mLocalPlayerIndex, info->mStartEventId, 0);
        }
    } else {
        Vec3 defaultPosition = FindStartPosition(map);
        for (player = 0; player < gGameData->mPlayerCount; player++) {
            SetPartyPosition(&(*(GameData **) &gGameData)->mParties[player], &defaultPosition, 0);
        }
    }
    return map;
}

s32 GetMissionSoundSeqId(MissionState *state) {
    MissionInfo *info;
    s32 i = state->mMissionInfoIndex;
    MissionDataView *loadedData = gMissionData->mLoadedData;
    if (loadedData != NULL && loadedData->mMissionInfo != NULL) {
        info = &loadedData->mMissionInfo[i];
    } else {
        info = NULL;
    }
    if (info != NULL) {
        return info->mSoundSeqId;
    }
    return 0;
}

void UpdateMissionScripts(MissionState *state) {
    if (state->mLoadedData != NULL && state->mScriptMgr != NULL) {
        ExecScriptThreads(state->mScriptMgr);
    }
}
