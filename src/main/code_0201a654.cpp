#include "main/code_0201a654.h"
#include "types.h"
#include "main/code_0201b854.h"
#include "main/code_02053f70.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "cpu_copy_fill_2.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02059db8.h"
#include "main/code_02092d04.h"
#include "main/code_0200f410.h"
#include "main/code_0201c424.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"

#pragma explicit_zero_data on
static char gEmptyPathString[] = "";
#pragma explicit_zero_data reset
static char data_020e5224[] = "mission/";

s32 func_0201b088(MissionData *data) {
    Unk020f18b4 *view;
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
                func_020d59ac(data->mFilePath, data_020e5224);
                func_020d5918(data->mFilePath, entry->mFileStem);
                func_020d59ac(data->mScriptFilePath, "mission/script_");
                func_020d5918(data->mScriptFilePath, entry->mFileStem);
                func_020d59ac(data->mParamFilePath, "mission/param_");
                func_020d5918(data->mParamFilePath, entry->mFileStem);
            } else {
                view = gMissionData;
                scenarioIndex = data->mMissionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                entry = view->mScenarioList + scenarioIndex;
                func_020d59ac(data->mFilePath, data_020e5224);
                func_020d5918(data->mFilePath, entry->mFileStem);
            }
        }
        return LoadMissionFile(data);
    }
    return 0;
}

void func_0201afe4(MissionData *data, s32 b, s32 c) {
    char path[64];
    char scriptPath[64];
    char paramPath[64];

    UnloadMissionFile(data);
    data->mMissionId = 0x1000;
    func_0201a904(gMissionData, b, c, path, scriptPath, paramPath);
    if (strlen((const u8 *) path) != 0) {
        func_020d59ac(data->mFilePath, data_020e5224);
        func_020d5918(data->mFilePath, path);
    }
    if (strlen((const u8 *) scriptPath) != 0) {
        func_020d59ac(data->mScriptFilePath, data_020e5224);
        func_020d5918(data->mScriptFilePath, scriptPath);
    }
    if (strlen((const u8 *) paramPath) != 0) {
        func_020d59ac(data->mParamFilePath, data_020e5224);
        func_020d5918(data->mParamFilePath, paramPath);
    }
    LoadMissionFile(data);
}

