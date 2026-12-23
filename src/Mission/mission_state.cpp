#include "Mission/mission_state.h"
#include "Mode/mode_mgr_classes.h"
#include "Mission/mission_variables.h"
#include "Mission/mission_data_and_triggers.h"
#include "Memory/new_and_block_alloc.h"
#include "Character/character_mgr.h"
#include "Script/script_commands.h"
#include "Save/game_data.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Character/character_talk.h"
#include "Player/player_data.h"
#include "Mission/mission_file_load.h"
#include "Map/map.h"
#include "Message/text_printer.h"
#include "Script/script_threads.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Player/player_states_and_movement.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map_data.h"

MissionState *gMissionState;

#pragma thumb on

// Sets up the state of a starting mission: its script manager and its variables.
MissionState::MissionState(MissionRequest *request, SaveData *save) {
    mScriptMgr = NULL;
    mUnk_18 = 0;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mRestartScriptId = 0;
    mRestartMessageId = 0;
    gMissionState = this;
    mLoadedData = NULL;
    mMapId = 0;
    mUnk_18 = 0x29;
    mUnk_1c = 1;
    mUnk_20 = 0;
    mMoveEventId = 0;
    mMissionId = request->mMissionId;
    mMissionInfoIndex = request->mMissionInfoIndex;
    mMapId = request->mMapId;
    mIsFreeMode = request->mIsFreeMode;
    mUnk_0d = request->mUnk_0d;
    // Scenario numbers take their mission details from the scenario list.
    if (request->mMissionId >= 0x1000) {
        MissionData *missionData = gMissionData;
        s32 scenarioIndex = request->mMissionId - 0x1000;
        ScenarioListEntry *scenario;
        if (scenarioIndex < 0) {
            scenarioIndex = 0;
        }
        scenario = missionData->mScenarioList + scenarioIndex;
        mMissionInfoIndex = scenario->mMissionInfoIndex;
        mIsFreeMode = scenario->mFirstNonFreeFlag == 0 && scenario->mSecondNonFreeFlag == 0;
    }
    mLoadedData = gMissionData->mLoadedData;
    if (mLoadedData != NULL) {
        mScriptMgr = new ScriptMgr(5, gMissionData->mMissionId == -1 ? 0 : gMissionData->mMissionId);
    }
    if (save != NULL && save->mMissionState.mIsWritten != 0) {
        mUnk_18 = save->mMissionState.mUnk_14;
        mUnk_1c = save->mMissionState.mUnk_18;
        mUnk_20 = save->mMissionState.mUnk_1c;
        mRestartScriptId = save->mMissionState.mRestartScriptId;
        mRestartMessageId = save->mMissionState.mRestartMessageId;
        CopyMissionVariablesFromSaveData(gMissionData, save);
    } else if (mIsFreeMode == 0) {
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
    SetVariable(this, 0x1000d5, variableMissionId);
}

MissionState::~MissionState() {
    gMissionState = NULL;
    if (mScriptMgr != NULL) {
        delete mScriptMgr;
    }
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
    direction = -direction * RADIANS_EIGHTH_TURN;
    if (direction < -RADIANS_HALF_TURN) {
        return direction + RADIANS_FULL_TURN;
    }
    if (direction > RADIANS_HALF_TURN) {
        direction -= RADIANS_FULL_TURN;
    }
    return direction;
}

void ModeBase::StartScriptThread(s32 playerIndex, s32 script, Character *owner) {}

void ModeMgr::StartScriptThread(s32 playerIndex, s32 script, Character *owner) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StartScriptThread(playerIndex, script, owner);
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
        params.mMapId = MAP_FOREST_A;
    }
    params.mUpdateMode = MAP_UPDATE_MODE_IN_VIEW;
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
