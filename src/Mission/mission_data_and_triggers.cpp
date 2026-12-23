#include "Mission/mission_data_and_triggers.h"
#include "Mission/trigger_area_test.h"
#include "Math/vector_arithmetic.h"
#include "fixed_vector_math_4.h"
#include "Mission/mission_file_load.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Menu/menu_screens.h"
#include "Script/script_commands.h"
#include "Math/vector_length_xz.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file_open.h"
#include "Runtime/string_compare_n_and_find_char.h"
#include "Runtime/string_copy.h"
#include "code_020cbe2c.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Player/player_states_and_movement.h"
#include "Mode/game.h"
#include "Character/character_talk.h"
#include "Map/map_data.h"
#include "Collision/map_collision.h"
#include "File/compressible_file.h"
#include "Mode/mode_mgr_classes.h"

// Whether a point lies inside a trigger's four-cornered area, seen from above.
BOOL IsPointInTrigger(MissionState *missionState, AreaTrigger *trigger, Vec3 *origin, Vec3 *point) {
    Vec3 side;
    Vec3 sideCross;
    Vec3 secondOrFourthCorner;
    Vec3 thirdCorner;
    Vec3 firstCorner;
    Vec3 firstEdge;
    Vec3 firstEnd;
    Vec3 firstOffset;
    Vec3 firstPoint;
    Vec3 secondEdge;
    Vec3 secondEnd;
    Vec3 secondOffset;
    Vec3 secondPoint;
    Vec3 thirdEdge;
    Vec3 thirdEnd;
    Vec3 thirdOffset;
    Vec3 thirdPoint;
    Vec3 lastEdge;
    Vec3 lastEnd;
    Vec3 lastOffset;
    Vec3 lastPoint;
    side.x = side.y = side.z = 0;
    sideCross.x = sideCross.y = sideCross.z = 0;
    secondOrFourthCorner.x = secondOrFourthCorner.y = secondOrFourthCorner.z = 0;
    thirdCorner.x = thirdCorner.y = thirdCorner.z = 0;
    firstCorner.x = firstCorner.y = firstCorner.z = 0;
    firstCorner.x = origin->x + (trigger->mCorners[0] << 9);
    firstCorner.y = origin->y;
    firstCorner.z = origin->z + (trigger->mCorners[1] << 9);
    secondOrFourthCorner.x = origin->x + (trigger->mCorners[2] << 9);
    secondOrFourthCorner.y = origin->y;
    secondOrFourthCorner.z = origin->z + (trigger->mCorners[3] << 9);
    firstEnd = secondOrFourthCorner;
    firstEdge = *SubtractFromVec(&firstEnd, firstCorner);
    CopyVec(&side, &firstEdge);
    firstPoint = *point;
    firstOffset = *SubtractFromVec(&firstPoint, firstCorner);
    CopyVec(&sideCross, &firstOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    // Outside as soon as the point is on the wrong side of an edge, so the area must be convex.
    if (sideCross.y < 0) {
        return FALSE;
    }
    thirdCorner.x = origin->x + (trigger->mCorners[4] << 9);
    thirdCorner.y = origin->y;
    thirdCorner.z = origin->z + (trigger->mCorners[5] << 9);
    secondEnd = thirdCorner;
    secondEdge = *SubtractFromVec(&secondEnd, secondOrFourthCorner);
    CopyVec(&side, &secondEdge);
    secondPoint = *point;
    secondOffset = *SubtractFromVec(&secondPoint, secondOrFourthCorner);
    CopyVec(&sideCross, &secondOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    secondOrFourthCorner.x = origin->x + (trigger->mCorners[6] << 9);
    secondOrFourthCorner.y = origin->y;
    secondOrFourthCorner.z = origin->z + (trigger->mCorners[7] << 9);
    thirdEnd = secondOrFourthCorner;
    thirdEdge = *SubtractFromVec(&thirdEnd, thirdCorner);
    CopyVec(&side, &thirdEdge);
    thirdPoint = *point;
    thirdOffset = *SubtractFromVec(&thirdPoint, thirdCorner);
    CopyVec(&sideCross, &thirdOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    lastEnd = firstCorner;
    lastEdge = *SubtractFromVec(&lastEnd, secondOrFourthCorner);
    CopyVec(&side, &lastEdge);
    lastPoint = *point;
    lastOffset = *SubtractFromVec(&lastPoint, secondOrFourthCorner);
    CopyVec(&sideCross, &lastOffset);
    VEC_CrossProduct(&sideCross, &side, &sideCross);
    if (sideCross.y < 0) {
        return FALSE;
    }
    return TRUE;
}

MissionData *gMissionData;

BOOL MissionState::AreTriggerConditionsMet(AreaTrigger *trigger) {
    if (CheckCondition(this, &trigger->mFirstCondition) &&
        CheckCondition(this, &trigger->mSecondCondition) &&
        CheckCondition(this, &trigger->mThirdCondition) &&
        CheckCondition(this, &trigger->mFourthCondition)) {
        return TRUE;
    }
    return FALSE;
}

// Checks a move against the event areas of the mission; with fire set it also starts the event met.
BOOL CheckMoveTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *oldPos, Vec3 *newPos, BOOL fire) {
    s32 mapId;
    s32 i;
    Vec3 *origin;
    Vec3 offset;
    AreaTrigger *trigger;

    // A pending move event goes off after any step, or once far enough from where the count began.
    if (missionState->mMoveEventId > 0) {
        offset = missionState->mMoveStartPosition;
        SubtractVec(&offset, newPos);
        if (missionState->mMoveEventDistance == 0) {
            if (oldPos->x != newPos->x || oldPos->z != newPos->z) {
                if (fire != 0) {
                    gModeMgr->QueueScript(playerIndex, missionState->mMoveEventId, 0, 0);
                }
                return TRUE;
            }
        } else if (GetVecLengthXZ(&offset) >> 9 > missionState->mMoveEventDistance) {
            if (fire != 0) {
                gModeMgr->QueueScript(playerIndex, missionState->mMoveEventId, 0, 0);
            }
            return TRUE;
        }
    }
    if (missionState->mLoadedData != NULL && missionState->mLoadedData->mEventCount != 0) {
        mapId = map->mMapId;
        Vec3 mapOrigin = map->mOrigin;
        origin = &mapOrigin;
        trigger = missionState->mLoadedData->mEventList;
        for (i = 0; i < missionState->mLoadedData->mEventCount; i++, trigger++) {
            if (trigger->mEventId != 0 && trigger->mMapId == mapId && missionState->AreTriggerConditionsMet(trigger)) {
                if (trigger->mKind == AREA_TRIGGER_ENTER) {
                    if (IsPointInTrigger(missionState, trigger, origin, oldPos) == FALSE &&
                        IsPointInTrigger(missionState, trigger, origin, newPos) != FALSE) {
                        if (fire != 0) {
                            gModeMgr->QueueScript(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_INSIDE) {
                    if (IsPointInTrigger(missionState, trigger, origin, newPos) != FALSE) {
                        if (fire != 0) {
                            gModeMgr->QueueScript(playerIndex, trigger->mEventId, 0, 0);
                            return FALSE;
                        }
                        return TRUE;
                    }
                } else if (trigger->mKind == AREA_TRIGGER_LEAVE) {
                    if (IsPointInTrigger(missionState, trigger, origin, oldPos) != FALSE &&
                        IsPointInTrigger(missionState, trigger, origin, newPos) == FALSE) {
                        if (fire != 0) {
                            gModeMgr->QueueScript(playerIndex, trigger->mEventId, 0, 0);
                        }
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// Mission triggers come before the map's events; the first touch event that matches is started.
BOOL CheckTouchTriggers(MissionState *missionState, s32 playerIndex, Map *map, Vec3 *position) {
    s32 mapId;
    s32 i;
    s32 count;
    Vec3 *origin;
    AreaTrigger *trigger;

    mapId = map->mMapId;
    Vec3 mapOrigin = map->mOrigin;
    origin = &mapOrigin;
    if (missionState->mLoadedData != NULL && missionState->mLoadedData->mEventCount != 0) {
        trigger = missionState->mLoadedData->mEventList;
        for (i = 0; i < missionState->mLoadedData->mEventCount; i++, trigger++) {
            if (trigger->mMapId == mapId && missionState->AreTriggerConditionsMet(trigger) &&
                trigger->mKind == AREA_TRIGGER_TOUCH && trigger->mEventId != 0 &&
                IsPointInTrigger(missionState, trigger, origin, position) != FALSE) {
                gModeMgr->QueueScript(playerIndex, trigger->mEventId, 0, 1);
                return TRUE;
            }
        }
    }
    count = map->mEventCount;
    if (count > 0) {
        trigger = (AreaTrigger *) map->mEvents;
        for (i = 0; i < count; i++, trigger++) {
            if (missionState->AreTriggerConditionsMet(trigger) && trigger->mKind == AREA_TRIGGER_TOUCH &&
                trigger->mEventId != 0 && IsPointInTrigger(missionState, trigger, &mapOrigin, position) != FALSE) {
                gModeMgr->StartTalk(playerIndex, trigger->mEventId, 0);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Gives a start position when no start point is set: the first map record, else an open spot, middle first.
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
    s32 recordCount;

    recordCount = map->mCollHeader != NULL ? map->mCollHeader->mRecordCount : 0;
    while (recordCount > 1) {
        result = GetMapRecordPosition(map, map->GetMapRecord(1));
        return result;
    }
    Vec3 areaOrigin = map->mOrigin;
    Vec3 areaSize = map->mSize;
    Vec3 middlePoint;
    Vec3 mapPoint;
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
    // Tries the middle third of the map before the whole of it.
    i = areaSize.x / 3;
    thirdDepth = depth / 3;
    endZ = thirdDepth * 2;
    endX = i * 2;
    mask = -7;
    for (; i < endX; i += 0x1000) {
        j = thirdDepth;
        middleX = areaOrigin.x + i + offsetX;
        for (; j < endZ; j += 0x1000) {
            middlePoint.x = middleX;
            middlePoint.y = 0;
            middlePoint.z = originZ + j + offsetZ;
            if (GetMapNonFlowCollisionBitsAt(&middlePoint, mask) == 0) {
                return middlePoint;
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
            mapPoint.x = scanX;
            mapPoint.y = zeroY;
            mapPoint.z = originZ + j + offsetZ;
            if (GetMapNonFlowCollisionBitsAt(&mapPoint, scanMask) == 0) {
                return mapPoint;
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

// Starts with no mission loaded and reads the table of scenarios from its file.
MissionData::MissionData() {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    u8 *bytes;
    u32 *maximum;

    mMissionId = -1;
    mMissionFile = NULL;
    mConvertedNpcList = NULL;
    mScenarioFile = NULL;
    mScenarioList = NULL;
    mMissionMax = 0x41;
    mScriptData = NULL;
    mParamData = NULL;
    mMessages = NULL;
    mScriptDataSize = 0;
    mParamDataSize = 0;
    mUnk_160 = 0;
    gMissionData = this;
    InitFile(&file);
    if (OpenCompressibleFile(&file, "scenario/scenario_csv.dat") != FALSE) {
        mScenarioFile = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
        ReadFileData(&file, mScenarioFile, 0);
        DC_FlushRange(mScenarioFile, GetFileDataSize(&file));
        size = GetFileDataSize(&file);
        bytes = mScenarioFile;
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, bytes, size);
        mScenarioList = (ScenarioListEntry *) FindDataFileEntry(&dataFile, "scenariolist");
        maximum = (u32 *) FindDataFileEntry(&dataFile, "max");
        if (maximum != NULL) {
            mMissionMax = *maximum - 0x1000;
        }
    }
    UnloadMissionFile(this);
    ClearMissionVariables(this);
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MissionData::~MissionData() {
    if (mMissionFile != NULL) {
        FreeBlock(mMissionFile);
    }
    if (mConvertedNpcList != NULL) {
        FreeBlock(mConvertedNpcList);
    }
    if (mScenarioFile != NULL) {
        FreeBlock(mScenarioFile);
    }
    gMissionData = NULL;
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
        slash = strchr(missionData->mFilePath, 0x2f);
        strcpy(name, slash != NULL ? slash + 1 : missionData->mFilePath);
        EraseSaveFile(gSaveFileMgr, name);
        gGameData->ClearDeliveryMission(missionData->mMissionId);
        SetDeliveryMissionNew(gGameData, missionData->mMissionId, FALSE);
    }
}