BOOL func_0201af48(Unk020f18b4 *data, s32 b, s32 c, u32 *d) {
    MapEventEntry *entry;
    s32 i;

    if (data->mLoadedData != 0 && data->mLoadedData->mMapEventCount != 0) {
        entry = data->mLoadedData->mMapEvents;
        for (i = 0; i < data->mLoadedData->mMapEventCount; i++, entry++) {
            if (entry->mUnk_00 == b && (entry->mUnk_04 == -2 || entry->mUnk_04 == c) &&
                CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                *d = entry->mUnk_02;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL func_0201ae9c(Unk020f18b4 *data, s32 b, s32 c, u32 *d, u8 *e) {
    MapEventEntry *entry;
    s32 i;

    if (data->mLoadedData != 0 && data->mLoadedData->mMapEventCount != 0) {
        entry = data->mLoadedData->mMapEvents;
        for (i = 0; i < data->mLoadedData->mMapEventCount; i++, entry++) {
            if (entry->mUnk_00 == b && (entry->mUnk_06 == -2 || entry->mUnk_06 == c) &&
                CheckCondition(gMissionState, &entry->mFirstCondition) &&
                CheckCondition(gMissionState, &entry->mSecondCondition) &&
                CheckCondition(gMissionState, &entry->mThirdCondition) &&
                CheckCondition(gMissionState, &entry->mFourthCondition)) {
                *d = entry->mUnk_02;
                *e = entry->mUnk_08 != 0 ? 1 : 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Script of the first Yaku entry that has one, fits the character and passes its conditions
s32 FindYakuScriptId(Unk020f18b4 *data, Unk02003260A *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 isMatch;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != 0 && data->mLoadedData != 0 && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mScriptId == 0) {
                continue;
            }
            mapId = character->mMap != 0 ? character->mMap->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (entry->mPokemonId != 0 && (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4)) {
                if (entry->mPokemonId >= 0x4000) {
                    isMatch = entry->mPokemonId == character->mUnk_478 ? 1 : noPokemonOwnIdMatch;
                } else {
                    isMatch = entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mYakumonoId != 0 && character->GetCharacterKind() == 5) {
                if (entry->mYakumonoId >= 0x4000) {
                    isMatch = entry->mYakumonoId == character->mUnk_478 ? 1 : noYakumonoOwnIdMatch;
                } else {
                    isMatch = entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mCharacterId == 0 || entry->mCharacterId != character->mUnk_478) {
                continue;
            }
        L_match:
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
s32 FindYakuMessageId(Unk020f18b4 *data, Character *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 isMatch;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != 0 && data->mLoadedData != 0 && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mMessageId == 0) {
                continue;
            }
            mapId = character->MapAccess::mUnk_00 != 0 ? character->MapAccess::mUnk_00->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (entry->mPokemonId != 0 && (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4)) {
                if (entry->mPokemonId >= 0x4000) {
                    isMatch = entry->mPokemonId == character->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch;
                } else {
                    isMatch = entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mYakumonoId != 0 && character->GetCharacterKind() == 5) {
                if (entry->mYakumonoId >= 0x4000) {
                    isMatch = entry->mYakumonoId == character->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch;
                } else {
                    isMatch = entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mCharacterId == 0 || entry->mCharacterId != character->mSpawnCharacterId) {
                continue;
            }
        L_match:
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

s32 FindYakuQueuedScriptId(Unk020f18b4 *data, Character *character) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 isMatch;
    s32 mapId;
    YakuMessageEntry *entry;

    if (character != 0 && data->mLoadedData != 0 && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mQueuedScriptId == 0) {
                continue;
            }
            mapId = character->MapAccess::mUnk_00 != 0 ? character->MapAccess::mUnk_00->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (entry->mPokemonId != 0 && (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4)) {
                if (entry->mPokemonId >= 0x4000) {
                    isMatch = entry->mPokemonId == character->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch;
                } else {
                    isMatch = entry->mPokemonId == character->GetCharacterId() ? 1 : noPokemonIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mYakumonoId != 0 && character->GetCharacterKind() == 5) {
                if (entry->mYakumonoId >= 0x4000) {
                    isMatch = entry->mYakumonoId == character->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch;
                } else {
                    isMatch = entry->mYakumonoId == character->GetCharacterId() ? 1 : noYakumonoIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mCharacterId == 0 || entry->mCharacterId != character->mSpawnCharacterId) {
                continue;
            }
        L_match:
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

s32 FindYakuHelpDoneScriptId(Unk020f18b4 *data, Yakumono *yakumono) {
    s32 i;
    s32 noMapId = 0;
    s32 noPokemonOwnIdMatch = 0;
    s32 noPokemonIdMatch = 0;
    s32 noYakumonoOwnIdMatch = 0;
    s32 noYakumonoIdMatch = 0;
    s32 isMatch;
    s32 mapId;
    YakuMessageEntry *entry;

    if (yakumono != 0 && data->mLoadedData != 0 && data->mLoadedData->mYakuMessageCount != 0) {
        entry = data->mLoadedData->mYakuMessages;
        for (i = 0; i < data->mLoadedData->mYakuMessageCount; i++, entry++) {
            if (entry->mHelpDoneScriptId == 0) {
                continue;
            }
            mapId = yakumono->MapAccess::mUnk_00 != 0 ? yakumono->MapAccess::mUnk_00->mMapId : noMapId;
            if (entry->mMapId != 0 && entry->mMapId != mapId) {
                continue;
            }
            if (entry->mPokemonId != 0 && (yakumono->GetCharacterKind() == 3 || yakumono->GetCharacterKind() == 4)) {
                if (entry->mPokemonId >= 0x4000) {
                    isMatch = entry->mPokemonId == yakumono->mSpawnCharacterId ? 1 : noPokemonOwnIdMatch;
                } else {
                    isMatch = entry->mPokemonId == yakumono->GetCharacterId() ? 1 : noPokemonIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mYakumonoId != 0 && yakumono->GetCharacterKind() == 5) {
                if (entry->mYakumonoId >= 0x4000) {
                    isMatch = entry->mYakumonoId == yakumono->mSpawnCharacterId ? 1 : noYakumonoOwnIdMatch;
                } else {
                    isMatch = entry->mYakumonoId == yakumono->GetCharacterId() ? 1 : noYakumonoIdMatch;
                }
                if (isMatch != 0) {
                    goto L_match;
                }
            }
            if (entry->mCharacterId == 0 || entry->mCharacterId != yakumono->mSpawnCharacterId) {
                continue;
            }
        L_match:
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

s32 func_0201a904(Unk020f18b4 *data, s32 b, s32 c, char *path, char *scriptPath, char *paramPath) {
    func_020d59ac(path, gEmptyPathString);
    func_020d59ac(scriptPath, gEmptyPathString);
    func_020d59ac(paramPath, gEmptyPathString);
    return 1;
}

BOOL func_0201a8a8(Unk020f18b4 *data, s32 b, s32 c, s32 d) {
    char path[64];
    char scriptPath[64];
    char paramPath[64];
    char otherPath[64];
    char otherScriptPath[64];
    char otherParamPath[64];

    func_0201a904(data, b, c, path, scriptPath, paramPath);
    func_0201a904(data, b, d, otherPath, otherScriptPath, otherParamPath);
    return func_020d580c(path, otherPath) != 0 || func_020d580c(scriptPath, otherScriptPath) != 0 ||
           func_020d580c(paramPath, otherParamPath) != 0;
}

// The seven delivery entries go into scenario list slots 57 to 63
void CopyDeliveriesToScenarioList(Unk020f18b4 *data) {
    DeliveryMission *deliveries = gGameData->mDeliveryMissions.mEntries;
    s32 i;
    for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
        data->mScenarioList[i + 57] = *(ScenarioListEntry *) &deliveries[i];
    }
}

s32 func_0201a7b0(s64 value) {
    s64 result = (value >> 9) / 32;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

s32 func_0201a788(s64 value) {
    s64 result = (value >> 9) / 48;
    if ((u64) result > 0x7fffffff) {
        return 0x7fffffff;
    }
    return result;
}

s32 func_0201a764(s64 value) {
    return (u64) ((value >> 12) * 62) / 0xa00;
}

void ClearStoredPlayStats(StoredPlayStats *stored) {
    MI_CpuFill8(stored, 0, 0x4fc);
    stored->mIsWritten = 0;
}

void SavePlayStats(PlayStats *stats, SaveData *save) {
    RefreshAllTotalStats(stats);
    save->mPlayStats.mIsWritten = 1;
    MI_CpuCopy8(stats, &save->mPlayStats.mStatValues, 0xac);
    MI_CpuCopy8(stats->mAssistStats, &save->mPlayStats.mAssistStats, 0x4c);
    MI_CpuCopy8(stats->mZukanStats, &save->mPlayStats.mZukanStats, 0x358);
    MI_CpuCopy8(stats->mMapStats, &save->mPlayStats.mMapStats, 0x74);
    MI_CpuCopy8(stats->mUnk_4c4, &save->mPlayStats.mUnk_4c8, 0x31);
}

void LoadPlayStats(PlayStats *stats, SaveData *save) {
    MI_CpuCopy8(&save->mPlayStats.mStatValues, stats, 0xac);
    MI_CpuCopy8(&save->mPlayStats.mAssistStats, stats->mAssistStats, 0x4c);
    MI_CpuCopy8(&save->mPlayStats.mZukanStats, stats->mZukanStats, 0x358);
    MI_CpuCopy8(&save->mPlayStats.mMapStats, stats->mMapStats, 0x74);
    MI_CpuCopy8(&save->mPlayStats.mUnk_4c8, stats->mUnk_4c4, 0x31);
    RefreshAllTotalStats(stats);
}
