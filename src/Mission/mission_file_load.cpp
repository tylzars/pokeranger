#include "Mission/mission_file_load.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_relocate.h"
#include "File/data_file_load.h"
#include "Runtime/string_compare_n_and_find_char.h"
#include "Runtime/string_copy.h"
#include "file_open_read_and_seek.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Mode/game.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Map/spawn_slot.h"

#pragma thumb on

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

#pragma thumb off
