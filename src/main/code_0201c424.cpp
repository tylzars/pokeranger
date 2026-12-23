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

MissionState *InitMissionState(MissionState *state, MissionState *request, SaveData *save) {
    state->mScriptMgr = NULL;
    state->mUnk_18 = 0;
    state->mUnk_1c = 0;
    state->mUnk_20 = 0;
    state->mRestartScriptId = 0;
    state->mRestartMessageId = 0;
    gMissionState = state;
    state->mLoadedData = 0;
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
    if (request->mMissionId >= 0x1000) {
        Unk020f18b4 *d = gMissionData;
        s32 t = request->mMissionId - 0x1000;
        ScenarioListEntry *e;
        if (t < 0) {
            t = 0;
        }
        e = d->mScenarioList + t;
        state->mMissionInfoIndex = e->mMissionInfoIndex;
        state->mIsFreeMode = e->mFirstNonFreeFlag == 0 && e->mSecondNonFreeFlag == 0;
    }
    state->mLoadedData = gMissionData->mLoadedData;
    if (state->mLoadedData != 0) {
        ScriptMgr *t = (ScriptMgr *) ::operator new(0x46c);
        if (t != 0) {
            s16 v = gMissionData->mMissionId;
            if (v == -1) {
                v = 0;
            }
            t = InitScriptMgr(t, 5, v);
        }
        state->mScriptMgr = t;
    }
    if (save != 0 && save->mMissionState.mIsWritten != 0) {
        state->mUnk_18 = save->mMissionState.mUnk_14;
        state->mUnk_1c = save->mMissionState.mUnk_18;
        state->mUnk_20 = save->mMissionState.mUnk_1c;
        state->mRestartScriptId = save->mMissionState.mRestartScriptId;
        state->mRestartMessageId = save->mMissionState.mRestartMessageId;
        CopyMissionVariablesFromSaveData((MissionData *) gMissionData, save);
    } else if (state->mIsFreeMode == 0) {
        ClearMissionVariables((MissionData *) gMissionData);
    }
    u32 t = request->mMissionId;
    switch (request->mMissionId) {
        case 0x1027:
            t = 0x1011;
            break;
        case 0x1028:
            t = 0x1013;
            break;
        case 0x1029:
            t = 0x1014;
            break;
        case 0x102a:
            t = 0x1015;
            break;
        case 0x102b:
            t = 0x1016;
            break;
        case 0x102c:
            t = 0x1017;
            break;
        case 0x102d:
            t = 0x1018;
            break;
        case 0x102e:
            t = 0x1019;
            break;
        case 0x102f:
            t = 0x101a;
            break;
        case 0x1030:
            t = 0x101a;
            break;
        case 0x1031:
            t = 0x101b;
            break;
        case 0x1032:
            t = 0x101c;
            break;
        case 0x1033:
            t = 0x101d;
            break;
        case 0x1034:
            t = 0x101e;
            break;
    }
    SetVariable(state, 0x1000d5, t);
    return state;
}

MissionState *ReleaseMissionState(MissionState *state) {
    ScriptMgr *p;
    gMissionState = NULL;
    p = state->mScriptMgr;
    if (p != NULL) {
        if (p != NULL) {
            ReleaseScriptMgr(p);
            ::operator delete(p);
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

void ModeBase::StartScriptThread(s32 b, s32 c, Unk02003260A *d) {}

void ModeMgr::StartScriptThread(s32 b, s32 c, Unk02003260A *d) {
    if (mCurrentMode != 0) {
        mCurrentMode->StartScriptThread(b, c, d);
    }
}

Map *CreateMissionMap(MissionState *state) {
    Party *party;
    Vec3 zero;
    Unk0201c46cA params;
    Map *map;
    MissionInfo *info;
    s32 player;
    s32 entry = state->mMissionInfoIndex;
    Unk020f18b4 *missionData = gMissionData;
    s32 hasInfo = 0;
    if (missionData->mLoadedData != NULL) {
        hasInfo = missionData->mLoadedData->mMissionInfo != 0;
    }
    if (hasInfo != 0) {
        info = &missionData->mLoadedData->mMissionInfo[entry];
    } else {
        info = NULL;
    }
    if (state->mMapId != 0) {
        params.mMapId = state->mMapId;
    } else if (info != 0) {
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
    map = LoadFieldMap(gMapMgr, (MapCreateParams *) &params, 0);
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
            if (point != 0) {
                Vec3 startPosition = GetMapRecordPosition(map, point);
                party = &gGameData->mParties[player];
                SetPartyPosition(party, &startPosition, DirectionToAngle(point->mDirection));
            } else {
                Vec3 fallbackPosition = FindStartPosition(map);
                SetPartyPosition(&gGameData->mParties[player], &fallbackPosition, zero.y);
            }
        }
        if (info->mStartEventId != 0) {
            gModeMgr->vfunc_111(gGameData->mLocalPlayerIndex, info->mStartEventId, 0);
        }
    } else {
        Vec3 defaultPosition = FindStartPosition(map);
        for (player = 0; player < gGameData->mPlayerCount; player++) {
            SetPartyPosition(&(*(GameData **) &gGameData)->mParties[player], &defaultPosition, 0);
        }
    }
    return map;
}

s32 func_0201c43c(MissionState *a) {
    MissionInfo *t;
    s32 i = a->mMissionInfoIndex;
    Unk020f18b4B *u = gMissionData->mLoadedData;
    if (u != 0 && u->mMissionInfo != 0) {
        t = &u->mMissionInfo[i];
    } else {
        t = 0;
    }
    if (t != 0) {
        return t->mUnk_04;
    }
    return 0;
}

void UpdateMissionScripts(MissionState *state) {
    if (state->mLoadedData != 0 && state->mScriptMgr != 0) {
        ExecScriptThreads(state->mScriptMgr);
    }
}
