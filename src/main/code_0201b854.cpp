#include "main/code_0201b854.h"
#include "main/code_0201b174.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_0209b2f0.h"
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

MissionData *gMissionData;

BOOL AreTriggerConditionsMet(void *missionState, AreaTrigger *trigger) {
    if (CheckCondition(missionState, &trigger->mFirstCondition) &&
        CheckCondition(missionState, &trigger->mSecondCondition) &&
        CheckCondition(missionState, &trigger->mThirdCondition) &&
        CheckCondition(missionState, &trigger->mFourthCondition)) {
        return TRUE;
    }
    return FALSE;
}

s32 CheckMoveTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *oldPos, Vec3 *newPos, s32 fire) {
    s32 mapId;
    s32 i;
    Vec3 *origin;
    Vec3 offset;
    Vec3 mapOrigin;
    Vec3 position;
    AreaTrigger *trigger;

    if (missionState->mMoveEventId > 0) {
        offset = missionState->mMoveStartPosition;
        position = *newPos;
        SubtractFromVec(&offset, position);
        if (missionState->mMoveEventDistance == 0) {
            if (oldPos->x != newPos->x || oldPos->z != newPos->z) {
                if (fire != 0) {
                    gModeMgr->vfunc_112(playerIndex, missionState->mMoveEventId, 0, 0);
                }
                return TRUE;
            }
        } else if (GetVecLengthXZ(&offset) >> 9 > missionState->mMoveEventDistance) {
            if (fire != 0) {
                gModeMgr->vfunc_112(playerIndex, missionState->mMoveEventId, 0, 0);
            }
            return TRUE;
        }
    }
    if (missionState->mLoadedData != 0 && missionState->mLoadedData->mEventCount != 0) {
        mapId = map->mMapId;
        *(Unk02040480A *) &mapOrigin = *(Unk02040480A *) &map->mOrigin;
        origin = &mapOrigin;
        trigger = missionState->mLoadedData->mEventList;
        for (i = 0; i < missionState->mLoadedData->mEventCount; i++, trigger++) {
            if (trigger->mEventId != 0 && trigger->mMapId == mapId && AreTriggerConditionsMet(missionState, trigger)) {
                if (trigger->mKind == AREA_TRIGGER_ENTER) {
                    if (IsPointInTrigger(missionState, trigger, origin, oldPos) == 0 &&
                        IsPointInTrigger(missionState, trigger, origin, newPos) != 0) {
                        if (fire != 0) {
                            gModeMgr->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_INSIDE) {
                    if (IsPointInTrigger(missionState, trigger, origin, newPos) != 0) {
                        if (fire != 0) {
                            gModeMgr->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                            return FALSE;
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_LEAVE) {
                    if (IsPointInTrigger(missionState, trigger, origin, oldPos) != 0 &&
                        IsPointInTrigger(missionState, trigger, origin, newPos) == 0) {
                        if (fire != 0) {
                            gModeMgr->vfunc_112(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

s32 CheckTouchTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *position) {
    s32 mapId;
    s32 i;
    s32 count;
    Vec3 *origin;
    AreaTrigger *trigger;

    mapId = map->mMapId;
    Vec3 mapOrigin = map->mOrigin;
    origin = &mapOrigin;
    if (missionState->mLoadedData != 0 && missionState->mLoadedData->mEventCount != 0) {
        trigger = missionState->mLoadedData->mEventList;
        for (i = 0; i < missionState->mLoadedData->mEventCount; i++, trigger++) {
            if (trigger->mMapId == mapId && AreTriggerConditionsMet(missionState, trigger) &&
                trigger->mKind == AREA_TRIGGER_TOUCH && trigger->mEventId != 0 &&
                IsPointInTrigger(missionState, trigger, origin, position) != 0) {
                gModeMgr->vfunc_112(playerIndex, trigger->mEventId, 0, 1);
                return TRUE;
            }
        }
    }
    count = map->mEventCount;
    if (count > 0) {
        trigger = (AreaTrigger *) map->mEvents;
        for (i = 0; i < count; i++, trigger++) {
            if (AreTriggerConditionsMet(missionState, trigger) && trigger->mKind == AREA_TRIGGER_TOUCH &&
                trigger->mEventId != 0 && IsPointInTrigger(missionState, trigger, &mapOrigin, position) != 0) {
                gModeMgr->vfunc_30(playerIndex, trigger->mEventId, 0);
                return TRUE;
            }
        }
    }
    return FALSE;
}

Vec3 FindStartPosition(Map *map) {
    Vec3 result;
    s32 offsetX;
    s32 offsetZ;
    s32 originZ;
    s32 depth;
    s32 scanX;
    s32 thirdDepth;
    s32 endZ;
    s32 endX;
    s32 middleX;
    s32 mask;
    s32 startZ;
    s32 zeroY;
    s32 scanMask;
    s32 i;
    s32 j;
    s32 n;

    n = map->mCollHeader != 0 ? map->mCollHeader->mRecordCount : 0;
    while (n > 1) {
        result = GetMapRecordPosition(map, map->GetMapRecord(1));
        return result;
    }
    Vec3 areaOrigin = map->mOrigin;
    Vec3 areaSize = map->mSize;
    Vec3 w1;
    Vec3 w2;
    offsetX = 0;
    offsetZ = 0;
    if ((map->mBgParts[0].mMapWidth & 1) == 0) {
        offsetX = 0x800;
    }
    if ((map->mBgParts[0].mMapHeight & 1) == 0) {
        offsetZ = 0x800;
    }
    result.x = areaOrigin.x + (areaSize.x >> 1) + offsetX;
    result.y = 0;
    depth = areaSize.z;
    originZ = areaOrigin.z;
    result.z = originZ + (depth >> 1) + offsetZ;
    if (GetMapNonFlowCollisionBitsAt(&result, -7) == 0) {
        return result;
    }
    i = areaSize.x / 3;
    thirdDepth = depth / 3;
    endZ = thirdDepth * 2;
    endX = i * 2;
    mask = -7;
    for (; i < endX; i += 0x1000) {
        j = thirdDepth;
        middleX = areaOrigin.x + i + offsetX;
        for (; j < endZ; j += 0x1000) {
            w1.x = middleX;
            w1.y = 0;
            w1.z = originZ + j + offsetZ;
            if (GetMapNonFlowCollisionBitsAt(&w1, mask) == 0) {
                return w1;
            }
        }
    }
    startZ = 0;
    zeroY = 0;
    scanMask = -7;
    for (i = 0; i < areaSize.x; i += 0x1000) {
        j = startZ;
        scanX = areaOrigin.x + i + offsetX;
        for (; j < depth; j += 0x1000) {
            w2.x = scanX;
            w2.y = zeroY;
            w2.z = originZ + j + offsetZ;
            if (GetMapNonFlowCollisionBitsAt(&w2, scanMask) == 0) {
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
        missionData->mPlayerVariables[0][i] = 0;
    }
}

void CopyMissionVariablesFromSaveData(MissionData *missionData, SaveData *save) {
    s32 i;
    for (i = 0; i < 32; i++) {
        missionData->mVariables[i] = save->mMissionState.mVariables[i];
    }
    for (i = 0; i < 32; i++) {
        missionData->mPlayerVariables[0][i] = save->mMissionState.mPlayerVariables[i];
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
    missionData->mScriptData = NULL;
    missionData->mParamData = NULL;
    missionData->mMessages = NULL;
    missionData->mScriptDataSize = 0;
    missionData->mParamDataSize = 0;
    missionData->mUnk_160 = 0;
    gMissionData = missionData;
    InitFile(&f);
    if (OpenCompressibleFile(&f, "scenario/scenario_csv.dat") != 0) {
        missionData->mScenarioFile = (u8 *) AllocBlock(func_0201b944_inline2(&f, 1));
        ReadFileData(&f, missionData->mScenarioFile, 0);
        DC_FlushRange(missionData->mScenarioFile, GetFileDataSize(&f));
        size = GetFileDataSize(&f);
        bytes = missionData->mScenarioFile;
        ClearDataFile(&g);
        LoadDataFileData(&g, bytes, size);
        missionData->mScenarioList = (ScenarioListEntry *) FindDataFileEntry(&g, "scenariolist");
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
        FreeBlock(missionData->mMissionFile);
    }
    if (missionData->mConvertedNpcList != NULL) {
        FreeBlock(missionData->mConvertedNpcList);
    }
    if (missionData->mScenarioFile != NULL) {
        FreeBlock(missionData->mScenarioFile);
    }
    gMissionData = NULL;
    return missionData;
}

void UnloadMissionFile(MissionData *missionData) {
    if (missionData->mMissionFile != NULL) {
        FreeBlock(missionData->mMissionFile);
        missionData->mMissionFile = NULL;
        if (missionData->mConvertedNpcList != NULL) {
            FreeBlock(missionData->mConvertedNpcList);
            missionData->mConvertedNpcList = NULL;
        }
    }
    missionData->mMissionId = -1;
    missionData->mLoadedData = NULL;
}

void DeleteDeliveryMission(MissionData *missionData) {
    char name[48];
    char *slash;

    if (missionData->mMissionId >= DELIVERY_MISSION_FIRST_ID && missionData->mMissionId <= DELIVERY_MISSION_LAST_ID) {
        slash = func_020d579c(missionData->mFilePath, 0x2f);
        func_020d59ac(name, slash != 0 ? slash + 1 : missionData->mFilePath);
        EraseSaveFile(gSaveFileMgr, name);
        gGameData->ClearDeliveryMission(missionData->mMissionId);
        SetDeliveryMissionNew(gGameData, missionData->mMissionId, 0);
    }
}
