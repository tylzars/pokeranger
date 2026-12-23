#include "main/code_0201c424.h"
#include "main/code_0201dba4.h"
#include "main/code_0201c21c.h"
#include "main/code_0201b854.h"
#include "main/code_020b20e8.h"
#include "main/code_02003260.h"
#include "main/code_020a2fb4.h"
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
#include "main/code_0209b2f0.h"

MissionState *gMissionState;

#pragma thumb on

MissionState *InitMissionState(MissionState *state, MissionState *request, SaveData *save) {
    state->mUnk_14 = NULL;
    state->mUnk_18 = 0;
    state->mUnk_1c = 0;
    state->mUnk_20 = 0;
    state->mUnk_24 = 0;
    state->mUnk_28 = 0;
    gMissionState = state;
    state->mUnk_10 = 0;
    state->mUnk_08 = 0;
    state->mUnk_18 = 0x29;
    state->mUnk_1c = 1;
    state->mUnk_20 = 0;
    state->mUnk_2c = 0;
    state->mMissionId = request->mMissionId;
    state->mUnk_04 = request->mUnk_04;
    state->mUnk_08 = request->mUnk_08;
    state->mUnk_0c = request->mUnk_0c;
    state->mUnk_0d = request->mUnk_0d;
    if (request->mMissionId >= 0x1000) {
        Unk020f18b4 *d = gMissionData;
        s32 t = request->mMissionId - 0x1000;
        ScenarioListEntry *e;
        if (t < 0) {
            t = 0;
        }
        e = d->mScenarioList + t;
        state->mUnk_04 = e->mUnk_4c;
        state->mUnk_0c = e->mUnk_20 == 0 && e->mUnk_21 == 0;
    }
    state->mUnk_10 = gMissionData->mLoadedData;
    if (state->mUnk_10 != 0) {
        ScriptMgr *t = (ScriptMgr *) ::operator new(0x46c);
        if (t != 0) {
            s16 v = gMissionData->mUnk_000;
            if (v == -1) {
                v = 0;
            }
            t = InitScriptMgr(t, 5, v);
        }
        state->mUnk_14 = t;
    }
    if (save != 0 && save->mMissionState.mIsWritten != 0) {
        state->mUnk_18 = save->mMissionState.mUnk_14;
        state->mUnk_1c = save->mMissionState.mUnk_18;
        state->mUnk_20 = save->mMissionState.mUnk_1c;
        state->mUnk_24 = save->mMissionState.mRestartScriptId;
        state->mUnk_28 = save->mMissionState.mRestartMessageId;
        CopyMissionVariablesFromSaveData((MissionData *) gMissionData, (Unk0201b854A *) save);
    } else if (state->mUnk_0c == 0) {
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
    p = state->mUnk_14;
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
    save->mMissionState.mMissionInfoIndex = state->mUnk_04;
    save->mMissionState.mMapId = state->mUnk_08;
    save->mMissionState.mIsFreeMode = state->mUnk_0c;
    save->mMissionState.mUnk_11 = state->mUnk_0d;
    save->mMissionState.mUnk_14 = state->mUnk_18;
    save->mMissionState.mUnk_18 = state->mUnk_1c;
    save->mMissionState.mUnk_1c = state->mUnk_20;
    save->mMissionState.mRestartScriptId = state->mUnk_24;
    save->mMissionState.mRestartMessageId = state->mUnk_28;
    for (i = 0; i < 32; i++) {
        save->mMissionState.mVariables[i] = gMissionData->mUnk_004[i & 0xffff];
    }
    for (i = 0; i < 32; i++) {
        save->mMissionState.mUnk_a8[i] = gMissionData->mUnk_084[0][i & 0xffff];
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

void ModeBase::func_v111(s32 b, s32 c, Unk02003260A *d) {}

void ModeMgr::func_v111(s32 b, s32 c, Unk02003260A *d) {
    if (mUnk_00064 != 0) {
        mUnk_00064->func_v111(b, c, d);
    }
}

Map *CreateMissionMap(MissionState *state) {
    Party *g;
    Vec3 z;
    Unk0201c46cA params;
    Map *r;
    MissionInfo *info;
    s32 player;
    s32 entry = state->mUnk_04;
    Unk020f18b4 *d = gMissionData;
    s32 f = 0;
    if (d->mLoadedData != NULL) {
        f = d->mLoadedData->mUnk_00 != 0;
    }
    if (f != 0) {
        info = &d->mLoadedData->mUnk_00[entry];
    } else {
        info = NULL;
    }
    if (state->mUnk_08 != 0) {
        params.mUnk_00 = state->mUnk_08;
    } else if (info != 0) {
        params.mUnk_00 = info->mMapId;
    } else {
        params.mUnk_00 = 0x1d;
    }
    params.mUnk_08 = 2;
    params.mUnk_0c = 1;
    params.mUnk_0d = state->mUnk_0c;
    params.mUnk_0f = 0;
    if (state->mUnk_0d != 0) {
        params.mUnk_0e = 1;
        params.mUnk_04 = state->mMissionId;
        params.mUnk_10 = state->mMissionId == 0;
    } else {
        s32 y;
        params.mUnk_0e = 0;
        y = d->mUnk_000;
        if (y >= 0x1000) {
            y = (s32) (y - 0x1000);
            if (y < 0) {
                y = 0;
            }
            y = gMissionData->mScenarioList[y].mUnk_2a;
        }
        params.mUnk_04 = y;
        params.mUnk_10 = 0;
    }
    r = func_02047814(gMapMgr, (Unk0204efa8A *) &params, (Unk020519ccB *) 0);
    z.x = 0;
    z.y = 0;
    z.z = 0;
    if (info != NULL) {
        for (player = 0; player < gGameData->mPlayerCount; player++) {
            MapRecord *q = NULL;
            s32 v = info->mStartPointIds[player];
            if (v != ~z.z) {
                if (v == 0) {
                    v = 1;
                }
                q = r->GetMapRecord(v);
            }
            if (q != 0) {
                Vec3 u = func_02050244(r, q);
                g = &gGameData->mParties[player];
                SetPartyPosition(g, &u, DirectionToAngle(q->mUnk_0a));
            } else {
                Vec3 w = FindStartPosition(r);
                SetPartyPosition(&gGameData->mParties[player], &w, z.y);
            }
        }
        if (info->mStartEventId != 0) {
            data_020f18c8->vfunc_111(gGameData->mLocalPlayerIndex, info->mStartEventId, 0);
        }
    } else {
        Vec3 x = FindStartPosition(r);
        for (player = 0; player < gGameData->mPlayerCount; player++) {
            SetPartyPosition(&(*(GameData **) &gGameData)->mParties[player], &x, 0);
        }
    }
    return r;
}

s32 func_0201c43c(MissionState *a) {
    MissionInfo *t;
    s32 i = a->mUnk_04;
    Unk020f18b4B *u = gMissionData->mLoadedData;
    if (u != 0 && u->mUnk_00 != 0) {
        t = &u->mUnk_00[i];
    } else {
        t = 0;
    }
    if (t != 0) {
        return t->mUnk_04;
    }
    return 0;
}

void func_0201c424(MissionState *a) {
    if (a->mUnk_10 != 0 && a->mUnk_14 != 0) {
        ExecScriptThreads(a->mUnk_14);
    }
}
