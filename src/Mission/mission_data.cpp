#include "Mission/mission_data.h"
#include "Mission/mission_triggers.h"
#include "Math/vector_math.h"
#include "fixed_vector_operations.h"
#include "Save/save_file_mgr.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "types.h"
#include "Menu/menu_screens.h"
#include "Script/script_commands.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_entries.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "Runtime/string_functions.h"
#include "file_open_read_and_seek.h"
#include "Character/spawns_from_character.h"
#include "Map/map.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Player/player_motions.h"
#include "Mode/game.h"
#include "Character/character_talk.h"
#include "Map/map_data.h"
#include "Collision/map_collision.h"
#include "Mode/mode_mgr.h"
#include "Map/spawn_slot.h"
#include "Map/map_bg.h"
#include "processor_copy_and_fill_loops.h"
#include "string_length_count.h"
#include "Character/character_mgr.h"
#include "Save/play_stats.h"
#include "Yakumono/yakumono.h"
#include "Character/character.h"

MissionData *gMissionData;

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

// Loads a mission's file and finds its sections; the result tells success or why it failed.
s32 LoadMissionFile(MissionData *missionData) {
    CompressibleFile file;
    CompressibleFile deliveryFile;
    char name[48];
    DataFile dataFile;
    s32 loaded = 0;
    s32 fitsStride50;
    s32 result;
    u8 *bytes = NULL;
    u32 size = 0;
    u32 listBytes;
    s32 count0;
    s32 formatZeroConditionIndex;
    s32 zero0;
    s32 count1;
    s32 count2;
    s32 listCount;
    s32 zero1;
    s32 zero2;
    s32 format;
    u8 *listEnd;
    u8 *list;
    u32 *offsets;
    s32 saveSize;
    s32 oldCount;
    s32 i;

    // Missions outside the delivery range are a plain file.
    if (missionData->mMissionId < DELIVERY_MISSION_FIRST_ID || missionData->mMissionId > DELIVERY_MISSION_LAST_ID) {
        InitFile(&file);
        if (OpenCompressibleFile(&file, missionData->mFilePath)) {
            loaded = 1;
            size = GetFileDataSize(&file);
            missionData->mMissionFile = (u8 *) AllocBlock(size);
            ReadFileData(&file, missionData->mMissionFile, 0);
            DC_FlushRange(missionData->mMissionFile, size);
            bytes = missionData->mMissionFile;
            missionData->mScriptData = NULL;
            missionData->mParamData = NULL;
            missionData->mMessages = NULL;
            missionData->mScriptDataSize = 0;
            missionData->mParamDataSize = 0;
            result = loaded;
        } else {
            result = MISSION_LOAD_FAILED;
        }
        if (IsFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    } else {
        // A delivery mission is looked for as a file first, then in the save data under the same name.
        InitFile(&deliveryFile);
        if (OpenCompressibleFile(&deliveryFile, missionData->mFilePath)) {
            missionData->mMissionFile = (u8 *) AllocBlock(GetFileTotalSize(&deliveryFile, 1));
            if (ReadFileData(&deliveryFile, missionData->mMissionFile, 0)) {
                DC_FlushRange(missionData->mMissionFile, GetFileDataSize(&deliveryFile));
                loaded = 1;
                result = loaded;
            } else {
                result = MISSION_LOAD_FAILED;
            }
        } else {
            result = MISSION_LOAD_FAILED;
        }
        if (IsFileOpen(&deliveryFile)) {
            FS_CloseFile(&deliveryFile);
        }
        if (loaded == 0) {
            char *slash = strchr(missionData->mFilePath, 0x2f);
            strcpy(name, slash != NULL ? slash + 1 : missionData->mFilePath);
            saveSize = GetSaveFileSize(gSaveFileMgr, name);
            if (saveSize == 0) {
                missionData->mMissionFile = (u8 *) AllocBlock(0x20);
            } else {
                missionData->mMissionFile = (u8 *) AllocBlock(saveSize);
            }
            // A save store that will not open gives one result; a missing or bad save file gives another.
            switch (ReadSaveFileByName(gSaveFileMgr, missionData->mMissionFile, saveSize, name)) {
                case SAVE_FILE_RESULT_OK:
                    if (saveSize > 0) {
                        DC_FlushRange(missionData->mMissionFile, saveSize);
                        loaded = 1;
                        result = loaded;
                    } else {
                        result = MISSION_LOAD_FAILED;
                    }
                    break;
                case SAVE_FILE_RESULT_NEEDS_FORMAT:
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                    result = MISSION_LOAD_FAILED;
                    break;
                case SAVE_FILE_RESULT_NO_DATA:
                case SAVE_FILE_RESULT_BAD_DATA:
                    result = MISSION_LOAD_SAVE_UNUSABLE;
                    break;
            }
        }
        // A delivery file starts with a table of offset and size pairs for its parts.
        if (loaded != 0) {
            offsets = (u32 *) missionData->mMissionFile;
            missionData->mScriptData = missionData->mMissionFile + offsets[0];
            missionData->mParamData = missionData->mMissionFile + offsets[2];
            bytes = missionData->mMissionFile + offsets[4];
            missionData->mMessages = missionData->mMissionFile + offsets[6];
            missionData->mScriptDataSize = offsets[1];
            missionData->mParamDataSize = offsets[3];
            size = offsets[5];
        }
    }
    // Look up each named list; counts come from the matching end markers.
    if (loaded != 0) {
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, bytes, size);
        missionData->mMissionInfo = FindDataFileEntry(&dataFile, "missioninfo");
        missionData->mPointList = FindDataFileEntry(&dataFile, "pointlist");
        missionData->mEventList = FindDataFileEntry(&dataFile, "eventlist");
        listEnd = FindDataFileEntry(&dataFile, "eventlistend");
        missionData->mEventCount = listEnd != NULL ? (listEnd - missionData->mEventList) / 0x58 : 0;
        missionData->mNpcList = FindDataFileEntry(&dataFile, "npclist");
        listEnd = FindDataFileEntry(&dataFile, "npclistend");
        missionData->mNpcCount = listEnd != NULL ? (listEnd - missionData->mNpcList) / 0x5c : 0;
        listCount = missionData->mNpcCount;
        // Older NPC lists have shorter records; the layout is guessed from which record sizes fit.
        if (listCount != 0) {
            list = missionData->mNpcList;
            listBytes = listEnd - list;
            CharacterSpawnFormat1 *format1List = (CharacterSpawnFormat1 *) list;
            CharacterSpawn *spawnList = (CharacterSpawn *) list;
            if (format1List->mX == 0 || format1List->mZ == 0) {
                format = 0;
            } else {
                s32 fitsStride54;
                s32 fitsStride5c;
                fitsStride50 = listBytes % 0x50 == 0 ? 1 : 0;
                fitsStride54 = listBytes % 0x54 == 0 ? 1 : 0;
                fitsStride5c = listBytes % 0x5c == 0 ? 1 : 0;
                // When two sizes fit, zero positions in the records decide between them.
                if (fitsStride50 && fitsStride54 && fitsStride5c) {
                } else if (fitsStride50 && !fitsStride54 && !fitsStride5c) {
                    format = 1;
                } else if (!fitsStride50 && fitsStride54 && !fitsStride5c) {
                    format = 2;
                } else if (!fitsStride50 && !fitsStride54 && fitsStride5c) {
                    format = 3;
                } else if (fitsStride50 && fitsStride54) {
                    format = 2;
                    oldCount = listBytes / 0x50;
                    for (i = 0; i < oldCount; i++) {
                        if (format1List[i].mX == 0 || format1List[i].mZ == 0) {
                            format = 1;
                            break;
                        }
                    }
                } else if (fitsStride50 && fitsStride5c) {
                    format = 3;
                    for (i = 0; i < listCount; i++) {
                        if (spawnList[i].mX == 0 || spawnList[i].mZ == 0) {
                            format = 1;
                            break;
                        }
                    }
                } else if (fitsStride54 && fitsStride5c) {
                    format = 3;
                    for (i = 0; i < listCount; i++) {
                        if (spawnList[i].mX == 0 || spawnList[i].mZ == 0) {
                            format = 2;
                            break;
                        }
                    }
                }
            }
            // Convert the older layouts to the current record.
            if (format == 0) {
                zero0 = 0;
                count0 = listBytes / 0x50;
                missionData->mConvertedNpcList = (CharacterSpawn *) AllocBlock(count0 * sizeof(CharacterSpawn));
                {
                    CharacterSpawn *spawn = missionData->mConvertedNpcList;
                    CharacterSpawnFormat0 *oldSpawn = (CharacterSpawnFormat0 *) list;
                    s32 i;
                    for (i = 0; i < count0; i++, spawn++, oldSpawn++) {
                        spawn->mPlayerId = oldSpawn->mPlayerId;
                        spawn->mPokemonId = zero0;
                        spawn->mYakumonoId = zero0;
                        spawn->mItemId = zero0;
                        spawn->mSpawnCharacterId = zero0;
                        spawn->mMapId = oldSpawn->mMapId;
                        spawn->mX = oldSpawn->mX;
                        spawn->mZ = oldSpawn->mZ;
                        spawn->mHeadingDegrees = oldSpawn->mDirectionDegrees;
                        spawn->mFlags = zero0;
                        spawn->mTalkMessageId = oldSpawn->mTalkMessageId;
                        spawn->mAltTalkMessageId = zero0;
                        spawn->mTalkScriptId = zero0;
                        spawn->mScriptId = oldSpawn->mScriptId;
                        for (formatZeroConditionIndex = zero0; formatZeroConditionIndex < 4;
                             formatZeroConditionIndex++) {
                            (&spawn->mFirstCondition)[formatZeroConditionIndex].mVariableId =
                                oldSpawn->mConditionWords[formatZeroConditionIndex][0];
                            (&spawn->mFirstCondition)[formatZeroConditionIndex].mOperator =
                                oldSpawn->mConditionWords[formatZeroConditionIndex][1];
                            (&spawn->mFirstCondition)[formatZeroConditionIndex].mValue =
                                oldSpawn->mConditionWords[formatZeroConditionIndex][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = count0;
            } else if (format == 1) {
                zero1 = 0;
                count1 = listBytes / 0x50;
                missionData->mConvertedNpcList = (CharacterSpawn *) AllocBlock(count1 * sizeof(CharacterSpawn));
                {
                    CharacterSpawn *spawn = missionData->mConvertedNpcList;
                    CharacterSpawnFormat1 *oldSpawn = format1List;
                    s32 i;
                    s32 conditionIndex;
                    for (i = 0; i < count1; i++, spawn++, oldSpawn++) {
                        spawn->mPlayerId = oldSpawn->mPlayerId;
                        spawn->mPokemonId = oldSpawn->mPokemonId;
                        spawn->mYakumonoId = oldSpawn->mYakumonoId;
                        spawn->mItemId = oldSpawn->mItemId;
                        spawn->mSpawnCharacterId = oldSpawn->mSpawnCharacterId;
                        spawn->mMapId = oldSpawn->mMapId;
                        spawn->mX = oldSpawn->mX;
                        spawn->mZ = oldSpawn->mZ;
                        spawn->mHeadingDegrees = oldSpawn->mDirectionDegrees;
                        spawn->mFlags = oldSpawn->mFlags;
                        spawn->mTalkMessageId = oldSpawn->mTalkMessageId;
                        spawn->mAltTalkMessageId = zero1;
                        spawn->mTalkScriptId = oldSpawn->mTalkScriptId;
                        spawn->mScriptId = oldSpawn->mScriptId;
                        for (conditionIndex = zero1; conditionIndex < 4; conditionIndex++) {
                            (&spawn->mFirstCondition)[conditionIndex].mVariableId =
                                oldSpawn->mConditionWords[conditionIndex][0];
                            (&spawn->mFirstCondition)[conditionIndex].mOperator =
                                oldSpawn->mConditionWords[conditionIndex][1];
                            (&spawn->mFirstCondition)[conditionIndex].mValue =
                                oldSpawn->mConditionWords[conditionIndex][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = count1;
            } else if (format == 2) {
                zero2 = 0;
                count2 = listBytes / 0x54;
                missionData->mConvertedNpcList = (CharacterSpawn *) AllocBlock(count2 * sizeof(CharacterSpawn));
                {
                    CharacterSpawn *spawn = missionData->mConvertedNpcList;
                    CharacterSpawnFormat2 *oldSpawn = (CharacterSpawnFormat2 *) list;
                    s32 i;
                    for (i = 0; i < count2; i++, spawn++, oldSpawn++) {
                        s32 conditionIndex;
                        spawn->mPlayerId = oldSpawn->mPlayerId;
                        spawn->mPokemonId = oldSpawn->mPokemonId;
                        spawn->mYakumonoId = oldSpawn->mYakumonoId;
                        spawn->mItemId = oldSpawn->mItemId;
                        spawn->mSpawnCharacterId = oldSpawn->mSpawnCharacterId;
                        spawn->mMapId = oldSpawn->mMapId;
                        spawn->mX = oldSpawn->mX;
                        spawn->mZ = oldSpawn->mZ;
                        spawn->mHeadingDegrees = oldSpawn->mDirectionDegrees;
                        spawn->mFlags = oldSpawn->mFlags;
                        spawn->mTalkMessageId = oldSpawn->mTalkMessageId;
                        spawn->mAltTalkMessageId = oldSpawn->mAltTalkMessageId;
                        spawn->mUnk_1c = zero2;
                        spawn->mUnk_20 = zero2;
                        spawn->mTalkScriptId = oldSpawn->mTalkScriptId;
                        spawn->mScriptId = oldSpawn->mScriptId;
                        for (conditionIndex = zero2; conditionIndex < 4; conditionIndex++) {
                            (&spawn->mFirstCondition)[conditionIndex].mVariableId =
                                oldSpawn->mConditionWords[conditionIndex][0];
                            (&spawn->mFirstCondition)[conditionIndex].mOperator =
                                oldSpawn->mConditionWords[conditionIndex][1];
                            (&spawn->mFirstCondition)[conditionIndex].mValue =
                                oldSpawn->mConditionWords[conditionIndex][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = count2;
            }
        }
        missionData->mNpcParams = FindDataFileEntry(&dataFile, "npcparam");
        missionData->mMissionTricks = FindDataFileEntry(&dataFile, "missiontrick");
        listEnd = FindDataFileEntry(&dataFile, "missiontrickend");
        missionData->mMissionTrickCount = listEnd != NULL ? (listEnd - missionData->mMissionTricks) / 0x30 : 0;
        missionData->mMissionScores = FindDataFileEntry(&dataFile, "missionscore");
        listEnd = FindDataFileEntry(&dataFile, "missionscoreend");
        missionData->mMissionScoreCount = listEnd != NULL ? (listEnd - missionData->mMissionScores) / 0x10 : 0;
        missionData->mMapEvents = FindDataFileEntry(&dataFile, "mapevent");
        listEnd = FindDataFileEntry(&dataFile, "mapeventend");
        missionData->mMapEventCount = listEnd != NULL ? (listEnd - missionData->mMapEvents) / 0x3c : 0;
        missionData->mYakuMessages = FindDataFileEntry(&dataFile, "yakumsg");
        listEnd = FindDataFileEntry(&dataFile, "yakumsgend");
        missionData->mYakuMessageCount = listEnd != NULL ? (listEnd - missionData->mYakuMessages) / 0x40 : 0;
        missionData->mLoadedData = (MissionDataView *) &missionData->mMissionInfo;
    }
    return result;
}

#pragma explicit_zero_data on
static char gEmptyPathString[] = "";

#pragma explicit_zero_data reset
static char gMissionDir[] = "mission/";

s32 LoadRequestedMission(MissionData *data) {
    MissionData *view;
    s32 scenarioIndex;
    ScenarioListEntry *entry;

    UnloadMissionFile(data);
    data->mMissionId = data->mRequestedId;
    if (data->mMissionId != -1) {
        if (data->mMissionId >= 0x1000) {
            if (data->mMissionId < DELIVERY_MISSION_FIRST_ID || data->mMissionId > DELIVERY_MISSION_LAST_ID) {
                view = gMissionData;
                scenarioIndex = data->mMissionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                entry = view->mScenarioList + scenarioIndex;
                strcpy(data->mFilePath, gMissionDir);
                strcat(data->mFilePath, entry->mFileStem);
                strcpy(data->mScriptFilePath, "mission/script_");
                strcat(data->mScriptFilePath, entry->mFileStem);
                strcpy(data->mParamFilePath, "mission/param_");
                strcat(data->mParamFilePath, entry->mFileStem);
            } else {
                view = gMissionData;
                scenarioIndex = data->mMissionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                entry = view->mScenarioList + scenarioIndex;
                strcpy(data->mFilePath, gMissionDir);
                strcat(data->mFilePath, entry->mFileStem);
            }
        }
        return LoadMissionFile(data);
    }
    return MISSION_LOAD_NONE;
}

void LoadMapMission(MissionData *data, s32 playerIndex, s32 mapId) {
    char path[64];
    char scriptPath[64];
    char paramPath[64];

    UnloadMissionFile(data);
    data->mMissionId = MISSION_ID_NONE;
    GetMissionFilePaths(gMissionData, playerIndex, mapId, path, scriptPath, paramPath);
    if (strlen(path) != 0) {
        strcpy(data->mFilePath, gMissionDir);
        strcat(data->mFilePath, path);
    }
    if (strlen(scriptPath) != 0) {
        strcpy(data->mScriptFilePath, gMissionDir);
        strcat(data->mScriptFilePath, scriptPath);
    }
    if (strlen(paramPath) != 0) {
        strcpy(data->mParamFilePath, gMissionDir);
        strcat(data->mParamFilePath, paramPath);
    }
    LoadMissionFile(data);
}

// Gives the script run on arriving at a map record, if one applies.
BOOL FindMapArrivalScript(MissionData *data, s32 mapId, s32 arrivalIndex, u32 *scriptId) {
    MapEventEntry *entry;
    s32 i;

    if (data->mLoadedData != NULL && data->mLoadedData->mMapEventCount != 0) {
        entry = data->mLoadedData->mMapEvents;
        for (i = 0; i < data->mLoadedData->mMapEventCount; i++, entry++) {
            if (entry->mMapId == mapId &&
                (entry->mArrivalRecordIndex == MAP_EVENT_ANY || entry->mArrivalRecordIndex == arrivalIndex) &&
                CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                *scriptId = entry->mScriptId;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Gives the script run on leaving a map by an exit, and whether the map change goes on.
BOOL FindMapExitScript(MissionData *data, s32 mapId, s32 exitIndex, u32 *scriptId, u8 *allowsChange) {
    MapEventEntry *entry;
    s32 i;

    if (data->mLoadedData != NULL && data->mLoadedData->mMapEventCount != 0) {
        entry = data->mLoadedData->mMapEvents;
        for (i = 0; i < data->mLoadedData->mMapEventCount; i++, entry++) {
            if (entry->mMapId == mapId &&
                (entry->mExitEntryIndex == MAP_EVENT_ANY || entry->mExitEntryIndex == exitIndex) &&
                CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                *scriptId = entry->mScriptId;
                *allowsChange = entry->mAllowsMapChange != 0 ? 1 : 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Script of the first Yaku entry that has one, fits the character and passes its conditions
s32 FindYakuScriptId(MissionData *data, Character *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != NULL && data->mLoadedData != NULL && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mScriptId == 0) {
                continue;
            }
            mapId = character->mAccessMap != NULL ? character->mAccessMap->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (!(entry->mPokemonId != 0 &&
                  (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                   character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) &&
                  (entry->mPokemonId >= 0x4000
                       ? (entry->mPokemonId == character->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch)
                       : (entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch)) != 0) &&
                !(entry->mYakumonoId != 0 && character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                  (entry->mYakumonoId >= 0x4000
                       ? (entry->mYakumonoId == character->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch)
                       : (entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch)) != 0) &&
                (entry->mSpawnCharacterId == 0 || entry->mSpawnCharacterId != character->mSpawnCharacterId)) {
                continue;
            }
            if (CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                return entry->mScriptId;
            }
        }
    }
    return 0;
}

// Message of the first Yaku entry that has one, fits the character and passes its conditions
s32 FindYakuMessageId(MissionData *data, Character *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != NULL && data->mLoadedData != NULL && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mMessageId == 0) {
                continue;
            }
            mapId = character->MapAccess::mAccessMap != 0 ? character->MapAccess::mAccessMap->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (!(entry->mPokemonId != 0 &&
                  (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                   character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) &&
                  (entry->mPokemonId >= 0x4000
                       ? (entry->mPokemonId == character->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch)
                       : (entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch)) != 0) &&
                !(entry->mYakumonoId != 0 && character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                  (entry->mYakumonoId >= 0x4000
                       ? (entry->mYakumonoId == character->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch)
                       : (entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch)) != 0) &&
                (entry->mSpawnCharacterId == 0 || entry->mSpawnCharacterId != character->mSpawnCharacterId)) {
                continue;
            }
            if (CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                return entry->mMessageId;
            }
        }
    }
    return 0;
}

// The queued script of the first mission entry that fits this character and map and whose conditions hold.
s32 FindYakuQueuedScriptId(MissionData *data, Character *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != NULL && data->mLoadedData != NULL && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mQueuedScriptId == 0) {
                continue;
            }
            mapId = character->MapAccess::mAccessMap != 0 ? character->MapAccess::mAccessMap->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            // High ids name one spawned character, low ids every character of a kind.
            if (!(entry->mPokemonId != 0 &&
                  (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                   character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) &&
                  (entry->mPokemonId >= 0x4000
                       ? (entry->mPokemonId == character->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch)
                       : (entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch)) != 0) &&
                !(entry->mYakumonoId != 0 && character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                  (entry->mYakumonoId >= 0x4000
                       ? (entry->mYakumonoId == character->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch)
                       : (entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch)) != 0) &&
                (entry->mSpawnCharacterId == 0 || entry->mSpawnCharacterId != character->mSpawnCharacterId)) {
                continue;
            }
            if (CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                return entry->mQueuedScriptId;
            }
        }
    }
    return 0;
}

// The script an entry names for when a yakumono's help is done, or 0 when none applies.
s32 FindYakuHelpDoneScriptId(MissionData *data, Yakumono *yakumono) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 mapId;
    YakuMessageEntry *entry;

    if (yakumono != NULL && data->mLoadedData != NULL && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mHelpDoneScriptId == 0) {
                continue;
            }
            mapId = yakumono->MapAccess::mAccessMap != 0 ? yakumono->MapAccess::mAccessMap->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (!(entry->mPokemonId != 0 &&
                  (yakumono->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                   yakumono->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) &&
                  (entry->mPokemonId >= 0x4000
                       ? (entry->mPokemonId == yakumono->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch)
                       : (entry->mPokemonId == yakumono->GetCharacterId() ? 1 : noPokemonIdMatch)) != 0) &&
                !(entry->mYakumonoId != 0 && yakumono->GetCharacterKind() == CHARACTER_KIND_YAKUMONO &&
                  (entry->mYakumonoId >= 0x4000
                       ? (entry->mYakumonoId == yakumono->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch)
                       : (entry->mYakumonoId == yakumono->GetCharacterId() ? 1 : noYakumonoIdMatch)) != 0) &&
                (entry->mSpawnCharacterId == 0 || entry->mSpawnCharacterId != yakumono->mSpawnCharacterId)) {
                continue;
            }
            if (CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                return entry->mHelpDoneScriptId;
            }
        }
    }
    return 0;
}

s32 GetMissionFilePaths(MissionData *data, s32 playerIndex, s32 mapId, char *path, char *scriptPath, char *paramPath) {
    strcpy(path, gEmptyPathString);
    strcpy(scriptPath, gEmptyPathString);
    strcpy(paramPath, gEmptyPathString);
    return 1;
}

BOOL DoesMissionPathDiffer(MissionData *data, s32 playerIndex, s32 mapId, s32 newMapId) {
    char path[64];
    char scriptPath[64];
    char paramPath[64];
    char otherPath[64];
    char otherScriptPath[64];
    char otherParamPath[64];

    GetMissionFilePaths(data, playerIndex, mapId, path, scriptPath, paramPath);
    GetMissionFilePaths(data, playerIndex, newMapId, otherPath, otherScriptPath, otherParamPath);
    return strcmp(path, otherPath) != 0 || strcmp(scriptPath, otherScriptPath) != 0 ||
           strcmp(paramPath, otherParamPath) != 0;
}

// The seven delivery entries go into scenario list slots 57 to 63
void CopyDeliveriesToScenarioList(MissionData *data) {
    DeliveryMission *deliveries = gGameData->mDeliveryMissions.mEntries;
    s32 i;
    for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
        data->mScenarioList[i + 57] = *(ScenarioListEntry *) &deliveries[i];
    }
}
