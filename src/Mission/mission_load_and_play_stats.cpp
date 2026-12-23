#include "Mission/mission_load_and_play_stats.h"
#include "types.h"
#include "Mission/mission_data_and_triggers.h"
#include "Map/map_bg.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "processor_copy_and_fill_loops.h"
#include "string_length_count.h"
#include "Character/character_mgr.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/play_stats.h"
#include "Mission/mission_file_load.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/spawn_slot.h"
#include "Yakumono/yakumono.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_talk.h"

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

s32 ConvertWalkedDistance(s64 value) {
    s64 result = (value >> 9) / 32;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

s32 ConvertRiddenDistance(s64 value) {
    s64 result = (value >> 9) / 48;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

// First step from the total line length stat to the number shown.
s32 ConvertLineLength(s64 value) {
    return (u64) ((value >> 12) * 62) / 0xa00;
}

void ClearStoredPlayStats(StoredPlayStats *stored) {
    MI_CpuFill8(stored, 0, sizeof(*stored));
    stored->mIsWritten = 0;
}

void SavePlayStats(PlayStats *stats, SaveData *save) {
    RefreshAllTotalStats(stats);
    save->mPlayStats.mIsWritten = 1;
    MI_CpuCopy8(stats, &save->mPlayStats.mStatValues, sizeof(save->mPlayStats.mStatValues));
    MI_CpuCopy8(stats->mAssistStats, &save->mPlayStats.mAssistStats, sizeof(save->mPlayStats.mAssistStats));
    MI_CpuCopy8(stats->mZukanStats, &save->mPlayStats.mZukanStats, sizeof(save->mPlayStats.mZukanStats));
    MI_CpuCopy8(stats->mMapStats, &save->mPlayStats.mMapStats, sizeof(save->mPlayStats.mMapStats));
    MI_CpuCopy8(stats->mUnk_4c4, &save->mPlayStats.mUnk_4c8, sizeof(save->mPlayStats.mUnk_4c8));
}

void LoadPlayStats(PlayStats *stats, SaveData *save) {
    MI_CpuCopy8(&save->mPlayStats.mStatValues, stats, sizeof(save->mPlayStats.mStatValues));
    MI_CpuCopy8(&save->mPlayStats.mAssistStats, stats->mAssistStats, sizeof(save->mPlayStats.mAssistStats));
    MI_CpuCopy8(&save->mPlayStats.mZukanStats, stats->mZukanStats, sizeof(save->mPlayStats.mZukanStats));
    MI_CpuCopy8(&save->mPlayStats.mMapStats, stats->mMapStats, sizeof(save->mPlayStats.mMapStats));
    MI_CpuCopy8(&save->mPlayStats.mUnk_4c8, stats->mUnk_4c4, sizeof(save->mPlayStats.mUnk_4c8));
    RefreshAllTotalStats(stats);
}
