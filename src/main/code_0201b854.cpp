#include "main/code_0201b854.h"
#include "main/code_0201b174.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b126c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "code_020cbe2c.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0201a654.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_02007bc4.h"
#include "main/code_02001418.h"
#include "main/code_02003e88.h"
#include "main/code_0201bf74.h"
#include "main/code_02056854.h"
#include "main/code_02057214.h"
#include "main/code_020b44a0.h"

Unk020f18b4 *gMissionData;

BOOL AreTriggerConditionsMet(void *a, AreaTrigger *trigger) {
    if (CheckCondition(a, &trigger->mUnk_28) && CheckCondition(a, &trigger->mUnk_34) &&
        CheckCondition(a, &trigger->mUnk_40) && CheckCondition(a, &trigger->mUnk_4c)) {
        return TRUE;
    }
    return FALSE;
}

s32 CheckMoveTriggers(MissionState *a, s32 playerIndex, Unk02040018E *map, Vec3 *oldPos, Vec3 *newPos, s32 fire) {
    s32 mapId;
    s32 i;
    Vec3 *origin;
    Vec3 g;
    Vec3 j;
    Vec3 h;
    AreaTrigger *trigger;

    if (a->mUnk_2c > 0) {
        g = a->mUnk_34;
        h = *newPos;
        func_020b141c(&g, &h);
        if (a->mUnk_30 == 0) {
            if (oldPos->x != newPos->x || oldPos->z != newPos->z) {
                if (fire != 0) {
                    data_020f18c8->vfunc_112(playerIndex, a->mUnk_2c, 0, 0);
                }
                return TRUE;
            }
        } else if (func_020b126c(&g) >> 9 > a->mUnk_30) {
            if (fire != 0) {
                data_020f18c8->vfunc_112(playerIndex, a->mUnk_2c, 0, 0);
            }
            return TRUE;
        }
    }
    if (a->mUnk_10 != 0 && a->mUnk_10->mEventCount != 0) {
        mapId = map->mUnk_08;
        *(Unk02040480A *) &j = *(Unk02040480A *) &map->mUnk_19ec;
        origin = &j;
        trigger = a->mUnk_10->mEventList;
        for (i = 0; i < a->mUnk_10->mEventCount; i++, trigger++) {
            if (trigger->mEventId != 0 && trigger->mMapId == mapId && AreTriggerConditionsMet(a, trigger)) {
                if (trigger->mKind == AREA_TRIGGER_ENTER) {
                    if (IsPointInTrigger(a, trigger, origin, oldPos) == 0 &&
                        IsPointInTrigger(a, trigger, origin, newPos) != 0) {
                        if (fire != 0) {
                            data_020f18c8->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_INSIDE) {
                    if (IsPointInTrigger(a, trigger, origin, newPos) != 0) {
                        if (fire != 0) {
                            data_020f18c8->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                            return FALSE;
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_LEAVE) {
                    if (IsPointInTrigger(a, trigger, origin, oldPos) != 0 &&
                        IsPointInTrigger(a, trigger, origin, newPos) == 0) {
                        if (fire != 0) {
                            data_020f18c8->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

s32 func_0201bc7c(MissionState *a, s32 playerIndex, Unk02040018E *map, Vec3 *position) {
    s32 mapId;
    s32 i;
    s32 count;
    Vec3 *k;
    AreaTrigger *trigger;

    mapId = map->mUnk_08;
    Vec3 g = map->mUnk_19ec;
    k = &g;
    if (a->mUnk_10 != 0 && a->mUnk_10->mEventCount != 0) {
        trigger = a->mUnk_10->mEventList;
        for (i = 0; i < a->mUnk_10->mEventCount; i++, trigger++) {
            if (trigger->mMapId == mapId && AreTriggerConditionsMet(a, trigger) && trigger->mKind == 3 &&
                trigger->mEventId != 0 && IsPointInTrigger(a, trigger, k, position) != 0) {
                data_020f18c8->vfunc_112(playerIndex, trigger->mEventId, 0, 1);
                return TRUE;
            }
        }
    }
    count = map->mUnk_1a6c;
    if (count > 0) {
        trigger = map->mUnk_1a70;
        for (i = 0; i < count; i++, trigger++) {
            if (AreTriggerConditionsMet(a, trigger) && trigger->mKind == 3 && trigger->mEventId != 0 &&
                IsPointInTrigger(a, trigger, &g, position) != 0) {
                data_020f18c8->vfunc_30(playerIndex, trigger->mEventId, 0);
                return TRUE;
            }
        }
    }
    return FALSE;
}

Vec3 FindStartPosition(Unk02040018E *map) {
    Vec3 result;
    s32 o1;
    s32 o2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 z3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 m1;
    s32 v7;
    s32 v8;
    s32 m2;
    s32 i;
    s32 j;
    s32 n;

    n = map->mUnk_354 != 0 ? map->mUnk_354->mUnk_18 : 0;
    while (n > 1) {
        result = func_02050244(map, GetMapRecord(map->mUnk_04, 1));
        return result;
    }
    Vec3 areaOrigin = map->mUnk_19ec;
    Vec3 areaSize = map->mUnk_19f8;
    Vec3 w1;
    Vec3 w2;
    o1 = 0;
    o2 = 0;
    if ((map->mUnk_328 & 1) == 0) {
        o1 = 0x800;
    }
    if ((map->mUnk_32a & 1) == 0) {
        o2 = 0x800;
    }
    result.x = areaOrigin.x + (areaSize.x >> 1) + o1;
    result.y = 0;
    v2 = areaSize.z;
    v1 = areaOrigin.z;
    result.z = v1 + (v2 >> 1) + o2;
    if (GetMapNonFlowCollisionBitsAt(&result, -7) == 0) {
        return result;
    }
    i = areaSize.x / 3;
    z3 = v2 / 3;
    v4 = z3 * 2;
    v5 = i * 2;
    m1 = -7;
    for (; i < v5; i += 0x1000) {
        j = z3;
        v6 = areaOrigin.x + i + o1;
        for (; j < v4; j += 0x1000) {
            w1.x = v6;
            w1.y = 0;
            w1.z = v1 + j + o2;
            if (GetMapNonFlowCollisionBitsAt(&w1, m1) == 0) {
                return w1;
            }
        }
    }
    v7 = 0;
    v8 = 0;
    m2 = -7;
    for (i = 0; i < areaSize.x; i += 0x1000) {
        j = v7;
        v3 = areaOrigin.x + i + o1;
        for (; j < v2; j += 0x1000) {
            w2.x = v3;
            w2.y = v8;
            w2.z = v1 + j + o2;
            if (GetMapNonFlowCollisionBitsAt(&w2, m2) == 0) {
                return w2;
            }
        }
    }
    return result;
}

void ClearMissionVariables(MissionData *missionData) {
    s32 i;
    for (i = 0; i < 32; i++) {
        missionData->mVariables[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        missionData->mUnk_084[i] = 0;
    }
}

void CopyMissionVariablesFromSaveData(MissionData *missionData, Unk0201b854A *save) {
    s32 i;
    for (i = 0; i < 32; i++) {
        missionData->mVariables[i] = save->mUnk_1544[i];
    }
    for (i = 0; i < 32; i++) {
        missionData->mUnk_084[i] = save->mUnk_15c4[i];
    }
}

static inline s32 func_0201b944_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0201b944_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

MissionData *InitMissionData(MissionData *missionData) {
    CompressibleFile f;
    DataFile g;
    u32 size;
    u8 *bytes;
    u32 *maximum;

    missionData->mMissionId = -1;
    missionData->mMissionFile = NULL;
    missionData->mConvertedNpcList = NULL;
    missionData->mScenarioFile = NULL;
    missionData->mScenarioList = NULL;
    missionData->mMissionMax = 0x41;
    missionData->mUnk_14c = NULL;
    missionData->mUnk_150 = NULL;
    missionData->mUnk_154 = NULL;
    missionData->mUnk_158 = 0;
    missionData->mUnk_15c = 0;
    missionData->mUnk_160 = 0;
    gMissionData = (Unk020f18b4 *) missionData;
    InitFile(&f);
    if (OpenCompressibleFile(&f, "scenario/scenario_csv.dat") != 0) {
        missionData->mScenarioFile = (u8 *) func_020b20e8(func_0201b944_inline2(&f, 1));
        ReadFileData(&f, missionData->mScenarioFile, 0);
        DC_FlushRange(missionData->mScenarioFile, GetFileDataSize(&f));
        size = GetFileDataSize(&f);
        bytes = missionData->mScenarioFile;
        ClearDataFile(&g);
        LoadDataFileData(&g, bytes, size);
        missionData->mScenarioList = FindDataFileEntry(&g, "scenariolist");
        maximum = (u32 *) FindDataFileEntry(&g, "max");
        if (maximum != 0) {
            missionData->mMissionMax = *maximum - 0x1000;
        }
    }
    UnloadMissionFile(missionData);
    ClearMissionVariables(missionData);
    if (func_0201b944_inline(&f)) {
        FS_CloseFile(&f);
    }
    return missionData;
}

MissionData *ReleaseMissionData(MissionData *missionData) {
    if (missionData->mMissionFile != NULL) {
        func_020b20b0(missionData->mMissionFile);
    }
    if (missionData->mConvertedNpcList != NULL) {
        func_020b20b0(missionData->mConvertedNpcList);
    }
    if (missionData->mScenarioFile != NULL) {
        func_020b20b0(missionData->mScenarioFile);
    }
    gMissionData = NULL;
    return missionData;
}

void UnloadMissionFile(MissionData *missionData) {
    if (missionData->mMissionFile != NULL) {
        func_020b20b0(missionData->mMissionFile);
        missionData->mMissionFile = NULL;
        if (missionData->mConvertedNpcList != NULL) {
            func_020b20b0(missionData->mConvertedNpcList);
            missionData->mConvertedNpcList = NULL;
        }
    }
    missionData->mMissionId = -1;
    missionData->mUnk_134 = NULL;
}

void DeleteDeliveryMission(MissionData *missionData) {
    char name[48];
    char *slash;

    if (missionData->mMissionId >= DELIVERY_MISSION_FIRST_ID && missionData->mMissionId <= DELIVERY_MISSION_LAST_ID) {
        slash = func_020d579c(missionData->mUnk_164, 0x2f);
        func_020d59ac(name, slash != 0 ? slash + 1 : missionData->mUnk_164);
        EraseSaveFile(data_020f187c, (const char *) name);
        gGameData->ClearDeliveryMission(missionData->mMissionId);
        SetDeliveryMissionNew(gGameData, missionData->mMissionId, 0);
    }
}
