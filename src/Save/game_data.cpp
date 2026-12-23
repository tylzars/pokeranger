#include "Save/game_data.h"
#include "File/compressible_file.h"
#include "Input/input_mgr.h"
#include "processor_copy_and_fill_loops.h"
#include "Mission/mission_state.h"
#include "Sound/sound_mgr.h"
#include "Runtime/memory_clear.h"
#include "Mode/mode_mgr.h"
#include "Player/player.h"
#include "Pokemon/pokemon_data_table.h"
#include "File/data_file_load.h"

static s32 gInitialPlayerKind;

const u32 gExcludedVariableIds[4] = {0x78, 0x7b, 0xd1, 0xd5};

static u8 gPokemonMaxBonus;
// Never written: the three global bonuses stay 0.
static u8 gReviveMaxBonus;
static u8 gHpMaxBonus;
GameData *gGameData;
static u8 gInitialLevel = 1;
static u8 gInitialRank = 1;
s32 gMenuKeysEnabled = 1;
static char gSetDelivery002DatName[] = "mission/set_delivery002.dat";
static char gSetDelivery004DatName[] = "mission/set_delivery004.dat";
static char gSetDelivery005DatName[] = "mission/set_delivery005.dat";
static char gSetDelivery007DatName[] = "mission/set_delivery007.dat";
static char gSetDelivery001DatName[] = "mission/set_delivery001.dat";
static char gSetDelivery003DatName[] = "mission/set_delivery003.dat";
static char gSetDelivery006DatName[] = "mission/set_delivery006.dat";
static char gSetDelivery008DatName[] = "mission/set_delivery008.dat";
const DeliveryMissionPaths gDeliveryMissionPaths = {
    {gSetDelivery001DatName, gSetDelivery002DatName, gSetDelivery003DatName, gSetDelivery004DatName,
     gSetDelivery005DatName, gSetDelivery006DatName, gSetDelivery007DatName, gSetDelivery008DatName}};
static const MissionProgressRow gMissionProgressTable[13] = {
    {13, MISSION_ID_THE_FIORE_TEMPLE},
    {12, MISSION_ID_HIDEOUT_INFILTRATION},
    {11, MISSION_ID_AQUAMOLE_TO_THE_NORTH},
    {10, MISSION_ID_FIND_THE_AQUAMOLE_PARTS},
    {9, MISSION_ID_INVESTIGATE_THE_FACTORY},
    {8, MISSION_ID_THE_WAYWARD_WANDERER},
    {7, MISSION_ID_CLEAR_THE_ROCKFALLS},
    {6, MISSION_ID_WHERES_POLITOED},
    {5, MISSION_ID_GRIMER_OUTBREAK},
    {4, MISSION_ID_FALL_CITY_CASE_LOG},
    {3, MISSION_ID_ESCORT_THE_PROFESSOR},
    {1, MISSION_ID_DONT_FEAR_FAILURE},
    {0, 0},
};

void RefreshAllTotalStats(PlayStats *stats) {
    RefreshTotalStats(stats, 0x21000000, 0);
    RefreshTotalStats(stats, 0x13000000, 0);
}

void LoadDeliveryMissions() {
    DeliveryMissionPaths paths = gDeliveryMissionPaths;
    s32 i;
    for (i = 0; i < 8; i++) {
        CompressibleFile compressibleFile;
        InitFile(&compressibleFile);
        if (OpenCompressibleFile(&compressibleFile, paths.mPaths[i])) {
            DeliveryMissionFile *data = (DeliveryMissionFile *) AllocBlock(GetFileTotalSize(&compressibleFile, 1));
            ReadFileData(&compressibleFile, data, 0);
            DC_FlushRange(data, GetFileDataSize(&compressibleFile));
            RegisterDeliveryMission(gGameData, data);
            FreeBlock(data);
        }
        if (IsFileOpen(&compressibleFile)) {
            FS_CloseFile(&compressibleFile);
        }
    }
}

void InitCommonData(CommonData *commonData) {
    MI_CpuFill8(commonData, 0, sizeof(CommonData));
    commonData->mTextSpeed = 1;
    commonData->mKeyLayout = 1;
    commonData->mMessageWindowStyle = 1;
    commonData->mUnk_0003 = 2;
    commonData->mStampState = STAMP_STATE_NONE;
    commonData->mDeliveryFlags = 0;
    commonData->mRandomPlayerId = ComputeRandomFromMacAndTime();
}

void InitSaveData(SaveData *save) {
    s32 i;
    s32 j;
    s32 k;
    MI_CpuFill8(save, 0, sizeof(*save));
    save->mUnk_0001 = 0;
    save->mUnk_0003 = 0;
    save->mName.mChars[0] = 0;
    save->mPlayerKind = gInitialPlayerKind;
    for (i = 0; i < 0x100; i++) {
        save->mVariables.mValues[i] = 0;
    }
    for (i = 0; i < 0x7b; i++) {
        ItemTable *itemTable = gItemTable;
        save->mSecondaryVariables.mValues[i] = i != 0 ? itemTable->mFlagData[i & 0xffff].mStartValue : 0;
    }
    for (i = 0; i < 0x25; i++) {
        save->mTrialClearFlags.mFlags[i] = 0;
    }
    save->mVariables.mValues[0x69] = 1;
    save->mVariables.mValues[0xcd] = 0xdac;
    save->mVariables.mValues[0xcf] = 0x1388;
    save->mVariables.mValues[0x7e] = 0xc350;
    for (j = 0; j < 0xd6; j++) {
        save->mZukanStates.mStates[j] = 0;
    }
    for (i = 0; i < 0x90; i++) {
        if (i > 18) {
            save->mDictionaryStates.mStates[i] = 0;
        } else {
            save->mDictionaryStates.mStates[i] = 1;
        }
    }
    ClearStoredPlayStats(&save->mPlayStats);
    save->mRank = gInitialRank;
    save->mLevel = gInitialLevel;
    save->mReviveCount = 999;
    save->mHp = 999;
    save->mPartnerGauge = 0;
    save->mPartnerGaugeFraction = 0;
    save->mReviveMaxBonus = 0;
    save->mHpMaxBonus = 0;
    save->mPokemonMaxBonus = 0;
    // An odd value, so it is never zero.
    s32 tick = OS_GetTick();
    save->mMapRandomValue = tick | 1;
    for (i = 0; i < 0x41; i++) {
        save->mMissionRecords.mRecords[i].mStatus = 0;
        save->mMissionRecords.mRecords[i].mIsCompleted = 0;
        save->mMissionRecords.mRecords[i].mUnk_04 = 0x14996ff;
    }
    save->mParty.mIsWritten = 0;
    save->mScriptFields.mIsWritten = 0;
    save->mMissionState.mIsWritten = 0;
    save->mMapObjectRecords.mHasRecords = 0;
    save->mMapState.mIsWritten = 0;
}

void GameData::SetupNewGame() {
    SaveData *saveData = new SaveData;
    InitSaveData(saveData);
    ApplySaveData(this, saveData);
    delete saveData;
}

// Loading a save leaves a one-player game; the saved mission is taken only when one was written.
void ApplySaveData(GameData *game, SaveData *save) {
    LoadPlayStats(gPlayStats, save);
    MI_CpuCopy8(save, &game->mSaveData, sizeof(game->mSaveData));
    game->mLocalPlayerIndex = 0;
    SetLocalRecordIndex(game);
    game->mPlayerInputIndices[0] = 0;
    game->mPlayerCount = 1;
    CopyPlayerRecordFromSaveData(game->mPlayerRecords, save);
    if (save->mMissionState.mIsWritten != 0) {
        gMissionData->mRequestedId = save->mMissionState.mMissionId;
        game->mNextMissionId = save->mMissionState.mMissionId;
        game->mNextMissionInfoIndex = save->mMissionState.mMissionInfoIndex;
        game->mNextMapId = save->mMissionState.mMapId;
        game->mNextIsFreeMode = save->mMissionState.mIsFreeMode;
        game->mUnk_7429 = save->mMissionState.mUnk_11;
    }
    gGameData->AddPendingCountToStat();
}

SaveData *GetSaveData(GameData *game) {
    return &game->mSaveData;
}

void ResetSaveData(GameData *game) {
    InitSaveData(&game->mSaveData);
}

u32 GetPlayerId(PlayerRecord *record) {
    if (record->mPlayerKind == 0) {
        return 1;
    }
    return 2;
}

void CopyPlayerRecordFromSaveData(PlayerRecord *record, SaveData *save) {
    u16 *name = save->mName.mChars;
    s32 i;
    for (i = 0; i < 16; i++) {
        record->mName[i] = *name++;
    }
    record->mName[15] = 0;
    record->mPlayerKind = save->mPlayerKind;
    for (i = 0; i < 0x100; i++) {
        record->mVariables[i] = save->mVariables.mValues[i];
    }
    for (i = 0; i < 0x7b; i++) {
        record->mSecondaryVariables[i] = save->mSecondaryVariables.mValues[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (save->mZukanStates.mStates[i] == 1) {
            record->mZukanStates[i] = ZUKAN_STATE_SEEN;
        } else if (save->mZukanStates.mStates[i] == 2) {
            record->mZukanStates[i] = ZUKAN_STATE_CAPTURED;
        } else {
            record->mZukanStates[i] = ZUKAN_STATE_NONE;
        }
    }
    for (i = 0; i < 0x90; i++) {
        record->mDictionaryStates[i] = save->mDictionaryStates.mStates[i];
    }
    for (i = 0; i < 0x41; i++) {
        record->mMissionRecords[i].mStatus = save->mMissionRecords.mRecords[i].mStatus;
        record->mMissionRecords[i].mIsCompleted = save->mMissionRecords.mRecords[i].mIsCompleted;
        record->mMissionRecords[i].mUnk_04 = save->mMissionRecords.mRecords[i].mUnk_04;
    }
    record->mRank = save->mRank;
    record->mLevel = save->mLevel;
    record->mExperience = save->mExperience;
    record->mReviveCount = save->mReviveCount;
    record->mHp = save->mHp;
    record->mPartnerGauge = save->mPartnerGauge;
    record->mPartnerGaugeFraction = save->mPartnerGaugeFraction;
    record->mReviveMaxBonus = save->mReviveMaxBonus;
    record->mHpMaxBonus = save->mHpMaxBonus;
    record->mPokemonMaxBonus = save->mPokemonMaxBonus;
    // Stats and variables that follow from the saved values are worked out again.
    RefreshLevelStats(record);
    SyncStatusVariables(record);
    SetProgressVariable(record);
    if (gGameData->IsSaveLoadedWithStatZero() != FALSE) {
        record->mVariables[0xd7] = 1;
    } else {
        record->mVariables[0xd7] = 0;
    }
    if (record->mMissionRecords[0x3a].mStatus == MISSION_STATUS_COMPLETED) {
        UnlockDeliveryMission(gGameData, MISSION_ID_RESCUE_CELEBI);
    }
    if (record->mMissionRecords[0x3b].mStatus == MISSION_STATUS_COMPLETED) {
        UnlockDeliveryMission(gGameData, MISSION_ID_FIND_MEW_THE_MIRAGE);
    }
}

void SavePlayerRecord(PlayerRecord *record, SaveData *save) {
    u16 *name = record->mName;
    s32 i;
    for (i = 0; i < 16; i++) {
        save->mName.mChars[i] = name[i];
    }
    save->mPlayerKind = record->mPlayerKind;
    for (i = 0; i < 0x100; i++) {
        save->mVariables.mValues[i] = record->mVariables[i];
    }
    for (i = 0; i < 0x7b; i++) {
        save->mSecondaryVariables.mValues[i] = record->mSecondaryVariables[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (IsZukanEntrySeenOnly(record, i) != FALSE) {
            save->mZukanStates.mStates[i] = 1;
        } else if (IsZukanEntryCaptured(record, i) != FALSE) {
            save->mZukanStates.mStates[i] = 2;
        } else {
            save->mZukanStates.mStates[i] = 0;
        }
    }
    for (i = 0; i < 0x90; i++) {
        save->mDictionaryStates.mStates[i] = record->mDictionaryStates[i];
    }
    for (i = 0; i < 0x41; i++) {
        save->mMissionRecords.mRecords[i].mStatus = record->mMissionRecords[i].mStatus;
        save->mMissionRecords.mRecords[i].mIsCompleted = record->mMissionRecords[i].mIsCompleted;
        save->mMissionRecords.mRecords[i].mUnk_04 = record->mMissionRecords[i].mUnk_04;
    }
    save->mRank = record->mRank;
    save->mLevel = record->mLevel;
    save->mExperience = record->mExperience;
    save->mReviveCount = record->mReviveCount;
    save->mHp = record->mHp;
    save->mPartnerGauge = record->mPartnerGauge;
    save->mPartnerGaugeFraction = record->mPartnerGaugeFraction;
    save->mReviveMaxBonus = record->mReviveMaxBonus;
    save->mHpMaxBonus = record->mHpMaxBonus;
    save->mPokemonMaxBonus = record->mPokemonMaxBonus;
}

void SetReviveCount(PlayerRecord *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mReviveMax) {
        value = record->mReviveMax;
    }
    record->mReviveCount = value;
}

void SetHp(PlayerRecord *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mHpMax) {
        value = record->mHpMax;
    }
    record->mHp = value;
}

void SetPartnerGauge(PlayerRecord *record, s32 value) {
    if (value <= 0) {
        record->mPartnerGauge = 0;
        return;
    }
    record->mPartnerGauge = value;
    if (record->mPartnerGauge >= record->mPartnerGaugeMax) {
        record->mPartnerGauge = record->mPartnerGaugeMax;
        record->mPartnerGaugeFraction = 0;
    }
}

void SetPartnerGaugeFraction(PlayerRecord *record, s32 hundredths) {
    if (hundredths >= 100) {
        s32 wholePoints = hundredths / 100;
        record->mPartnerGauge += wholePoints;
        hundredths -= wholePoints * 100;
    }
    if (record->mPartnerGauge >= record->mPartnerGaugeMax) {
        record->mPartnerGauge = record->mPartnerGaugeMax;
        hundredths = 0;
    }
    record->mPartnerGaugeFraction = hundredths;
}

static inline BOOL IsRowMissionCompleted(PlayerRecord *record, s32 row, const MissionProgressRow *const table) {
    return (table[row].mMissionId > 0x1000)
               ? (record->mMissionRecords[table[row].mMissionId - 0x1000].mIsCompleted != 0)
               : 0;
}

u32 GetMissionProgress(PlayerRecord *record) {
    u32 progress = 0;
    s32 i;
    for (i = 0; i < 13; i++) {
        if (IsRowMissionCompleted(record, i, gMissionProgressTable) != FALSE) {
            progress = gMissionProgressTable[i].mProgress;
            break;
        }
    }
    return progress;
}

u32 GetStatMatchedVariable(PlayerRecord *record) {
    u32 value = record->mVariables[0x67];
    if (value != GetStat(gPlayStats, 0x1100001c)) {
        value = 0;
    }
    return value;
}

u8 GetLevelCap(PlayerRecord *record) {
    GameData *game = gGameData;
    s32 rank = record->mRank;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mRankMax) {
        rank = game->mRankMax;
    }
    return (game->mRankTable + rank - 1)->mLevelCap;
}

u32 GetNextLevelExperience(PlayerRecord *record) {
    s32 level = record->mLevel;
    if (level <= 0) {
        return 0;
    }
    GameData *const game = gGameData;
    if (level < game->mLevelMax) {
        s32 nextLevel = level + 1;
        if (nextLevel < 1) {
            nextLevel = 1;
        } else if (nextLevel > game->mLevelMax) {
            nextLevel = game->mLevelMax;
        }
        return (game->mLevelTable + nextLevel)[-1].mExperience;
    }
    return 0;
}

u32 GetLevelExperience(PlayerRecord *record) {
    s32 level = record->mLevel;
    GameData *game;
    if (level <= 0) {
        return 0;
    }
    game = gGameData;
    if (level < game->mLevelMax) {
        if (level < 1) {
            level = 1;
        } else if (level > game->mLevelMax) {
            level = game->mLevelMax;
        }
        return (game->mLevelTable + level)[-1].mExperience;
    }
    return 0;
}

void AddExperience(PlayerRecord *record, u32 points) {
    u64 total = (u64) record->mExperience + points;
    s32 cap;
    GameData *game;
    if (total > 0x7fffffff) {
        record->mExperience = 0x7fffffff;
    } else {
        record->mExperience = total;
    }
    cap = GetLevelCap(record);
    game = gGameData;
    if (cap < game->mLevelMax) {
        s32 nextLevel = cap + 1;
        u32 limit;
        if (nextLevel < 1) {
            nextLevel = 1;
        } else {
            game = gGameData;
            if (nextLevel > game->mLevelMax) {
                nextLevel = game->mLevelMax;
            }
        }
        limit = (game->mLevelTable + nextLevel)[-1].mExperience;
        if (record->mExperience >= limit) {
            record->mExperience = limit - 1;
        }
    }
}

LevelRow *GetLevelRowForExperience(PlayerRecord *record) {
    GameData *game = gGameData;
    s32 firstLevel = 1;
    LevelRow *row;
    s32 cap;
    u32 experience;
    s32 level;
    if (firstLevel < 1) {
        firstLevel = 1;
    } else if (firstLevel > game->mLevelMax) {
        firstLevel = game->mLevelMax;
    }
    row = game->mLevelTable + firstLevel - 1;
    cap = GetLevelCap(record);
    experience = record->mExperience;
    level = 0;
    while (level <= cap) {
        if (experience < row->mExperience) {
            break;
        }
        level++;
        row++;
    }
    if (level > cap) {
        level = cap;
    }
    game = gGameData;
    if (level < 1) {
        level = 1;
    } else if (level > game->mLevelMax) {
        level = game->mLevelMax;
    }
    return game->mLevelTable + level - 1;
}

void RefreshLevelStats(PlayerRecord *record) {
    RankRow *rankRow;
    LevelRow *levelRow;
    s32 level;
    s32 rank;
    GameData *game = gGameData;
    rank = record->mRank;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mRankMax) {
        rank = game->mRankMax;
    }
    rankRow = game->mRankTable + rank - 1;
    level = record->mLevel;
    if (level < 1) {
        level = 1;
    } else if (level > game->mLevelMax) {
        level = game->mLevelMax;
    }
    levelRow = game->mLevelTable + level - 1;
    record->mReviveMax = gReviveMaxBonus + (rankRow->mReviveMax + record->mReviveMaxBonus);
    record->mPokemonMax = gPokemonMaxBonus + (rankRow->mPokemonMax + record->mPokemonMaxBonus);
    record->mPartnerGaugeMax = rankRow->mPartnerGaugeMax;
    record->mHpMax = gHpMaxBonus + (levelRow->mHpMax + record->mHpMaxBonus);
    record->mLineLengthLimit = ComputeLineLengthLimit(levelRow);
    record->mShownLineLength = levelRow->mShownLineLength;
    SetReviveCount(record, record->mReviveCount);
    SetHp(record, record->mHp);
    SetPartnerGaugeFraction(record, record->mPartnerGaugeFraction);
}

void SyncStatusVariables(PlayerRecord *record) {
    record->mVariables[4] = record->mRank;
    record->mVariables[0x68] = record->mLevel;
    record->mVariables[0xc8] = record->mPlayerKind == 0 ? 1 : 0;
}

void SetProgressVariable(PlayerRecord *record) {
    record->mVariables[0xc9] = GetMissionProgress(record);
}

u32 GetPartnerSpecies(PlayerRecord *record) {
    u32 playerKind = record->mPlayerKind;
    if (playerKind == 0) {
        return 0xc1;
    }
    if (playerKind == 1) {
        return 0xbf;
    }
    return 0;
}

void PlayerRecord::SetItemFlag(u32 item, u32 flag) {
    if (item != 0) {
        item &= 0xffff;
        if (item != 0) {
            mSecondaryVariables[item] = flag;
        }
    }
}

u32 PlayerRecord::GetItemFlag(u32 item) {
    if (item != 0) {
        item &= 0xffff;
        if (item != 0) {
            return mSecondaryVariables[item];
        }
    }
    return 0;
}

static inline ItemParam *GetItemParam(s32 itemId) {
    ItemTable *table = gItemTable;
    return itemId > 0 && itemId < table->mIdLimit ? &table->mParams[itemId - 1] : NULL;
}

void ClearItemObtained(PlayerRecord *record, s32 itemId) {
    ItemParam *param = GetItemParam(itemId);
    record->SetItemFlag(param != NULL ? param->mSecondaryVariableId : 0, 0);
}

void SetItemObtained(PlayerRecord *record, s32 itemId) {
    ItemParam *param = GetItemParam(itemId);
    record->SetItemFlag(param != NULL ? param->mSecondaryVariableId : 0, 1);
}

BOOL IsItemUnobtained(PlayerRecord *record, s32 itemId) {
    ItemParam *param = GetItemParam(itemId);
    if (record->GetItemFlag(param != NULL ? param->mSecondaryVariableId : 0) == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsItemObtained(PlayerRecord *record, s32 itemId) {
    ItemParam *param = GetItemParam(itemId);
    if (record->GetItemFlag(param != NULL ? param->mSecondaryVariableId : 0) == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline EnumInt IsValidItemId(ItemTable *table, s32 itemId) {
    EnumInt valid = ENUM_INT_ZERO;
    if (itemId > 0 && itemId < table->mIdLimit) {
        valid = (EnumInt) 1;
    }
    return valid;
}

static inline ItemParam *GetTableItemParam(ItemTable *table, s32 itemId) {
    return IsValidItemId(table, itemId) ? &table->mParams[itemId - 1] : NULL;
}

s32 CountObtainedItemsOfKind(PlayerRecord *record, s32 kind) {
    s32 count = 0;
    for (s32 i = 0; i < 0x7e; i++) {
        ItemParam *param = GetTableItemParam(gItemTable, i);
        if (param != NULL && param->mKind == kind) {
            if (IsItemObtained(record, i) != FALSE) {
                count++;
            }
        }
    }
    return count;
}

void PlayerRecord::UpdateZukanAllCapturedFlag() {
    s32 i;
    for (i = 1; i < 0xd6; i++) {
        s32 skipped = i == 0x5b ? 1 : i == 0xd5 ? 1 : i == 0x87 ? 1 : 0;
        if (skipped == 0) {
            if (mZukanStates[i] != ZUKAN_STATE_CAPTURED) {
                return;
            }
        }
    }
    mVariables[0x65] = 1;
}

void ClearZukanEntry(PlayerRecord *record, s32 speciesNo) {
    record->mZukanStates[speciesNo] = ZUKAN_STATE_NONE;
    SetStatEntry(gPlayStats, 0x31000000, speciesNo, 0);
}

void SetZukanEntrySeen(PlayerRecord *record, s32 speciesNo) {
    if (record->mZukanStates[speciesNo] < ZUKAN_STATE_SEEN) {
        record->mZukanStates[speciesNo] = ZUKAN_STATE_SEEN;
    }
    SetStatEntry(gPlayStats, 0x31000000, speciesNo, 1);
}

void SetZukanEntryCaptured(PlayerRecord *record, s32 speciesNo) {
    if (record->mZukanStates[speciesNo] < ZUKAN_STATE_CAPTURED) {
        record->mZukanStates[speciesNo] = ZUKAN_STATE_CAPTURED;
    }
    SetStatEntry(gPlayStats, 0x31000000, speciesNo, 1);
    record->UpdateZukanAllCapturedFlag();
}

BOOL IsZukanEntrySeenOnly(PlayerRecord *record, u32 pokemonNumber) {
    if (record->mZukanStates[pokemonNumber] != ZUKAN_STATE_SEEN) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, pokemonNumber) == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsZukanEntryCaptured(PlayerRecord *record, u32 pokemonNumber) {
    if (record->mZukanStates[pokemonNumber] != ZUKAN_STATE_CAPTURED) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, pokemonNumber) == 1) {
        return TRUE;
    }
    return FALSE;
}

void NopRecordYakumonoSeen(PlayerRecord *record, s32 yakumonoId) {}

void NopRecordYakumonoReaction(PlayerRecord *record, s32 yakumonoId) {}

BOOL IsYakumonoEntrySeen(PlayerRecord *record, u32 yakumonoId) {
    return TRUE;
}

// Always TRUE: a Yakumono's reaction is counted as seen without a record.
BOOL IsYakumonoReactionSeen(PlayerRecord *record, u32 yakumonoId) {
    return TRUE;
}

// Whether every Zukan entry but 91, 135 and 213 is filled; variables 0x7a and 0x65 must be set too.
BOOL IsZukanComplete(PlayerRecord *record) {
    BOOL result = FALSE;
    s32 i;
    if (record->mVariables[0x7a] != 1) {
        return FALSE;
    }
    if (record->mVariables[0x65] == 1) {
        if (GetStat(gPlayStats, 0x1100001a) == 0) {
            for (i = 1; i < 0xd6; i++) {
                BOOL isSkipped = i == 0x5b ? TRUE : i == 0xd5 ? TRUE : i == 0x87 ? TRUE : FALSE;
                if (isSkipped == FALSE) {
                    if (GetStatEntry(gPlayStats, 0x31000000, i) != 1) {
                        return FALSE;
                    }
                }
            }
            SetStat(gPlayStats, 0x1100001a, 1);
        }
        if (GetStat(gPlayStats, 0x1100001a) == 1) {
            result = TRUE;
        } else {
            result = FALSE;
        }
    }
    return result;
}

void AddDictionaryEntry(PlayerRecord *record, s32 entry) {
    if (entry >= 0 && entry < 80) {
        if (record->mDictionaryStates[entry] < 1) {
            record->mDictionaryStates[entry] = 1;
        }
    }
}

void SetDictionaryEntryRead(PlayerRecord *record, s32 entry) {
    if (entry >= 0 && entry < 80) {
        if (record->mDictionaryStates[entry] < 2) {
            record->mDictionaryStates[entry] = 2;
        }
    }
}

BOOL IsDictionaryEntryUnread(PlayerRecord *record, s32 entry) {
    if (entry >= 0 && entry < 80) {
        if (record->mDictionaryStates[entry] == 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL IsDictionaryEntryRead(PlayerRecord *record, s32 entry) {
    if (entry >= 0 && entry < 80) {
        if (record->mDictionaryStates[entry] == 2) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 GetFirstUnclearedTrial(PlayerRecord *record) {
    s32 i;
    for (i = 1; i < 37; i++) {
        if (record->mTrialClearFlags[i] == 0) {
            return i;
        }
    }
    return 0;
}

s32 GetLeadingClearedTrialCount(PlayerRecord *record) {
    return GetFirstUnclearedTrial(record) - 1;
}

s32 FindFlaggedMissionByStatus(PlayerRecord *record) {
    s32 i;
    if (gMissionState != NULL && GetVariable(gMissionState, VARIABLE_MENU_MISSION_ID) == MISSION_ID_NONE) {
        return MISSION_ID_NONE;
    }
    for (i = 0; i < 0x41; i++) {
        s32 missionId = i + 0x1000;
        if ((missionId > 0x1000
                 ? (record->mMissionRecords[missionId - 0x1000].mStatus == MISSION_STATUS_STARTED ? 1 : 0)
                 : 0) != 0 ||
            (missionId > 0x1000 ? (record->mMissionRecords[missionId - 0x1000].mStatus == 4 ? 1 : 0) : 0) != 0) {
            s32 isEligible;
            if (missionId == 0) {
                isEligible = 0;
            } else if (missionId <= 20) {
                isEligible = 1;
            } else if (missionId < 0x1000) {
                isEligible = 0;
            } else {
                s32 index = missionId - 0x1000;
                if (index < 0) {
                    index = 0;
                }
                ScenarioListEntry *row = gMissionData->mScenarioList + index;
                u8 *flagByte = &row->mFirstNonFreeFlag;
                isEligible = *flagByte != 0 ? 1 : 0;
            }
            if (isEligible != 0) {
                return missionId;
            }
        }
    }
    return MISSION_ID_NONE;
}

// Fills the record as if all missions before this one were done, progress variables included.
void CompleteEarlierMissions(PlayerRecord *record, s32 missionId) {
    // Each case falls into the next, so starting further on completes everything listed below it.
    switch (missionId) {
        default:
            record->mMissionRecords[14].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[14].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_THE_FIORE_TEMPLE:
        case MISSION_ID_THE_FIORE_TEMPLE:
            record->mMissionRecords[30].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[30].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_012:
            record->mMissionRecords[13].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[13].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_HIDEOUT_INFILTRATION:
        case MISSION_ID_HIDEOUT_INFILTRATION:
            record->mMissionRecords[29].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[29].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_011:
            record->mMissionRecords[12].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[12].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_AQUAMOLE_TO_THE_NORTH:
        case MISSION_ID_AQUAMOLE_TO_THE_NORTH:
            record->mMissionRecords[28].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[28].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_010:
            record->mMissionRecords[11].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[11].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_FIND_THE_AQUAMOLE_PARTS:
        case MISSION_ID_FIND_THE_AQUAMOLE_PARTS:
            record->mMissionRecords[27].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[27].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_009:
            record->mMissionRecords[10].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[10].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_INVESTIGATE_THE_FACTORY:
        case MISSION_ID_INVESTIGATE_THE_FACTORY:
        case MISSION_ID_AFTER_MISSION_EX1:
            record->mMissionRecords[9].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[9].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_SAVE_THE_JUNGLE_RELIC:
            record->mMissionRecords[8].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[8].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_THREE_CHALLENGES:
            record->mMissionRecords[25].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[25].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_008:
            record->mMissionRecords[7].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[7].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_THE_WAYWARD_WANDERER:
        case MISSION_ID_THE_WAYWARD_WANDERER:
            record->mMissionRecords[24].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[24].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_007:
            record->mMissionRecords[6].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[6].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_CLEAR_THE_ROCKFALLS:
        case MISSION_ID_CLEAR_THE_ROCKFALLS:
            record->mMissionRecords[23].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[23].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_006:
            record->mMissionRecords[5].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[5].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_WHERES_POLITOED:
        case MISSION_ID_WHERES_POLITOED:
            record->mMissionRecords[22].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[22].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_005:
            record->mMissionRecords[4].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[4].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_GRIMER_OUTBREAK:
        case MISSION_ID_GRIMER_OUTBREAK:
            record->mMissionRecords[21].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[21].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_004:
            record->mMissionRecords[3].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[3].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_FALL_CITY_CASE_LOG:
        case MISSION_ID_FALL_CITY_CASE_LOG:
            record->mMissionRecords[20].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[20].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_003:
            record->mMissionRecords[2].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[2].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_ESCORT_THE_PROFESSOR:
        case MISSION_ID_ESCORT_THE_PROFESSOR:
            record->mMissionRecords[19].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[19].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_AFTER_MISSION_001:
            record->mMissionRecords[1].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[1].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MAP_MISSION_ID_DONT_FEAR_FAILURE:
        case MISSION_ID_DONT_FEAR_FAILURE:
            record->mMissionRecords[16].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[16].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
            record->mMissionRecords[17].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[17].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
            record->mMissionRecords[18].mStatus = MISSION_STATUS_COMPLETED;
            record->mMissionRecords[18].mIsCompleted = 1;
            SetProgressVariable(record);
            SetProgressVariable(record);
        case MISSION_ID_PROLOGUE:
        case MISSION_ID_PROLOGUE2:
        case MISSION_ID_PROLOGUE3:
        case MISSION_ID_SHOPTRIAL:
            break;
    }
    // The same fall-through for the progress variables.
    switch (missionId) {
        default:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[103] = 1;
            SetStat(gPlayStats, 0x1100001c, 1);
            SetVariable(gMissionState, VARIABLE_ENDING_STATE, 2);
        case MAP_MISSION_ID_THE_FIORE_TEMPLE:
        case MISSION_ID_THE_FIORE_TEMPLE:
        case MISSION_ID_AFTER_MISSION_012:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[118] = 1;
        case MAP_MISSION_ID_AQUAMOLE_TO_THE_NORTH:
        case MAP_MISSION_ID_HIDEOUT_INFILTRATION:
        case MISSION_ID_AQUAMOLE_TO_THE_NORTH:
        case MISSION_ID_HIDEOUT_INFILTRATION:
        case MISSION_ID_AFTER_MISSION_011:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[2] = 1;
        case MAP_MISSION_ID_FIND_THE_AQUAMOLE_PARTS:
        case MISSION_ID_FIND_THE_AQUAMOLE_PARTS:
        case MISSION_ID_AFTER_MISSION_009:
        case MISSION_ID_AFTER_MISSION_010:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[111] = 1;
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[113] = 1;
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[114] = 1;
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[121] = 1;
        case MAP_MISSION_ID_INVESTIGATE_THE_FACTORY:
        case MISSION_ID_SAVE_THE_JUNGLE_RELIC:
        case MISSION_ID_INVESTIGATE_THE_FACTORY:
        case MISSION_ID_AFTER_MISSION_EX1:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[1] = 1;
        case MISSION_ID_THREE_CHALLENGES:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[119] = 1;
        case MAP_MISSION_ID_WHERES_POLITOED:
        case MAP_MISSION_ID_CLEAR_THE_ROCKFALLS:
        case MAP_MISSION_ID_THE_WAYWARD_WANDERER:
        case MISSION_ID_WHERES_POLITOED:
        case MISSION_ID_CLEAR_THE_ROCKFALLS:
        case MISSION_ID_THE_WAYWARD_WANDERER:
        case MISSION_ID_AFTER_MISSION_006:
        case MISSION_ID_AFTER_MISSION_007:
        case MISSION_ID_AFTER_MISSION_008:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[0] = 1;
        case MAP_MISSION_ID_GRIMER_OUTBREAK:
        case MISSION_ID_GRIMER_OUTBREAK:
        case MISSION_ID_AFTER_MISSION_004:
        case MISSION_ID_AFTER_MISSION_005:
            gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mVariables[105] = 1;
        case MAP_MISSION_ID_DONT_FEAR_FAILURE:
        case MAP_MISSION_ID_ESCORT_THE_PROFESSOR:
        case MAP_MISSION_ID_FALL_CITY_CASE_LOG:
        case MISSION_ID_DONT_FEAR_FAILURE:
        case MISSION_ID_ESCORT_THE_PROFESSOR:
        case MISSION_ID_FALL_CITY_CASE_LOG:
        case MISSION_ID_PROLOGUE:
        case MISSION_ID_PROLOGUE2:
        case MISSION_ID_PROLOGUE3:
        case MISSION_ID_AFTER_MISSION_001:
        case MISSION_ID_AFTER_MISSION_003:
        case MISSION_ID_SHOPTRIAL:
            break;
    }
}

void ResetParty(Party *party, s32 playerIndex) {
    s32 i;
    party->mPlayerIndex = playerIndex;
    party->mSpacing = FOLLOW_SPACING_MAX;
    party->mMemberCount = 0;
    for (i = 0; i < 24; i++) {
        ResetPartyMember(&party->mMembers[i]);
    }
    ResetTrail(party);
}

void SetupStartMembers(Party *party, BOOL withPartner) {
    u16 zeroes[6];
    party->mMemberCount = 1;
    party->mMembers[0].mKind = PARTY_MEMBER_PLAYER;
    party->mMembers[0].mData.mRecord.mPlayer.mPlayerKind = PLAYER_CHARACTER_PLAYER;
    party->mMembers[0].mData.mRecord.mPlayer.mRideKind = PLAYER_RIDE_KIND_NONE;
    __clear(zeroes, sizeof(zeroes));
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[0] = zeroes[0];
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[1] = zeroes[1];
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[2] = zeroes[2];
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[3] = zeroes[3];
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[4] = zeroes[4];
    party->mMembers[0].mData.mRecord.mPlayer.mStatusValues.mValues[5] = zeroes[5];
    party->mMembers[0].mData.mRecord.mPlayer.mPlayerIndex = party->mPlayerIndex;
    party->mMembers[0].mData.mRecord.mPlayer.mPosition.mVec.x = party->mPosition.x;
    party->mMembers[0].mData.mRecord.mPlayer.mPosition.mVec.y = party->mPosition.y;
    party->mMembers[0].mData.mRecord.mPlayer.mPosition.mVec.z = party->mPosition.z;
    party->mMembers[0].mData.mRecord.mPlayer.mHeading = 0;
    party->mMembers[0].mData.mRecord.mPlayer.mIds.mPlayerId =
        GetPlayerId(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[party->mPlayerIndex]);
    party->mMembers[0].mTalkScriptId = 0;
    party->mMembers[0].mUnk_10 = 0;
    party->mMembers[0].mRecalled = 0;
    if (withPartner != 0) {
        party->mMemberCount = 2;
        party->mMembers[1].mKind = PARTY_MEMBER_POKEMON;
        party->mMembers[1].mData.mRecord.mPokemon.mSpecies =
            GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[party->mPlayerIndex]);
        party->mMembers[1].mData.mRecord.mPokemon.mKind = POKEMON_KIND_FOLLOWER;
        party->mMembers[1].mData.mRecord.mPokemon.mPokemonFlags = 0;
        party->mMembers[1].mData.mRecord.mPokemon.mPosition.mVec.x = party->mPosition.x;
        party->mMembers[1].mData.mRecord.mPokemon.mPosition.mVec.y = party->mPosition.y;
        party->mMembers[1].mData.mRecord.mPokemon.mPosition.mVec.z = party->mPosition.z;
        party->mMembers[1].mData.mRecord.mPokemon.mHeading = 0;
        party->mMembers[1].mData.mRecord.mPokemon.mUnk_1c = 0;
        party->mMembers[1].mData.mRecord.mPokemon.mUnk_20 = 0;
        party->mMembers[1].mData.mRecord.mPokemon.mSpawnMapId = -1;
        party->mMembers[1].mData.mRecord.mPokemon.mSpawnId = -1;
        party->mMembers[1].mData.mRecord.mPokemon.mPartyIndex = party->mPlayerIndex;
        party->mMembers[1].mData.mRecord.mPokemon.mSourcePokemon = 0;
        party->mMembers[1].mData.mRidden = 0;
        party->mMembers[1].mSpawnCharacterId = SPAWN_CHARACTER_ID_PARTNER;
        party->mMembers[1].mTalkScriptId = 0;
        party->mMembers[1].mUnk_10 = 0;
        party->mMembers[1].mRecalled = 0;
    }
}

void SaveParty(Party *party, SaveData *save) {
    u32 i;
    save->mParty.mIsWritten = 1;
    save->mParty.mMemberCount = party->mMemberCount;
    save->mParty.mPositionAndCameraGoal[0] = party->mPosition.x;
    save->mParty.mPositionAndCameraGoal[1] = party->mPosition.y;
    save->mParty.mPositionAndCameraGoal[2] = party->mPosition.z;
    save->mParty.mPositionAndCameraGoal[3] = party->mCameraGoal.x;
    save->mParty.mPositionAndCameraGoal[4] = party->mCameraGoal.y;
    save->mParty.mPositionAndCameraGoal[5] = party->mCameraGoal.z;
    for (i = 0; i < party->mMemberCount; i++) {
        SaveMemberState(&party->mMembers[i]);
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            save->mParty.mMembers[i].mIsPlayer = 1;
            save->mParty.mMembers[i].mPlayerIndex = party->mMembers[i].mData.mRecord.mPlayer.mPlayerIndex;
            save->mParty.mMembers[i].mKind = party->mMembers[i].mData.mRecord.mPlayer.mPlayerKind;
            save->mParty.mMembers[i].mRideKind = party->mMembers[i].mData.mRecord.mPlayer.mRideKind;
            save->mParty.mMembers[i].mStatusValues = party->mMembers[i].mData.mRecord.mPlayer.mStatusValues;
            save->mParty.mMembers[i].mPlayerPosition = party->mMembers[i].mData.mRecord.mPlayer.mPosition;
            save->mParty.mMembers[i].mPlayerHeading = party->mMembers[i].mData.mRecord.mPlayer.mHeading;
            EnumInt x = (EnumInt) party->mMembers[i].mData.mRecord.mPlayer.mIds.mPlayerId;
            u32 y = party->mMembers[i].mData.mRecord.mPlayer.mIds.mSpawnId;
            save->mParty.mMembers[i].mPlayerId = x;
            save->mParty.mMembers[i].mPlayerSpawnId = y;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            save->mParty.mMembers[i].mIsPlayer = 0;
            save->mParty.mMembers[i].mSpecies = party->mMembers[i].mData.mRecord.mPokemon.mSpecies;
            save->mParty.mMembers[i].mKind = party->mMembers[i].mData.mRecord.mPokemon.mKind;
            save->mParty.mMembers[i].mPokemonFlags = party->mMembers[i].mData.mRecord.mPokemon.mPokemonFlags;
            save->mParty.mMembers[i].mPokemonPosition = party->mMembers[i].mData.mRecord.mPokemon.mPosition;
            save->mParty.mMembers[i].mPokemonHeading = party->mMembers[i].mData.mRecord.mPokemon.mHeading;
            save->mParty.mMembers[i].mUnk_20 = party->mMembers[i].mData.mRecord.mPokemon.mUnk_1c;
            save->mParty.mMembers[i].mUnk_24 = party->mMembers[i].mData.mRecord.mPokemon.mUnk_20;
            save->mParty.mMembers[i].mSpawnIds.mSpawnMapId = party->mMembers[i].mData.mRecord.mPokemon.mSpawnMapId;
            save->mParty.mMembers[i].mSpawnIds.mSpawnId = party->mMembers[i].mData.mRecord.mPokemon.mSpawnId;
            save->mParty.mMembers[i].mPokemonPlayerIndex.mPlayerIndex =
                party->mMembers[i].mData.mRecord.mPokemon.mPartyIndex;
            save->mParty.mMembers[i].mPokemonPlayerIndex.mUnk_02 = party->mMembers[i].mData.mRecord.mPokemon.mUnk_2a;
            save->mParty.mMembers[i].mSourcePokemon = party->mMembers[i].mData.mRecord.mPokemon.mSourcePokemon;
            save->mParty.mMembers[i].mRidden = party->mMembers[i].mData.mRidden;
            save->mParty.mMembers[i].mNotRemovable = party->mMembers[i].mData.mNotRemovable;
        }
        save->mParty.mMembers[i].mTalkScriptId = party->mMembers[i].mTalkScriptId;
        save->mParty.mMembers[i].mSpawnCharacterId = party->mMembers[i].mSpawnCharacterId;
        save->mParty.mMembers[i].mUnk_3c = party->mMembers[i].mUnk_10;
        save->mParty.mMembers[i].mRecalled = party->mMembers[i].mRecalled;
    }
}

void CopyPartyFromSaveData(Party *party, SaveData *save) {
    u32 i;
    if (save->mParty.mIsWritten == 0) {
        return;
    }
    party->mMemberCount = save->mParty.mMemberCount;
    party->mPosition.x = save->mParty.mPositionAndCameraGoal[0];
    party->mPosition.y = save->mParty.mPositionAndCameraGoal[1];
    party->mPosition.z = save->mParty.mPositionAndCameraGoal[2];
    party->mCameraGoal.x = save->mParty.mPositionAndCameraGoal[3];
    party->mCameraGoal.y = save->mParty.mPositionAndCameraGoal[4];
    party->mCameraGoal.z = save->mParty.mPositionAndCameraGoal[5];
    for (i = 0; i < party->mMemberCount; i++) {
        if (save->mParty.mMembers[i].mIsPlayer != 0) {
            party->mMembers[i].mKind = PARTY_MEMBER_PLAYER;
            party->mMembers[i].mData.mRecord.mPlayer.mPlayerIndex = save->mParty.mMembers[i].mPlayerIndex;
            party->mMembers[i].mData.mRecord.mPlayer.mPlayerKind = save->mParty.mMembers[i].mKind;
            party->mMembers[i].mData.mRecord.mPlayer.mRideKind = save->mParty.mMembers[i].mRideKind;
            party->mMembers[i].mData.mRecord.mPlayer.mStatusValues = save->mParty.mMembers[i].mStatusValues;
            party->mMembers[i].mData.mRecord.mPlayer.mPosition = save->mParty.mMembers[i].mPlayerPosition;
            party->mMembers[i].mData.mRecord.mPlayer.mHeading = save->mParty.mMembers[i].mPlayerHeading;
            EnumInt x = (EnumInt) save->mParty.mMembers[i].mPlayerId;
            EnumInt y = (EnumInt) save->mParty.mMembers[i].mPlayerSpawnId;
            party->mMembers[i].mData.mRecord.mPlayer.mIds.mPlayerId = x;
            party->mMembers[i].mData.mRecord.mPlayer.mIds.mSpawnId = y;
        } else {
            party->mMembers[i].mKind = PARTY_MEMBER_POKEMON;
            party->mMembers[i].mData.mRecord.mPokemon.mSpecies = save->mParty.mMembers[i].mSpecies;
            party->mMembers[i].mData.mRecord.mPokemon.mKind = save->mParty.mMembers[i].mKind;
            party->mMembers[i].mData.mRecord.mPokemon.mPokemonFlags = save->mParty.mMembers[i].mPokemonFlags;
            party->mMembers[i].mData.mRecord.mPokemon.mPosition = save->mParty.mMembers[i].mPokemonPosition;
            party->mMembers[i].mData.mRecord.mPokemon.mHeading = save->mParty.mMembers[i].mPokemonHeading;
            party->mMembers[i].mData.mRecord.mPokemon.mUnk_1c = save->mParty.mMembers[i].mUnk_20;
            party->mMembers[i].mData.mRecord.mPokemon.mUnk_20 = save->mParty.mMembers[i].mUnk_24;
            party->mMembers[i].mData.mRecord.mPokemon.mSpawnMapId = save->mParty.mMembers[i].mSpawnIds.mSpawnMapId;
            party->mMembers[i].mData.mRecord.mPokemon.mSpawnId = save->mParty.mMembers[i].mSpawnIds.mSpawnId;
            party->mMembers[i].mData.mRecord.mPokemon.mPartyIndex =
                save->mParty.mMembers[i].mPokemonPlayerIndex.mPlayerIndex;
            party->mMembers[i].mData.mRecord.mPokemon.mUnk_2a = save->mParty.mMembers[i].mPokemonPlayerIndex.mUnk_02;
            party->mMembers[i].mData.mRecord.mPokemon.mSourcePokemon = save->mParty.mMembers[i].mSourcePokemon;
            party->mMembers[i].mData.mRidden = save->mParty.mMembers[i].mRidden;
            party->mMembers[i].mData.mNotRemovable = save->mParty.mMembers[i].mNotRemovable;
        }
        party->mMembers[i].mTalkScriptId = save->mParty.mMembers[i].mTalkScriptId;
        party->mMembers[i].mSpawnCharacterId = save->mParty.mMembers[i].mSpawnCharacterId;
        party->mMembers[i].mUnk_10 = save->mParty.mMembers[i].mUnk_3c;
        party->mMembers[i].mRecalled = save->mParty.mMembers[i].mRecalled;
    }
}

void DetachPartyFromSpawns(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            if (party->mMembers[i].mData.mRecord.mPlayer.mPlayerKind == PLAYER_CHARACTER_NPC) {
                RemoveMemberAt(party, i);
                DetachPartyFromSpawns(party);
                return;
            }
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mData.mRecord.mPokemon.mSpawnMapId = 0;
            party->mMembers[i].mData.mRecord.mPokemon.mSpawnId = -1;
        }
    }
}

void UpdatePartyAndPlayFrames(Party *party) {
    AddStat64(gPlayStats, 0x13000000, 1);
    UpdateParty(party);
}

void SetupStartAtMission1010(GameData *game) {
    NewMissionRequest nextMission;
    ClearItemObtained(game->mPlayerRecords + game->mLocalPlayerIndex, 12);
    ResetParty(&game->mParties[0], 0);
    SetupStartMembers(&game->mParties[game->mLocalPlayerIndex], FALSE);
    gMissionData->mRequestedId = MISSION_ID_PROLOGUE;
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
    gModeMgr->LoadKind2SoundGroup(GROUP_HARBOR);
    nextMission.mMapId = 0;
    nextMission.mUnk_0d = 0;
    nextMission.mIsFreeMode = 0;
    game->mNextMissionId = MISSION_ID_PROLOGUE;
    game->mNextMissionInfoIndex = 0;
    game->mNextMapId = nextMission.mMapId;
    game->mNextIsFreeMode = nextMission.mIsFreeMode;
    game->mUnk_7429 = nextMission.mUnk_0d;
}

void SetupStartAtMission1011(GameData *game) {
    NewMissionRequest nextMission;
    ClearItemObtained(game->mPlayerRecords + game->mLocalPlayerIndex, 12);
    ResetParty(&game->mParties[0], 0);
    SetupStartMembers(&game->mParties[game->mLocalPlayerIndex], TRUE);
    gMissionData->mRequestedId = MISSION_ID_PROLOGUE2;
    nextMission.mMapId = 0;
    nextMission.mUnk_0d = 0;
    nextMission.mIsFreeMode = 0;
    game->mNextMissionId = MISSION_ID_PROLOGUE2;
    game->mNextMissionInfoIndex = 0;
    game->mNextMapId = nextMission.mMapId;
    game->mNextIsFreeMode = nextMission.mIsFreeMode;
    game->mUnk_7429 = nextMission.mUnk_0d;
}

void SetupStartAtMission1012(GameData *game) {
    NewMissionRequest nextMission;
    ClearItemObtained(game->mPlayerRecords + game->mLocalPlayerIndex, 12);
    ResetParty(&game->mParties[0], 0);
    SetupStartMembers(&game->mParties[game->mLocalPlayerIndex], TRUE);
    gMissionData->mRequestedId = MISSION_ID_PROLOGUE3;
    nextMission.mMapId = 0;
    nextMission.mUnk_0d = 0;
    nextMission.mIsFreeMode = 0;
    game->mNextMissionId = MISSION_ID_PROLOGUE3;
    game->mNextMissionInfoIndex = 0;
    game->mNextMapId = nextMission.mMapId;
    game->mNextIsFreeMode = nextMission.mIsFreeMode;
    game->mUnk_7429 = nextMission.mUnk_0d;
}

void InitTuningValues(TuningValues *values) {
    values->mUnk_00 = 60;
    values->mUnk_04 = 1;
    values->mUnk_08 = 254;
    values->mUnk_0c = 0;
    values->mUnk_10 = 43;
    values->mUnk_14 = 5;
    values->mSteerPokemonByKeys = 0;
    values->mUnk_1c = 1;
    values->mDefaultSpecies = SPECIES_PIKACHU;
    values->mUnk_24 = 0;
    values->mSpeedRate = 4096;
}

void SetLocalRecordIndex(GameData *game) {
    if (game->mLocalPlayerIndex == 0) {
        game->mPlayerRecordIndices[0] = 0;
    } else {
        game->mPlayerRecordIndices[0] = 1;
    }
}

void ResetPartyMember(PartyMember *member) {
    member->mKind = 0;
    SetCharacterHandle(&member->mCharacter, NULL);
    member->mTalkScriptId = 0;
    member->mSpawnCharacterId = 0;
    member->mUnk_10 = 0;
    member->mTrailTarget.mPoint = 0;
    member->mTrailTarget.mHasPosition = FALSE;
    member->mTrailTarget.mHeadDistance = 0;
    member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
    member->mGroundBound = TRUE;
    member->mSnapToHead = FALSE;
    member->mRecalled = FALSE;
}

// Creates a party member's map character, replacing the map's own copy of the same spawn.
Character *SpawnMemberCharacter(PartyMember *member, Map *map) {
    Character *character = NULL;
    if (member->mKind == PARTY_MEMBER_PLAYER) {
        MapSpawnMgr *spawns;
        character = new (TakeFreeCharacter(gCharacterMgr)) Player(&member->mData.mRecord.mPlayer, map);
        if (member->mData.mRecord.mPlayer.mPlayerKind == PLAYER_CHARACTER_NPC &&
            member->mData.mRecord.mPlayer.mIds.mSpawnId != -1) {
            spawns = map->mSpawnMgr;
            if (spawns != NULL) {
                Character *oldCharacter = GetSpawnedCharacter(spawns, member->mData.mRecord.mPlayer.mIds.mSpawnId);
                if (oldCharacter != NULL) {
                    delete oldCharacter;
                }
                SetSpawnSlotCharacter(spawns, character, member->mData.mRecord.mPlayer.mIds.mSpawnId);
            }
        }
    } else if (member->mKind == PARTY_MEMBER_POKEMON) {
        MapSpawnMgr *spawns;
        character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&member->mData.mRecord.mPokemon, map);
        if (member->mData.mRecord.mPokemon.mSpawnMapId == map->mMapId &&
            member->mData.mRecord.mPokemon.mSpawnId != -1) {
            spawns = map->mSpawnMgr;
            if (spawns != NULL) {
                Character *oldCharacter = GetSpawnedCharacter(spawns, member->mData.mRecord.mPokemon.mSpawnId);
                if (oldCharacter != NULL) {
                    delete oldCharacter;
                }
                SetSpawnSlotCharacter(spawns, character, member->mData.mRecord.mPokemon.mSpawnId);
            }
        }
        if (member->mData.mRidden != 0) {
            character->EnterOutOfPlayState();
        }
        if (member->mData.mNotRemovable != 0) {
            character->mCharacterFlags |= CHARACTER_FLAG_NOT_REMOVABLE;
        }
    }
    SetCharacterHandle(&member->mCharacter, character);
    character->mTalkScriptId = member->mTalkScriptId;
    character->mSpawnCharacterId = member->mSpawnCharacterId;
    if (member->mRecalled != 0) {
        member->mRecalled = 0;
        RecallMember(member);
    }
    return character;
}

void NopPartyMember(PartyMember *member) {}

// Keeps the live character's position and direction in the member record.
void SaveMemberState(PartyMember *member) {
    if (IsCharacterHandleValid(&member->mCharacter)) {
        Player *character = (Player *) member->mCharacter.GetCharacter();
        if (character != NULL) {
            if (member->mKind == PARTY_MEMBER_PLAYER) {
                Vec3 *position = character->GetPosition();
                StoredStatusValues copy;
                member->mData.mRecord.mPlayer.mPosition.mVec.x = position->x;
                member->mData.mRecord.mPlayer.mPosition.mVec.y = position->y;
                member->mData.mRecord.mPlayer.mPosition.mVec.z = position->z;
                member->mData.mRecord.mPlayer.mHeading = character->GetHeading();
                member->mData.mRecord.mPlayer.mRideKind = character->mRideKind;
                copy = *(StoredStatusValues *) &character->mStatusValues;
                member->mData.mRecord.mPlayer.mStatusValues.mValues[0] = copy.mValues[0];
                member->mData.mRecord.mPlayer.mStatusValues.mValues[1] = copy.mValues[1];
                member->mData.mRecord.mPlayer.mStatusValues.mValues[2] = copy.mValues[2];
                member->mData.mRecord.mPlayer.mStatusValues.mValues[3] = copy.mValues[3];
                member->mData.mRecord.mPlayer.mStatusValues.mValues[4] = copy.mValues[4];
                member->mData.mRecord.mPlayer.mStatusValues.mValues[5] = copy.mValues[5];
            } else if (member->mKind == PARTY_MEMBER_POKEMON) {
                Vec3 *position = character->GetPosition();
                member->mData.mRecord.mPokemon.mPosition.mVec.x = position->x;
                member->mData.mRecord.mPokemon.mPosition.mVec.y = position->y;
                member->mData.mRecord.mPokemon.mPosition.mVec.z = position->z;
                member->mData.mRecord.mPokemon.mHeading = character->GetHeading();
                member->mData.mRecord.mPokemon.mPokemonFlags = ((Pokemon *) character)->mPokemonFlags;
                member->mData.mNotRemovable = (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0 ? 1 : 0;
            }
            member->mTalkScriptId = character->mTalkScriptId;
            member->mSpawnCharacterId = character->mSpawnCharacterId;
        }
    }
}

void ReleaseMemberCharacter(PartyMember *member) {
    SaveMemberState(member);
    if (IsCharacterHandleValid(&member->mCharacter)) {
        Character *character = member->mCharacter.GetCharacter();
        if (character != NULL) {
            delete character;
        }
        SetCharacterHandle(&member->mCharacter, NULL);
    }
}

// Withdraws the member's character until it is returned.
void RecallMember(PartyMember *member) {
    if (member->mRecalled == 0) {
        Character *character = member->mCharacter.GetCharacter();
        if (character != NULL) {
            if (member->mKind == PARTY_MEMBER_POKEMON) {
                if (!(member->mKind == PARTY_MEMBER_POKEMON && member->mData.mRidden != 0)) {
                    character->EnterOutOfPlayState();
                }
            } else if (member->mKind == PARTY_MEMBER_PLAYER) {
                SetCharacterHidden(character, 1);
            }
        }
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
        member->mRecalled = 1;
    }
}

void ReturnRecalledMember(PartyMember *member, Vec3 *position) {
    if (member->mRecalled != 0) {
        Character *character = member->mCharacter.GetCharacter();
        if (character != NULL) {
            if (member->mKind == PARTY_MEMBER_POKEMON) {
                if (!(member->mKind == PARTY_MEMBER_POKEMON && member->mData.mRidden != 0)) {
                    MemberPosition shifted;
                    character->LeaveOutOfPlayState();
                    shifted = *(MemberPosition *) position;
                    shifted.mVec.z -= 0x200;
                    character->SetPosition(&shifted.mVec);
                }
            } else if (member->mKind == PARTY_MEMBER_PLAYER) {
                SetCharacterHidden(character, 0);
                character->SetPosition(position);
            }
            RemoveActionControl(gCharacterMgr, character);
        }
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
        member->mSnapToHead = 1;
        member->mRecalled = 0;
    }
}

// Sets the party position and each member record's position and direction.
void SetPartyPosition(Party *party, Vec3 *position, s32 angle) {
    u32 i;
    party->mPosition = *position;
    party->mCameraGoal = *position;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mData.mRecord.mPlayer.mPosition.mVec.x = position->x;
            party->mMembers[i].mData.mRecord.mPlayer.mPosition.mVec.y = position->y;
            party->mMembers[i].mData.mRecord.mPlayer.mPosition.mVec.z = position->z;
            party->mMembers[i].mData.mRecord.mPlayer.mHeading = angle;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mData.mRecord.mPokemon.mPosition.mVec.x = position->x;
            party->mMembers[i].mData.mRecord.mPokemon.mPosition.mVec.y = position->y;
            party->mMembers[i].mData.mRecord.mPokemon.mPosition.mVec.z = position->z;
            party->mMembers[i].mData.mRecord.mPokemon.mHeading = angle;
        }
    }
}

Character *SpawnPartyCharacter(Party *party, s32 index, Map *map) {
    Character *character = SpawnMemberCharacter(&party->mMembers[index], map);
    if (character != NULL) {
        character->SetMemberIndex(index);
    }
    return character;
}

void ReleasePartyCharacter(Party *party, u32 index) {
    ReleaseMemberCharacter(&party->mMembers[index]);
}

Player *GetMemberCharacter(Party *party, u32 index) {
    PartyMember *member = &party->mMembers[index];
    if (IsCharacterHandleValid(&member->mCharacter)) {
        return (Player *) party->mMembers[index].mCharacter.mCharacter;
    }
    return NULL;
}

Player *GetPlayerCharacter(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            PartyMember *member = &party->mMembers[i];
            if (IsCharacterHandleValid(&member->mCharacter)) {
                return (Player *) party->mMembers[i].mCharacter.mCharacter;
            }
            return NULL;
        }
    }
    return NULL;
}

static inline Character *GetMemberCharacterInline(Party *party, u32 memberIndex) {
    PartyMember *member = &party->mMembers[memberIndex];
    if (IsCharacterHandleValid(&member->mCharacter)) {
        return party->mMembers[memberIndex].mCharacter.mCharacter;
    }
    return NULL;
}

s32 FindMemberIndex(Party *party, Character *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (GetMemberCharacterInline(party, i) == character) {
            return i;
        }
    }
    return -1;
}

void ClampStillFrames(Party *party) {
    if (party->mStillFrames > 40u) {
        party->mStillFrames = 40;
    }
}

void Party::AssignMemberIndices() {
    u32 i;
    BOOL changed = FALSE;
    for (i = 0; i < mMemberCount; i++) {
        Player *memberCharacter = GetMemberCharacter(this, i);
        if (memberCharacter != NULL) {
            if (i != memberCharacter->GetMemberIndex()) {
                memberCharacter->SetMemberIndex(i);
                changed = TRUE;
            }
        }
    }
    if (changed != 0) {
        ClampStillFrames(this);
    }
}

BOOL IsPartnerMember(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        BOOL isMatch = FALSE;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mSpawnCharacterId == SPAWN_CHARACTER_ID_PARTNER) {
                isMatch = TRUE;
            }
        }
        return isMatch;
    }
    return FALSE;
}

// Member 0xff02 raises the party's Pokemon limit by one and does not count toward it.
BOOL IsExtraPokemonMember(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        BOOL isMatch = FALSE;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mSpawnCharacterId == SPAWN_CHARACTER_ID_EXTRA_POKEMON) {
                isMatch = TRUE;
            }
        }
        return isMatch;
    }
    return FALSE;
}

s32 FindPartnerIndex(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (IsPartnerMember(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 FindExtraPokemonIndex(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (IsExtraPokemonMember(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 GetPokemonMemberLimit(Party *party) {
    GameData *game = gGameData;
    s32 limit = (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mPokemonMax;
    if (FindPartnerIndex(party) != -1) {
        limit++;
    }
    if (FindExtraPokemonIndex(party) != -1) {
        limit++;
    }
    return limit;
}

s32 CountPokemonMembers(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            count++;
        }
    }
    return count;
}

s32 CountPokemonTowardLimit(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            u16 tag;
            PartyMember *member = &party->mMembers[i];
            if (IsCharacterHandleValid(&member->mCharacter)) {
                tag = GetMemberCharacterInline(party, i)->mSpawnCharacterId;
            } else {
                tag = party->mMembers[i].mSpawnCharacterId;
            }
            if (tag != SPAWN_CHARACTER_ID_PARTNER) {
                if (IsCharacterHandleValid(&member->mCharacter)) {
                    tag = GetMemberCharacterInline(party, i)->mSpawnCharacterId;
                } else {
                    tag = party->mMembers[i].mSpawnCharacterId;
                }
                if (tag != SPAWN_CHARACTER_ID_EXTRA_POKEMON) {
                    count++;
                }
            }
        }
    }
    return count;
}

s32 Pokemon::GetCharacterId() {
    return mSpecies;
}

static inline EnumInt IsPokemonMemberWithId(Party *party, u32 memberIndex, u32 spawnCharacterId) {
    EnumInt isMatch = ENUM_INT_ZERO;
    if (party->mMembers[memberIndex].mKind == PARTY_MEMBER_POKEMON &&
        party->mMembers[memberIndex].mSpawnCharacterId == spawnCharacterId) {
        isMatch = (EnumInt) 1;
    }
    return isMatch;
}

// FALSE for non-Pokemon, the partner, member 0xff02, a member marked to stay and excluded species.
BOOL IsRemovableMember(Party *party, u32 index) {
    PartyMember *member = &party->mMembers[index];
    s32 kind = member->mKind;
    if (kind == PARTY_MEMBER_POKEMON) {
        BOOL isPartner;
        BOOL isCandidate;
        Player *character;
        PokemonDataTable *pokemonDataTable;
        MemberRecord saved;
        isPartner = IsPokemonMemberWithId(party, index, SPAWN_CHARACTER_ID_PARTNER);
        if (isPartner) {
            isCandidate = FALSE;
        } else if (kind == PARTY_MEMBER_POKEMON &&
                   party->mMembers[index].mSpawnCharacterId == SPAWN_CHARACTER_ID_EXTRA_POKEMON) {
            isCandidate = FALSE;
        } else if (kind == PARTY_MEMBER_POKEMON && party->mMembers[index].mData.mNotRemovable == 0) {
            isCandidate = TRUE;
        } else {
            isCandidate = FALSE;
        }
        if (!isCandidate) {
            return FALSE;
        }
        character = GetMemberCharacter(party, index);
        if (character) {
            pokemonDataTable = gPokemonDataTable;
            if (IsAllowedSpecies(pokemonDataTable, character->GetCharacterId())) {
                return TRUE;
            }
        } else {
            saved = member->mData.mRecord;
            if (gPokemonDataTable != NULL) {
                if (IsAllowedSpecies(gPokemonDataTable, saved.mPokemon.mSpecies)) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

BOOL IsRemovableCharacter(Party *party, Character *character) {
    s32 memberIndex = FindMemberIndex(party, character);
    if (memberIndex != -1) {
        return IsRemovableMember(party, memberIndex);
    }
    if (character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
        PokemonDataTable *pokemonDataTable;
        if (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) {
            return FALSE;
        }
        pokemonDataTable = gPokemonDataTable;
        if (pokemonDataTable != NULL) {
            IsAllowedSpecies(pokemonDataTable, character->GetCharacterId());
            return TRUE;
        }
    }
    return TRUE;
}

void SetMemberRemovable(Party *party, s32 index, BOOL removable) {
    if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
        BOOL isExcluded;
        Character *character;
        if (removable == 0) {
            isExcluded = TRUE;
        } else {
            isExcluded = FALSE;
        }
        party->mMembers[index].mData.mNotRemovable = isExcluded;
        character = party->mMembers[index].mCharacter.GetCharacter();
        if (character != NULL) {
            if (isExcluded) {
                character->mCharacterFlags |= CHARACTER_FLAG_NOT_REMOVABLE;
            } else {
                character->mCharacterFlags &= ~CHARACTER_FLAG_NOT_REMOVABLE;
            }
        }
    }
}

void SetCharacterRemovable(Party *party, Character *character, BOOL enabled) {
    s32 index = FindMemberIndex(party, character);
    if (index != -1) {
        SetMemberRemovable(party, index, enabled);
    }
}

s32 CountRemovableMembers(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (IsRemovableMember(party, i)) {
            count++;
        }
    }
    return count;
}

s32 Party::InsertPlayerMember(PlayerMemberRecord *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = mMemberCount;
    }
    if (mMemberCount == 24) {
        mMemberCount = 23;
    }
    for (i = mMemberCount; i >= index; i--) {
        mMembers[i + 1] = mMembers[i];
    }
    ResetPartyMember(&mMembers[index]);
    mMembers[index].mKind = PARTY_MEMBER_PLAYER;
    mMembers[index].mData.mRecord.mPlayer.mPlayerIndex = source->mPlayerIndex;
    mMembers[index].mData.mRecord.mPlayer.mPlayerKind = source->mPlayerKind;
    mMembers[index].mData.mRecord.mPlayer.mRideKind = source->mRideKind;
    mMembers[index].mData.mRecord.mPlayer.mStatusValues = source->mStatusValues;
    mMembers[index].mData.mRecord.mPlayer.mPosition = source->mPosition;
    {
        EnumInt playerId;
        s32 spawnId;
        mMembers[index].mData.mRecord.mPlayer.mHeading = source->mHeading;
        playerId = (EnumInt) source->mIds.mPlayerId;
        spawnId = source->mIds.mSpawnId;
        mMembers[index].mData.mRecord.mPlayer.mIds.mPlayerId = playerId;
        mMembers[index].mData.mRecord.mPlayer.mIds.mSpawnId = spawnId;
    }
    mMembers[index].mSpawnCharacterId = tag;
    mMemberCount++;
    AssignMemberIndices();
    return index;
}

s32 InsertPokemonMember(Party *party, PokemonSpawnParams *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = party->mMemberCount;
    }
    if (party->mMemberCount == 24) {
        party->mMemberCount = 23;
    }
    for (i = party->mMemberCount; i >= index; i--) {
        party->mMembers[i + 1] = party->mMembers[i];
    }
    ResetPartyMember(&party->mMembers[index]);
    party->mMembers[index].mKind = PARTY_MEMBER_POKEMON;
    party->mMembers[index].mData.mRecord.mPokemon.mSpecies = source->mSpecies;
    party->mMembers[index].mData.mRecord.mPokemon.mKind = source->mKind;
    party->mMembers[index].mData.mRecord.mPokemon.mPokemonFlags = source->mPokemonFlags;
    party->mMembers[index].mData.mRecord.mPokemon.mPosition = source->mPosition;
    party->mMembers[index].mData.mRecord.mPokemon.mHeading = source->mHeading;
    party->mMembers[index].mData.mRecord.mPokemon.mUnk_1c = source->mUnk_1c;
    party->mMembers[index].mData.mRecord.mPokemon.mUnk_20 = source->mUnk_20;
    party->mMembers[index].mData.mRecord.mPokemon.mSpawnMapId = source->mSpawnMapId;
    party->mMembers[index].mData.mRecord.mPokemon.mSpawnId = source->mSpawnId;
    party->mMembers[index].mData.mRecord.mPokemon.mPartyIndex = source->mPartyIndex;
    party->mMembers[index].mData.mRecord.mPokemon.mUnk_2a = source->mUnk_2a;
    party->mMembers[index].mData.mRecord.mPokemon.mSourcePokemon = source->mSourcePokemon;
    party->mMembers[index].mData.mRidden = FALSE;
    party->mMembers[index].mData.mNotRemovable = FALSE;
    party->mMembers[index].mSpawnCharacterId = tag;
    party->mMemberCount++;
    party->AssignMemberIndices();
    return index;
}

// Takes an NPC on the map into the party and returns its member index; for other kinds does nothing and gives 0.
s32 AddNpcMember(Party *party, Character *character, s32 index) {
    PlayerMemberRecord entry;
    u16 zeroes[6];
    s32 i;
    s32 x;
    s32 typeId;
    MapSpawnMgr *spawnMgr;
    s32 kind = character->GetCharacterKind();
    if (kind != CHARACTER_KIND_PLAYER && kind == CHARACTER_KIND_NPC) {
        Player *player = (Player *) character;
        spawnMgr = character->mAccessMap->mSpawnMgr;
        entry.mPlayerKind = PLAYER_CHARACTER_NPC;
        entry.mRideKind = PLAYER_RIDE_KIND_NONE;
        __clear(zeroes, sizeof(zeroes));
        entry.mStatusValues.mValues[0] = zeroes[0];
        entry.mStatusValues.mValues[1] = zeroes[1];
        entry.mStatusValues.mValues[2] = zeroes[2];
        entry.mStatusValues.mValues[3] = zeroes[3];
        entry.mStatusValues.mValues[4] = zeroes[4];
        entry.mStatusValues.mValues[5] = zeroes[5];
        entry.mPlayerIndex = party->mPlayerIndex;
        entry.mIds.mPlayerIdOrDataIndex = character->GetCharacterId();
        typeId = character->GetCharacterId();
        x = -1;
        if (typeId == x && player->mKind == PLAYER_CHARACTER_NPC) {
            x = player->mCharacterIndex;
        }
        entry.mIds.mCharacterIndex = x;
        entry.mIds.mSpawnId = FindSpawnId(spawnMgr, character);
        entry.mPosition.mVec.x = 0;
        entry.mPosition.mVec.y = 0;
        entry.mPosition.mVec.z = 0;
        entry.mHeading = 0;
        i = party->InsertPlayerMember(&entry, character->mSpawnCharacterId, index);
        SetCharacterHandle(&party->mMembers[i].mCharacter, character);
        character->SetMemberIndex(i);
        character->SetCharacterPartyIndex(party->mPlayerIndex);
        return i;
    }
    return 0;
}

void RemoveMemberAt(Party *party, u32 index) {
    for (; index < party->mMemberCount - 1; index++) {
        party->mMembers[index] = party->mMembers[index + 1];
    }
    ResetPartyMember(&party->mMembers[party->mMemberCount - 1]);
    party->mMemberCount--;
    party->AssignMemberIndices();
}

void RemoveMemberCharacter(Party *party, Character *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (GetMemberCharacterInline(party, i) == character) {
            RemoveMemberAt(party, i);
            if (character->GetCharacterKind() == CHARACTER_KIND_NPC) {
                character->SetCharacterPartyIndex(-1);
                character->SetMemberIndex(0xff);
            }
            return;
        }
    }
}

void MoveMemberToIndex(Party *party, Character *character, s32 targetIndex) {
    u32 i;
    PartyMember swapped;
    if (targetIndex < 0 && targetIndex >= party->mMemberCount) {
        return;
    }
    for (i = 0; i < party->mMemberCount; i++) {
        if (GetMemberCharacterInline(party, i) == character) {
            s32 current;
            swapped.mCharacter.mCharacter = NULL;
            swapped.mTrailTarget.mPoint = NULL;
            swapped.mTrailTarget.mHasPosition = FALSE;
            swapped.mTrailTarget.mHeadDistance = 0;
            swapped.mTrailTarget.mPosition.x = swapped.mTrailTarget.mPosition.y = swapped.mTrailTarget.mPosition.z = 0;
            ResetPartyMember(&swapped);
            current = i;
            while (targetIndex != current) {
                if (targetIndex < current) {
                    swapped = party->mMembers[current - 1];
                    party->mMembers[current - 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current--;
                } else {
                    swapped = party->mMembers[current + 1];
                    party->mMembers[current + 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current++;
                }
            }
            party->AssignMemberIndices();
            return;
        }
    }
}

void SetPartyRideKind(Party *party, s32 rideKind) {
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mData.mRecord.mPokemon.mPokemonFlags = rideKind;
        }
    }
}

s32 GetPartyRideKind(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            return party->mMembers[i].mData.mRecord.mPokemon.mPokemonFlags;
        }
    }
    return 0;
}

// Ends the ride: no ride kind for the players, no Pokemon marked as ridden.
void ClearPartyRide(Party *party) {
    s32 notRidden = 0;
    s32 noRideKind = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mData.mRecord.mPokemon.mPokemonFlags = noRideKind;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mData.mRidden = notRidden;
        }
    }
}

static inline TrailPoint *GetPartyTrailSlot(Party *party, s32 slot) {
    return &party->mTrail[slot];
}

// Cuts the first loop between two linked trail points that holds no member's target.
void Party::CutTrailLoops() {
    Vec3 *position;
    s32 length = GetTrailLength(this);
    s32 i = 0;
    s32 firstMember = 0;
    s32 notValid = 0;
    s32 noSlot = 0;
    s32 memberCount;
    s32 dropCount;
    u32 linkSerial;
    u32 slotSerial;
    for (; i < length; i++) {
        if (i < 3) {
            continue;
        }
        s32 slot = mTrailHeadIndex - i;
        if (slot < 0) {
            slot += TRAIL_LENGTH;
        }
        s32 linkSlot = mTrailLinks[slot];
        if (linkSlot == ~noSlot) {
            continue;
        }
        linkSerial = mTrail[linkSlot].mSerial;
        slotSerial = mTrail[slot].mSerial;
        memberCount = mMemberCount;
        s32 j = firstMember;
        for (; j < memberCount; j++) {
            s32 isValid = notValid;
            u32 serial;
            TrailPoint *point = mMembers[j].mTrailTarget.mPoint;
            if (point != NULL) {
                serial = mMembers[j].mTrailTarget.mSerial;
                if (serial == point->mSerial) {
                    isValid = 1;
                }
            }
            if (isValid != 0) {
                serial = mMembers[j].mTrailTarget.mSerial;
                if (linkSerial >= serial - 1) {
                    if (serial + 1 >= slotSerial) {
                        break;
                    }
                }
            }
        }
        if (j != memberCount) {
            continue;
        }
        dropCount = linkSlot - slot - 2;
        if (dropCount < 0) {
            dropCount += TRAIL_LENGTH;
        }
        s32 middleSlot = linkSlot - 1;
        if (middleSlot < 0) {
            middleSlot += TRAIL_LENGTH;
        }
        Vec3 middle;
        u8 hasTarget[24];
        u32 targetSerials[24];
        middle.z = 0;
        middle.y = 0;
        middle.x = 0;
        TrailPoint *slotPoint = &mTrail[slot];
        position = &slotPoint->mPosition;
        AddCopyToVec(&middle, *position);
        TrailPoint *linkPoint = &mTrail[linkSlot];
        position = &linkPoint->mPosition;
        AddCopyToVec(&middle, *position);
        middle.x >>= 1;
        middle.y >>= 1;
        middle.z >>= 1;
        mTrail[middleSlot].mPosition.x = middle.x;
        mTrail[middleSlot].mPosition.y = middle.y;
        mTrail[middleSlot].mPosition.z = middle.z;
        mTrail[middleSlot].mFlags = 0;
        mTrail[middleSlot].mFlags |= TRAIL_POINT_CUT;
        s32 noLink = ~0;
        mTrailLinks[slot] = noLink;
        mTrailLinks[middleSlot] = noLink;
        for (; i < length; i++) {
            s32 otherSlot;
            u32 otherSerial;
            s32 otherLink;
            otherSlot = mTrailHeadIndex - i;
            if (otherSlot < 0) {
                otherSlot += TRAIL_LENGTH;
            }
            otherLink = mTrailLinks[otherSlot];
            if (otherLink == ~0) {
                continue;
            }
            otherSerial = mTrail[otherLink].mSerial;
            if (linkSerial > otherSerial) {
                if (otherSerial > slotSerial) {
                    mTrailLinks[otherSlot] = noLink;
                    continue;
                }
            }
            if (otherSerial <= slotSerial) {
                s32 newLink = dropCount + otherLink;
                if (newLink < 0) {
                    newLink += TRAIL_LENGTH;
                } else if (newLink >= TRAIL_LENGTH) {
                    newLink -= TRAIL_LENGTH;
                }
                mTrailLinks[otherSlot] = newLink;
            }
        }
        s32 stillValid;
        s32 k;
        for (k = 0; k < memberCount; k++) {
            stillValid = 0;
            TrailPoint *targetPoint = mMembers[k].mTrailTarget.mPoint;
            if (targetPoint != NULL) {
                u32 pointSerial = mMembers[k].mTrailTarget.mSerial;
                if (pointSerial == targetPoint->mSerial) {
                    stillValid = 1;
                }
            }
            hasTarget[k] = stillValid;
            targetSerials[k] = mMembers[k].mTrailTarget.mSerial;
        }
        s32 endSlot = mTrailHeadIndex - length;
        if (endSlot < 0) {
            endSlot += TRAIL_LENGTH;
        }
        middleSlot--;
        if (middleSlot < 0) {
            middleSlot += TRAIL_LENGTH;
        }
        while (slot != endSlot) {
            mTrail[middleSlot].mSerial = mTrail[slot].mSerial;
            mTrail[middleSlot].mPosition = mTrail[slot].mPosition;
            mTrail[middleSlot].mStepLength = mTrail[slot].mStepLength;
            mTrail[middleSlot].mHeadDistance = mTrail[slot].mHeadDistance;
            mTrail[middleSlot].mPosition = mTrail[slot].mPosition;
            mTrail[middleSlot].mFlags = mTrail[slot].mFlags;
            mTrailLinks[middleSlot] = mTrailLinks[slot];
            middleSlot--;
            if (middleSlot < 0) {
                middleSlot += TRAIL_LENGTH;
            }
            slot--;
            if (slot < 0) {
                slot += TRAIL_LENGTH;
            }
        }
        for (k = 0; k < memberCount; k++) {
            if (hasTarget[k] != 0) {
                if (targetSerials[k] <= slotSerial) {
                    for (s32 stepsBack = 0; stepsBack < length - dropCount; stepsBack++) {
                        s32 stepSlot = mTrailHeadIndex - stepsBack;
                        if (stepSlot < 0) {
                            stepSlot += TRAIL_LENGTH;
                        }
                        if (targetSerials[k] == mTrail[stepSlot].mSerial) {
                            mMembers[k].mTrailTarget.mPoint = GetPartyTrailSlot(this, stepSlot);
                            if (GetPartyTrailSlot(this, stepSlot) != NULL) {
                                mMembers[k].mTrailTarget.mSerial = mTrail[stepSlot].mSerial;
                                mMembers[k].mTrailTarget.mHeadDistance = mTrail[stepSlot].mHeadDistance;
                                position = &GetPartyTrailSlot(this, stepSlot)->mPosition;
                                mMembers[k].mTrailTarget.mPosition = *position;
                                mMembers[k].mTrailTarget.mHasPosition = 1;
                            }
                            break;
                        }
                    }
                }
            }
        }
        mTrailTailIndex += dropCount;
        if (mTrailTailIndex >= TRAIL_LENGTH) {
            mTrailTailIndex -= TRAIL_LENGTH;
        }
        break;
    }
}

static inline TrailPoint *GetTrailPointBack(Party *party, s32 stepsBack) {
    if (stepsBack < 0) {
        stepsBack = 0;
    }
    if (stepsBack >= GetTrailLength(party)) {
        stepsBack = GetTrailLength(party) - 1;
    }
    s32 slot = party->mTrailHeadIndex - stepsBack;
    if (slot < 0) {
        slot += TRAIL_LENGTH;
    }
    return &party->mTrail[slot];
}

static inline Vec3 *GetTrailPointPosition(TrailPoint *point) {
    return &point->mPosition;
}

// Adds the leader's position to the trail the followers walk, once it has moved far enough.
void AddTrailPoint(Party *party, Vec3 *position, BOOL jumping, BOOL onLadder, u8 hasFlag8) {
    Vec3 delta;
    Vec3 previousDelta;
    Vec3 linkDelta;
    Vec3 *linkPosition;
    s32 addPoint = 0;
    s32 length = GetTrailLength(party);
    s32 moved;
    s32 flag8Bit;
    s32 ladderBit;
    TrailPoint *candidate;
    s32 jumpBit;
    if (length == 0) {
        moved = addPoint;
        party->mTrailTailIndex = moved;
        party->mTrailHeadIndex = party->mTrailTailIndex;
    } else {
        TrailPoint *newest = GetTrailPointBack(party, 0);
        Vec3 *newestPosition = &newest->mPosition;
        delta = *newestPosition;
        SubtractVecCopy(&delta, *position);
        moved = VEC_Mag(&delta);
        if (moved < 0x200) {
            return;
        }
        // Only the first point of a jump is recorded.
        if (newest->mFlags & TRAIL_POINT_JUMP && jumping) {
            return;
        }
        // A new point starts when the kind of movement changes or the step gets long; otherwise the newest one moves.
        if (length == 1) {
            addPoint = 1;
        } else {
            TrailPoint *previous = GetTrailPointBack(party, 1);
            u8 previousFlags = previous->mFlags;
            u8 newestFlags = newest->mFlags;
            if ((newestFlags & TRAIL_POINT_JUMP) != 0 != ((previousFlags & TRAIL_POINT_JUMP) != 0) ||
                (newestFlags & TRAIL_POINT_LADDER) != 0 != ((previousFlags & TRAIL_POINT_LADDER) != 0) ||
                (newestFlags & 8) != 0 != ((previousFlags & 8) != 0) || newest->mStepLength >= 0x2000) {
                addPoint = 1;
            } else {
                previousDelta = *GetTrailPointPosition(previous);
                SubtractVecCopy(&previousDelta, *position);
                moved = VEC_Mag(&previousDelta);
                addPoint = 0;
            }
        }
    }
    if (addPoint != 0) {
        party->mTrailHeadIndex++;
        if (party->mTrailHeadIndex == TRAIL_LENGTH) {
            party->mTrailHeadIndex = 0;
        }
        if (party->mTrailTailIndex == party->mTrailHeadIndex) {
            party->mTrailTailIndex++;
            if (party->mTrailTailIndex == TRAIL_LENGTH) {
                party->mTrailTailIndex = 0;
            }
        }
        party->mTrailSerial++;
    }
    TrailPoint *point = &party->mTrail[party->mTrailHeadIndex];
    point->mSerial = party->mTrailSerial;
    point->mStepLength = 0;
    point->mHeadDistance = 0;
    point->mPosition = *position;
    point->mFlags = 1;
    if (jumping) {
        point->mFlags |= TRAIL_POINT_JUMP;
    }
    if (onLadder) {
        point->mFlags |= TRAIL_POINT_LADDER;
    }
    if (hasFlag8) {
        point->mFlags |= 8;
    }
    point->mStepLength = moved;
    s32 noLink = ~0;
    party->mTrailLinks[party->mTrailHeadIndex] = noLink;
    party->CutTrailLoops();
    // Recompute each point's distance from the head and find a nearby older point to link to this one.
    s32 headDistance = 0;
    s32 bestSlot = -1;
    s32 bestLength = 0x2000;
    s32 count = GetTrailLength(party);
    s32 zero = 0;
    for (s32 k = 0; k < count; k++) {
        s32 slot = party->mTrailHeadIndex - k;
        if (slot < 0) {
            slot += TRAIL_LENGTH;
        }
        party->mTrail[slot].mHeadDistance = headDistance;
        headDistance += party->mTrail[slot].mStepLength;
        if (k > 3) {
            if (party->mTrailLinks[slot] == ~zero) {
                u8 pointFlags = point->mFlags;
                u8 slotFlags = party->mTrail[slot].mFlags;
                jumpBit = (pointFlags & TRAIL_POINT_JUMP) ? (1) : (zero);
                if (((slotFlags & TRAIL_POINT_JUMP) ? (1) : (zero)) == jumpBit) {
                    ladderBit = (pointFlags & TRAIL_POINT_LADDER) ? (1) : (zero);
                    if (((slotFlags & TRAIL_POINT_LADDER) ? (1) : (zero)) == ladderBit) {
                        flag8Bit = (pointFlags & 8) ? (1) : (zero);
                        if (((slotFlags & 8) ? (1) : (zero)) == flag8Bit) {
                            candidate = &party->mTrail[slot];
                            linkPosition = &candidate->mPosition;
                            linkDelta = *linkPosition;
                            SubtractVecCopy(&linkDelta, *position);
                            s32 gap = GetVecLengthXZ(&linkDelta);
                            if (bestLength > gap) {
                                bestLength = gap;
                                bestSlot = slot;
                            }
                        }
                    }
                }
            }
        }
    }

    party->mTrailLinks[bestSlot] = party->mTrailHeadIndex;
}

s32 GetTrailLength(Party *party) {
    s32 head = party->mTrailHeadIndex;
    if (head == -1) {
        return 0;
    }
    if (head < party->mTrailTailIndex) {
        return head - party->mTrailTailIndex + 65;
    }
    return head - party->mTrailTailIndex + 1;
}

void ResetTrail(Party *party) {
    s32 i = 0;
    party->mPrevPixel.x = party->mPrevPixel.y = party->mPrevPixel.z = 0;
    party->mUpdateFrames = 0;
    party->mStillFrames = 0;
    party->mTrailHeadIndex = -1;
    party->mTrailTailIndex = 0;
    party->mTrailSerial = 0;
    TrailPoint *lastPoint = &party->mTrail[TRAIL_LENGTH - 1];
    s32 initial = 0;
    for (; i < TRAIL_LENGTH; i++) {
        TrailPoint *point = &party->mTrail[i];
        if (point) {
            point->mOlder = i > 0 ? &party->mTrail[i - 1] : lastPoint;
            point->mNewer = i < TRAIL_LENGTH - 1 ? &party->mTrail[i + 1] : &party->mTrail[0];
            point->mSerial = initial;
            point->mStepLength = initial;
            point->mHeadDistance = initial;
            point->mFlags = initial;
        }
        party->mTrailLinks[i] = ~0;
    }
    s32 memberCount = party->mMemberCount;
    s32 zero;
    s32 j = zero = 0;
    for (; j < memberCount; j++) {
        party->mMembers[j].mTrailTarget.mPoint = 0;
        party->mMembers[j].mTrailTarget.mHasPosition = zero;
        party->mMembers[j].mTrailTarget.mHeadDistance = zero;
        party->mMembers[j].mTrailTarget.mPosition.x = party->mMembers[j].mTrailTarget.mPosition.y =
            party->mMembers[j].mTrailTarget.mPosition.z = zero;
    }
}

static inline Vec3 *GetPartyPositionPtr(Party *party) {
    return &party->mPosition;
}

static inline Vec3 *GetTrailTargetPosition(TrailTarget *trailTarget) {
    return &trailTarget->mPosition;
}

// Point of the trail where the member belongs; FOLLOW_MEMBER_REAR asks for the place behind the last one.
BOOL GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 unused, u8 groundBound, u8 sideStep) {
    s32 spacingOrValid = party->mSpacing;
    s32 distance = member * spacingOrValid;
    if (member == FOLLOW_MEMBER_REAR) {
        distance = party->mMemberCount * spacingOrValid;
        s32 length = GetTrailLength(party);
        if (length < 2) {
            *output = *GetPartyPositionPtr(party);
        } else {
            s32 i = 1;
            for (; i < length; i++) {
                TrailPoint *newerPoint = GetTrailPointBack(party, i - 1);
                TrailPoint *olderPoint = GetTrailPointBack(party, i);
                if (olderPoint->mHeadDistance > distance) {
                    s32 ratio = DivideFixed(distance - newerPoint->mHeadDistance,
                                            olderPoint->mHeadDistance - newerPoint->mHeadDistance);
                    if (ratio <= 0) {
                        *output = *GetTrailPointPosition(newerPoint);
                    } else if (ratio >= 0x1000) {
                        *output = *GetTrailPointPosition(olderPoint);
                    } else {
                        Vec3 between;
                        between = *GetTrailPointPosition(olderPoint);
                        SubtractVecCopy(&between, *GetTrailPointPosition(newerPoint));
                        ResizeVec(&between, ratio);
                        AddCopyToVec(&between, *GetTrailPointPosition(newerPoint));
                        *output = between;
                    }
                    break;
                }
            }
            if (i == length) {
                *output = *GetTrailPointPosition(GetTrailPointBack(party, length - 1));
            }
        }
        return TRUE;
    }
    party->mMembers[member].mGroundBound = groundBound;
    TrailTarget *trailTarget = &party->mMembers[member].mTrailTarget;
    spacingOrValid = 0;
    TrailPoint *point = trailTarget->mPoint;
    if (point != NULL) {
        if (trailTarget->mSerial == point->mSerial) {
            spacingOrValid = 1;
        }
    }
    if (spacingOrValid != 0) {
        TrailPoint *newer = point->mNewer;
        s32 pointDistance = point->mHeadDistance;
        if (pointDistance > 0 &&
            (groundBound == 0 || (!(point->mFlags & TRAIL_POINT_JUMP) && !(newer->mFlags & TRAIL_POINT_LADDER))) &&
            newer->mHeadDistance < distance && distance <= pointDistance) {
            distance = DivideFixed(distance - newer->mHeadDistance, pointDistance - newer->mHeadDistance);
            if (distance <= 0) {
                *output = *GetTrailPointPosition(newer);
            } else if (distance >= 0x1000) {
                *output = *GetTrailPointPosition(point);
            } else {
                Vec3 between;
                between = *GetTrailPointPosition(point);
                SubtractVecCopy(&between, *GetTrailPointPosition(newer));
                ResizeVec(&between, distance);
                AddCopyToVec(&between, *GetTrailPointPosition(newer));
                *output = between;
            }
            if (sideStep != 0 && member > 0) {
                Vec3 direction;
                direction = *GetTrailPointPosition(newer);
                SubtractVecCopy(&direction, *GetTrailPointPosition(point));
                if (GetVecLengthXZ(&direction) > 0) {
                    NormalizeVecXZ(&direction);
                    direction.x = MUL_FIXED12_ROUNDED(direction.x, 0x1000);
                    direction.z = MUL_FIXED12_ROUNDED(direction.z, 0x1000);
                    member &= 1;
                    if (member != 0) {
                        output->x -= direction.z;
                        output->z += direction.x;
                    } else {
                        output->x += direction.z;
                        output->z -= direction.x;
                    }
                }
            }
        } else {
            *output = *GetTrailPointPosition(point);
        }
    } else if (trailTarget->mHasPosition != 0) {
        *output = *GetTrailTargetPosition(trailTarget);
    } else {
        CharacterHandle *handle = &party->mMembers[member].mCharacter;
        if (IsCharacterHandleValid(handle)) {
            *output = *GetCharacterHandlePosition(handle);
        } else {
            *output = *GetPartyPositionPtr(party);
        }
    }
    return TRUE;
}

BOOL GetGroundSidePosition(Party *party, s32 member, Vec3 *output) {
    return GetFollowPosition(party, member, output, 0, 1, 1);
}

BOOL GetFlyingSidePosition(Party *party, s32 member, Vec3 *output) {
    return GetFollowPosition(party, member, output, 0, 0, 1);
}

BOOL Party::GetGroundTrailPosition(s32 member, Vec3 *output) {
    return GetFollowPosition(this, member, output, 0, 1, 0);
}

BOOL Party::GetFlyingTrailPosition(s32 member, Vec3 *output) {
    return GetFollowPosition(this, member, output, 0, 0, 0);
}

BOOL Party::IsMemberTrailClear(s32 member) {
    if (member == FOLLOW_MEMBER_REAR) {
        return FALSE;
    }
    s32 isValid = 0;
    TrailPoint *point = mMembers[member].mTrailTarget.mPoint;
    if (point != NULL) {
        u32 serial = mMembers[member].mTrailTarget.mSerial;
        if (serial == point->mSerial) {
            isValid = 1;
        }
    }
    if (isValid != 0) {
        while (point->mHeadDistance > 0) {
            u8 flags = point->mFlags;
            if (flags & TRAIL_POINT_JUMP) {
                return FALSE;
            }
            if (flags & TRAIL_POINT_LADDER) {
                return FALSE;
            }
            if (flags & 8) {
                return FALSE;
            }
            point = point->mNewer;
        }
    }
    return TRUE;
}

BOOL Party::CanMemberSkipAhead(s32 member) {
    if (member == FOLLOW_MEMBER_REAR) {
        return FALSE;
    }
    s32 isValid = 0;
    TrailPoint *point = mMembers[member].mTrailTarget.mPoint;
    if (point != NULL) {
        u32 serial = mMembers[member].mTrailTarget.mSerial;
        if (serial == point->mSerial) {
            isValid = 1;
        }
    }
    if (isValid != 0) {
        if ((point->mFlags & TRAIL_POINT_JUMP) != 0 || (point->mNewer->mFlags & TRAIL_POINT_LADDER) != 0) {
            s32 canSkip = 0;
            for (; point->mHeadDistance > 0;) {
                point = point->mNewer;
                u8 flags = point->mFlags;
                if ((flags & TRAIL_POINT_JUMP) == 0 && (flags & TRAIL_POINT_LADDER) == 0) {
                    canSkip = 1;
                    Character *character = mMembers[member].mCharacter.GetCharacter();
                    if (character != NULL) {
                        if (character->IsPointInView(&point->mPosition, character->mViewExtent)) {
                            canSkip = 0;
                        }
                    }
                    break;
                }
            }
            return canSkip;
        }
        return FALSE;
    }
    return FALSE;
}

Vec3 Party::GetMemberSkipPosition(s32 member) {
    if (member == FOLLOW_MEMBER_REAR) {
        return mPosition;
    }
    if (CanMemberSkipAhead(member)) {
        TrailPoint *point = mMembers[member].mTrailTarget.mPoint->mNewer;
        u8 flags;
        while (((flags = point->mFlags) & TRAIL_POINT_JUMP) || (flags & TRAIL_POINT_LADDER)) {
            if (point->mHeadDistance == 0) {
                return point->mPosition;
            }
            point = point->mNewer;
        }
        return point->mPosition;
    }
    Vec3 position;
    GetGroundTrailPosition(member, &position);
    return position;
}

void Party::SkipMemberAhead(s32 member) {
    if (member == FOLLOW_MEMBER_REAR) {
        return;
    }
    s32 isValid = 0;
    TrailPoint *point = mMembers[member].mTrailTarget.mPoint;
    if (point != NULL) {
        u32 serial = mMembers[member].mTrailTarget.mSerial;
        if (serial == point->mSerial) {
            isValid = 1;
        }
    }
    if (isValid != 0) {
        TrailPoint *newer = point->mNewer;
        while ((newer->mFlags & TRAIL_POINT_JUMP) || (newer->mFlags & TRAIL_POINT_LADDER)) {
            if (newer->mHeadDistance == 0) {
                break;
            }
            newer = newer->mNewer;
        }
        mMembers[member].mTrailTarget.mPoint = newer;
        if (newer != NULL) {
            mMembers[member].mTrailTarget.mSerial = newer->mSerial;
            mMembers[member].mTrailTarget.mHeadDistance = newer->mHeadDistance;
            Vec3 *position = &newer->mPosition;
            mMembers[member].mTrailTarget.mPosition = *position;
            mMembers[member].mTrailTarget.mHasPosition = 1;
        }
    }
}

// Moves each follower's target point along the leader's trail, keeping the members spaced out.
void UpdateTrailTargets(Party *party) {
    Vec3 delta, current;
    s32 length = GetTrailLength(party);
    u32 i;
    s32 wanted;
    s32 distance;
    u8 *flags;
    if (length < 2) {
        return;
    }
    s32 one = 1;
    TrailPoint *oldestValue = GetTrailPointBack(party, length - 1);
    TrailPoint *oldest = oldestValue;
    for (i = 1; i < party->mMemberCount; i++) {
        PartyMember *member = &party->mMembers[i];
        if (IsCharacterHandleValid(&member->mCharacter)) {
            wanted = i * party->mSpacing;
            s32 isValid = 0;
            TrailPoint *point = member->mTrailTarget.mPoint;
            if (point != NULL) {
                u32 serial = member->mTrailTarget.mSerial;
                if (serial == point->mSerial) {
                    isValid = one;
                }
            }
            // The target is still valid: move it one point on if that still leaves this member's gap.
            if (isValid != 0) {
                TrailPoint *newer = point->mNewer;
                if (point->mHeadDistance != 0) {
                    Vec3 *characterPosition = GetCharacterHandlePosition(&member->mCharacter);
                    Vec3 *position = &point->mPosition;
                    delta = *position;
                    current = *characterPosition;
                    SubtractFromVec(&delta, current);
                    distance = GetVecLengthXZ(&delta);
                    position = &newer->mPosition;
                    CopyPosition(&delta, position);
                    SubtractVecCopy(&delta, *characterPosition);
                    s32 newerDistance = GetVecLengthXZ(&delta);
                    s32 isPokemon = member->mKind == PARTY_MEMBER_POKEMON ? one : 0;
                    flags = &point->mFlags;
                    // A jump point is passed once the next one is nearer.
                    s32 jumpFlag = *flags & TRAIL_POINT_JUMP;
                    if (jumpFlag != 0 && distance > newerDistance) {
                        member->mTrailTarget.mPoint = newer;
                        if (newer != NULL) {
                            member->mTrailTarget.mSerial = newer->mSerial;
                            member->mTrailTarget.mHeadDistance = newer->mHeadDistance;
                            position = &newer->mPosition;
                            member->mTrailTarget.mPosition = *position;
                            member->mTrailTarget.mHasPosition = one;
                        }
                    } else if (newer->mHeadDistance >= wanted) {
                        if (member->mGroundBound == 0 || (jumpFlag == 0 && (newer->mFlags & TRAIL_POINT_LADDER) == 0)) {
                            if (isPokemon != 0 || distance < 0x2000) {
                                member->mTrailTarget.mPoint = newer;
                                if (newer != NULL) {
                                    member->mTrailTarget.mSerial = newer->mSerial;
                                    member->mTrailTarget.mHeadDistance = newer->mHeadDistance;
                                    position = &newer->mPosition;
                                    member->mTrailTarget.mPosition = *position;
                                    member->mTrailTarget.mHasPosition = one;
                                }
                            }
                        }
                    }
                }
            } else if (member->mSnapToHead != 0) {
                TrailPoint *newest = GetTrailPointBack(party, 0);
                member->mTrailTarget.mPoint = newest;
                if (newest != NULL) {
                    member->mTrailTarget.mSerial = newest->mSerial;
                    member->mTrailTarget.mHeadDistance = newest->mHeadDistance;
                    Vec3 *position = &newest->mPosition;
                    member->mTrailTarget.mPosition = *position;
                    member->mTrailTarget.mHasPosition = one;
                }
                member->mSnapToHead = 0;
            } else {
                // The target was lost: search back from the head for a point at the right distance.
                if (member->mTrailTarget.mHasPosition != 0) {
                    wanted = member->mTrailTarget.mHeadDistance;
                }
                member->mTrailTarget.mPoint = oldest;
                if (oldest != NULL) {
                    member->mTrailTarget.mSerial = oldest->mSerial;
                    member->mTrailTarget.mHeadDistance = oldest->mHeadDistance;
                    Vec3 *position = &oldest->mPosition;
                    member->mTrailTarget.mPosition = *position;
                    member->mTrailTarget.mHasPosition = one;
                }
                for (s32 j = one; j < length; j++) {
                    TrailPoint *stepPoint = GetTrailPointBack(party, j);
                    if (stepPoint->mHeadDistance > wanted) {
                        member->mTrailTarget.mPoint = stepPoint;
                        if (stepPoint != NULL) {
                            member->mTrailTarget.mSerial = stepPoint->mSerial;
                            member->mTrailTarget.mHeadDistance = stepPoint->mHeadDistance;
                            Vec3 *position = &stepPoint->mPosition;
                            member->mTrailTarget.mPosition = *position;
                            member->mTrailTarget.mHasPosition = one;
                        }
                        break;
                    }
                }
            }
        } else {
            member->mTrailTarget.mPoint = 0;
            member->mTrailTarget.mHasPosition = 0;
            member->mTrailTarget.mHeadDistance = 0;
            member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
        }
    }
}

// Closes the party up when it stands still and a Pokemon member is out of view.
void UpdateFollowSpacing(Party *party) {
    if (party->mStillFrames < 40) {
        party->mSpacing = FOLLOW_SPACING_MAX;
        return;
    }
    s32 offscreenIndex = 0;
    s32 offscreenRadius = 0;
    Character *noCharacter = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            PartyMember *member = &party->mMembers[i];
            Character *character =
                IsCharacterHandleValid(&member->mCharacter) ? party->mMembers[i].mCharacter.mCharacter : noCharacter;
            if (character) {
                Map *map = character->mAccessMap;
                if (map) {
                    s32 radius = character->mViewExtent + 8;
                    s32 margin = -radius;
                    if (IsBoxInMapView(map, character->GetPosition(), margin, margin) == FALSE) {
                        offscreenIndex = i;
                        offscreenRadius = radius;
                    }
                }
            }
        }
    }
    if (offscreenIndex != 0) {
        party->mSpacing = (0xc000 - offscreenRadius) / offscreenIndex;
        if (party->mSpacing > FOLLOW_SPACING_MAX) {
            party->mSpacing = FOLLOW_SPACING_MAX;
        }
    }
}

// Only followers away from the party position count; the first of them with no control ends it as TRUE.
BOOL AreFollowerControlsDone(Party *party) {
    Vec3 origin = party->mPosition;
    s32 count = party->mMemberCount;
    s32 i = 1;
    s32 originX = origin.x;
    s32 originY = origin.y;
    s32 originZ = origin.z;
    for (; i < count; i++) {
        if (party->mMembers[i].mRecalled == 0) {
            Player *follower = GetMemberCharacter(party, i);
            if (follower != NULL) {
                Vec3 offset;
                offset.x = (s32) originX;
                offset.y = (s32) originY;
                offset.z = (s32) originZ;
                SubtractVec(&offset, follower->GetPosition());
                if (GetVecLengthXZ(&offset) >= 0x1000) {
                    if (follower->mControl == NULL) {
                        return TRUE;
                    }
                    if (follower->IsControlDone() == FALSE) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

void RecallFollowers(Party *party, BOOL plainOnly) {
    u32 i;
    if (plainOnly != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            EnumInt isPartner = IsPokemonMemberWithId(party, i, SPAWN_CHARACTER_ID_PARTNER);
            s32 kindOrRecall = party->mMembers[i].mKind;
            if (isPartner != 0) {
                kindOrRecall = 0;
            } else if (kindOrRecall == PARTY_MEMBER_POKEMON &&
                       party->mMembers[i].mSpawnCharacterId == SPAWN_CHARACTER_ID_EXTRA_POKEMON) {
                kindOrRecall = 0;
            } else if (kindOrRecall == PARTY_MEMBER_POKEMON && party->mMembers[i].mData.mNotRemovable == 0) {
                kindOrRecall = 1;
            } else {
                kindOrRecall = 0;
            }
            if (kindOrRecall != 0) {
                RecallMember(&party->mMembers[i]);
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            RecallMember(&party->mMembers[i]);
        }
    }
}

// Sends every follower that has not been recalled running to the party's position.
void StartFollowerRunsToPosition(Party *party, BOOL paceByDistance) {
    Vec3 target = party->mPosition;
    u32 i;
    if (paceByDistance != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                Player *memberCharacter = GetMemberCharacter(party, i);
                if (memberCharacter != NULL) {
                    Vec3 offset;
                    s32 runSpeed;
                    offset.x = target.x;
                    offset.y = target.y;
                    offset.z = target.z;
                    SubtractVec(&offset, memberCharacter->GetPosition());
                    offset.y = 0;
                    // Far followers get a run speed that grows with their distance; near ones keep their own.
                    if (GetVecLengthXZ(&offset) < 0x2000) {
                        runSpeed = 0;
                    } else {
                        runSpeed = GetVecLengthXZ(&offset) / 30;
                    }
                    SetRunSpeedControl(gCharacterMgr, memberCharacter, &target, runSpeed);
                }
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                Player *memberCharacter = GetMemberCharacter(party, i);
                if (memberCharacter != NULL) {
                    SetRunControl(gCharacterMgr, memberCharacter, &target);
                }
            }
        }
    }
}

// After any return the trail restarts and the party counts as long since still.
void ReturnRecalledFollowers(Party *party) {
    s32 anyReturned = 0;
    Vec3 leaderPos;
    u32 i;
    Player *leader = GetMemberCharacter(party, 0);
    Vec3 *sourcePos;
    if (leader != NULL) {
        sourcePos = leader->GetPosition();
        leaderPos.x = sourcePos->x;
        leaderPos.y = sourcePos->y;
        leaderPos.z = sourcePos->z;
    } else {
        sourcePos = &party->mPosition;
        leaderPos.x = sourcePos->x;
        leaderPos.y = sourcePos->y;
        leaderPos.z = sourcePos->z;
    }
    for (i = 1; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mRecalled != 0) {
            ReturnRecalledMember(&party->mMembers[i], &leaderPos);
            anyReturned = 1;
        }
    }
    if (anyReturned != 0) {
        ResetTrail(party);
        party->mStillFrames = 600;
    }
}

// Updates the follow spacing and trail each frame and counts the frames the party has stood still.
void UpdateParty(Party *party) {
    s32 count = party->mMemberCount;
    if (count > 0) {
        s32 i;
        s32 x;
        s32 y;
        s32 z;
        s32 cellX;
        s32 cellY;
        s32 cellZ;
        Vec3 *pos;
        TrailPoint *point;
        UpdateFollowSpacing(party);
        for (i = 0; i < count; i++) {
            NopPartyMember(&party->mMembers[i]);
        }
        if (GetTrailLength(party) < 1) {
            pos = &party->mPosition;
            x = pos->x;
            y = pos->y;
            z = pos->z;
        } else {
            s32 k;
            i = 0;
            if (GetTrailLength(party) <= 0) {
                i = GetTrailLength(party) - 1;
            }
            k = party->mTrailHeadIndex - i;
            if (k < 0) {
                k += 64;
            }
            point = &party->mTrail[k];
            pos = &point->mPosition;
            x = pos->x;
            y = pos->y;
            z = pos->z;
        }
        // Compared in pixels, so a move inside one pixel counts as still.
        cellX = x >> 9;
        cellY = y >> 9;
        cellZ = z >> 9;
        if (cellX != party->mPrevPixel.x || cellY != party->mPrevPixel.y || cellZ != party->mPrevPixel.z) {
            party->mPrevPixel.x = cellX;
            party->mPrevPixel.y = cellY;
            party->mPrevPixel.z = cellZ;
            party->mStillFrames = 0;
        } else {
            party->mStillFrames++;
        }
        party->mUpdateFrames++;
        UpdateTrailTargets(party);
    }
}

// Sends the player's HP and partner gauge to the HP gauge, zeros for the gauge without a partner.
void SetMenuStatus(Party *party) {
    GameData *game = gGameData;
    SetMenuHpGaugeHp(gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mHp);
    game = gGameData;
    SetMenuHpGaugeHpMax(gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mHpMax);
    if (FindPartnerIndex(party) != -1) {
        game = gGameData;
        SetMenuHpGaugePartnerValue(
            gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mPartnerGauge);
        game = gGameData;
        SetMenuHpGaugePartnerFraction(
            gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mPartnerGaugeFraction);
        game = gGameData;
        SetMenuHpGaugePartnerMax(
            gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[party->mPlayerIndex])->mPartnerGaugeMax);
    } else {
        SetMenuHpGaugePartnerValue(gMenuMgr, 0);
        SetMenuHpGaugePartnerFraction(gMenuMgr, 0);
        SetMenuHpGaugePartnerMax(gMenuMgr, 0);
    }
}

void ModeBase::FillSaveData(SaveData *save) {}

void ModeMgr::FillSaveData(SaveData *save) {
    if (mCurrentMode != NULL) {
        mCurrentMode->FillSaveData(save);
    }
}

void BuildSaveData(GameData *game, SaveData *save) {
    MI_CpuFill8(save, 0, sizeof(*save));
    InitSaveData(save);
    gModeMgr->FillSaveData(save);
    SaveParty(game->mParties, save);
    SavePlayerRecord(game->mPlayerRecords, save);
    SavePlayStats(gPlayStats, save);
}

void BuildCommonData(GameData *game, CommonData *destination) {
    MI_CpuCopy8(game, destination, sizeof(CommonData));
    destination->mUnk_0004 = GetCommonDataWord();
}

void SetCommonData(GameData *game, CommonData *source) {
    game->mTextSpeed = source->mTextSpeed;
    game->mKeyLayout = source->mKeyLayout;
    game->mMessageWindowStyle = source->mMessageWindowStyle;
    game->mUnk_0003 = source->mUnk_0003;
    game->mUnk_0004 = source->mUnk_0004;
    game->mStampState = source->mStampState;
    game->mUnlockFlags = source->mUnlockFlags;
    game->mDeliveryFlags = source->mDeliveryFlags;
    game->mStampYear = source->mStampYear;
    game->mStampMonth = source->mStampMonth;
    game->mStampDay = source->mStampDay;
    game->mStampWeekday = source->mStampWeekday;
    game->mRandomPlayerId = source->mRandomPlayerId;
    game->mUnk_0014 = source->mUnk_0014;
    game->mDeliveryMissions = source->mDeliveryMissions;
    LoadDeliveryMissions();
    CopyDeliveriesToScenarioList(gMissionData);
}

// Stores a delivery mission and its texts in the slot picked by the number in its name.
s32 RegisterDeliveryMission(GameData *game, DeliveryMissionFile *file) {
    u8 *scenarioData = (u8 *) file + file->mDataOffset;
    u32 scenarioSize = file->mDataSize;
    TextFile *textFile = (TextFile *) ((u8 *) file + file->mTextsOffset);
    DataFile dataFile;
    DeliveryMission *dataFileEntry;
    DeliveryMission *entry;
    char numberText[12];
    u16 *textDest;
    u16 *textFileEntry;
    s32 number;
    u32 i;
    s32 wasUsed;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, scenarioData, scenarioSize);
    dataFileEntry = (DeliveryMission *) FindDataFileEntry(&dataFile, "scenariolist");
    strcpy(numberText, strchr(dataFileEntry->mName, 0x30));
    number = 0;
    for (i = 0; i < 10; i++) {
        s32 digit = numberText[i];
        if (digit < 48 || digit > 57) {
            break;
        }
        number = number * 10 + (digit - 48);
    }
    if (number - 1 >= 0 && number - 1 < 7) {
        entry = &game->mDeliveryMissions.mEntries[number - 1];
        if (entry->mName[0] != 0) {
            wasUsed = 1;
        } else {
            wasUsed = 0;
        }
        MI_CpuCopy8(dataFileEntry, entry, 100);
        textDest = entry->mTextBuffer;
        if (dataFileEntry->mTitleId != 0) {
            entry->mTitleOffset = textDest - entry->mTextBuffer;
            textFileEntry = GetTextFileEntry(gMessageTextMgr, textFile, dataFileEntry->mTitleId);
            while (1) {
                *textDest = *textFileEntry;
                if (*textDest == 0) {
                    break;
                }
                textDest++;
                textFileEntry++;
            }
            textDest++;
        } else {
            entry->mTitleOffset = 0;
        }
        if (dataFileEntry->mTextId != 0) {
            entry->mTextOffset = textDest - entry->mTextBuffer;
            textFileEntry = GetTextFileEntry(gMessageTextMgr, textFile, dataFileEntry->mTextId);
            while (1) {
                *textDest = *textFileEntry;
                if (*textDest == 0) {
                    break;
                }
                textDest++;
                textFileEntry++;
            }
            textDest++;
        } else {
            entry->mTextOffset = 0;
        }
        if (dataFileEntry->mClientId != 0) {
            entry->mClientOffset = textDest - entry->mTextBuffer;
            textFileEntry = GetTextFileEntry(gMessageTextMgr, textFile, dataFileEntry->mClientId);
            while (1) {
                *textDest = *textFileEntry;
                if (*textDest == 0) {
                    break;
                }
                textDest++;
                textFileEntry++;
            }
            textDest++;
        } else {
            entry->mClientOffset = 0;
        }
        if (wasUsed == 0) {
            SetDeliveryMissionNew(game, number + 0x1038, TRUE);
        }
    }
    return number - 1;
}

void GameData::ClearDeliveryMission(s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            MI_CpuFill8(&mDeliveryMissions.mEntries[slot], 0, sizeof(mDeliveryMissions.mEntries[slot]));
        }
    }
}

BOOL IsDeliveryMissionUnlocked(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        if (missionId == DELIVERY_MISSION_FIRST_ID) {
            return IsStampStateSet(game);
        }
        return HasDeliveryUnlockBit(game, missionId);
    }
    return FALSE;
}

BOOL IsDeliveryMissionNew(GameData *game, s32 missionId) {
    if (IsDeliveryMissionUnlocked(game, missionId) == FALSE) {
        return FALSE;
    }
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << slot)) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void SetDeliveryMissionNew(GameData *game, s32 missionId, BOOL isNew) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if (isNew != 0) {
                game->mDeliveryFlags |= 1 << slot;
            } else {
                game->mDeliveryFlags &= ~(1 << slot);
            }
        }
    }
}

BOOL HasDeliveryUnlockBit(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << (slot + DELIVERY_UNLOCKED_SHIFT))) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void UnlockDeliveryMission(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            game->mDeliveryFlags |= 1 << (slot + DELIVERY_UNLOCKED_SHIFT);
        }
    }
}

u16 *GetDeliveryMissionTitle(GameData *game, s32 missionId) {
    s32 entryIndex;
    if (IsDeliveryMissionUnlocked(game, missionId) == FALSE) {
        return NULL;
    }
    entryIndex = missionId - DELIVERY_MISSION_FIRST_ID;
    if (entryIndex < 0 || entryIndex >= 7) {
        return NULL;
    }
    return &game->mDeliveryMissions.mEntries[entryIndex]
                .mTextBuffer[game->mDeliveryMissions.mEntries[entryIndex].mTitleOffset];
}

u16 *GetDeliveryMissionText(GameData *game, s32 missionId) {
    s32 entryIndex;
    if (IsDeliveryMissionUnlocked(game, missionId) == FALSE) {
        return NULL;
    }
    entryIndex = missionId - DELIVERY_MISSION_FIRST_ID;
    if (entryIndex < 0 || entryIndex >= 7) {
        return NULL;
    }
    return &game->mDeliveryMissions.mEntries[entryIndex]
                .mTextBuffer[game->mDeliveryMissions.mEntries[entryIndex].mTextOffset];
}

u16 *GetDeliveryMissionClient(GameData *game, s32 missionId) {
    s32 entryIndex;
    if (IsDeliveryMissionUnlocked(game, missionId) == FALSE) {
        return NULL;
    }
    entryIndex = missionId - DELIVERY_MISSION_FIRST_ID;
    if (entryIndex < 0 || entryIndex >= 7) {
        return NULL;
    }
    return &game->mDeliveryMissions.mEntries[entryIndex]
                .mTextBuffer[game->mDeliveryMissions.mEntries[entryIndex].mClientOffset];
}

u32 GetDeliveryMissionPlaceId(GameData *game, s32 missionId) {
    s32 entryIndex;
    if (IsDeliveryMissionUnlocked(game, missionId) == FALSE) {
        return 0;
    }
    entryIndex = missionId - DELIVERY_MISSION_FIRST_ID;
    if (entryIndex < 0 || entryIndex >= 7) {
        return 0;
    }
    return game->mDeliveryMissions.mEntries[entryIndex].mPlaceId;
}

BOOL IsRengerNetUnlocked(GameData *gameData) {
    return (gameData->mUnlockFlags & UNLOCK_FLAG_RENGER_NET) > 0 ? TRUE : FALSE;
}

void SetRengerNetUnlocked(GameData *gameData, BOOL isUnlocked) {
    if (isUnlocked != 0) {
        gameData->mUnlockFlags |= UNLOCK_FLAG_RENGER_NET;
    } else {
        gameData->mUnlockFlags &= ~UNLOCK_FLAG_RENGER_NET;
    }
}

BOOL IsPasswordUnlocked(GameData *gameData) {
    if ((gameData->mUnlockFlags & UNLOCK_FLAG_PASSWORD) > 0) {
        return TRUE;
    }
    return FALSE;
}

void SetPasswordUnlocked(GameData *gameData, BOOL isUnlocked) {
    if (isUnlocked != 0) {
        gameData->mUnlockFlags |= UNLOCK_FLAG_PASSWORD;
    } else {
        gameData->mUnlockFlags &= ~UNLOCK_FLAG_PASSWORD;
    }
}

void GetStampDate(GameData *gameData, u32 *year, s32 *month, u32 *day, s32 *weekday) {
    *year = gameData->mStampYear;
    *month = gameData->mStampMonth;
    *day = gameData->mStampDay;
    *weekday = gameData->mStampWeekday;
}

void ClearStampState(GameData *gameData) {
    gameData->mStampState = STAMP_STATE_NONE;
}

void SetStampDate(GameData *gameData) {
    s32 date[4];
    gameData->mStampState = STAMP_STATE_DATED;
    if (GetDate(date) == 0) {
        gameData->mStampYear = date[0];
        gameData->mStampMonth = date[1];
        gameData->mStampDay = date[2];
        gameData->mStampWeekday = date[3];
    } else {
        gameData->mStampYear = 0;
        gameData->mStampMonth = 1;
        gameData->mStampDay = 1;
        gameData->mStampWeekday = 0;
    }
}

void SetStampSent(GameData *gameData) {
    gameData->mStampState = STAMP_STATE_SENT;
}

// TRUE with no stamp yet, or with the state the password save set.
BOOL IsStampUndated(GameData *gameData) {
    BOOL isUndated = TRUE;
    u8 state = gameData->mStampState;
    if (state != STAMP_STATE_NONE && state != STAMP_STATE_PASSWORD) {
        isUndated = FALSE;
    }
    return isUndated;
}

BOOL IsStampDated(GameData *gameData) {
    if (gameData->mStampState == STAMP_STATE_DATED) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsStampSent(GameData *gameData) {
    if (gameData->mStampState == STAMP_STATE_SENT) {
        return TRUE;
    }
    return FALSE;
}

void SetStampStateByPassword(GameData *gameData) {
    if (gameData->mStampState == STAMP_STATE_NONE) {
        gameData->mStampState = STAMP_STATE_PASSWORD;
    }
}

BOOL IsStampStateSet(GameData *gameData) {
    if (gameData->mStampState != STAMP_STATE_NONE) {
        return TRUE;
    }
    return FALSE;
}

// Resets the game data to begin a mission: progress is kept, the party and mission start over.
void GameData::SetupForMission(s32 missionId) {
    BlankMemberState blank;
    SaveData *save = new SaveData;
    SaveData *current = GetSaveData(gGameData);
    s32 i;
    s32 j;
    save->mUnk_0000 = current->mUnk_0000;
    save->mUnk_0001 = current->mUnk_0001;
    save->mUnk_0002 = current->mUnk_0002;
    save->mUnk_0003 = current->mUnk_0003;
    save->mScenarioNameId = current->mScenarioNameId;
    save->mMapNameId = current->mMapNameId;
    save->mPlayerKind = current->mPlayerKind;
    save->mName = current->mName;
    save->mVariables = current->mVariables;
    save->mSecondaryVariables = current->mSecondaryVariables;
    save->mTrialClearFlags = current->mTrialClearFlags;
    save->mRank = current->mRank;
    save->mLevel = current->mLevel;
    save->mReviveCount = current->mReviveCount;
    save->mHp = current->mHp;
    save->mPartnerGauge = current->mPartnerGauge;
    save->mPartnerGaugeFraction = current->mPartnerGaugeFraction;
    save->mReviveMaxBonus = current->mReviveMaxBonus;
    save->mHpMaxBonus = current->mHpMaxBonus;
    save->mPokemonMaxBonus = current->mPokemonMaxBonus;
    save->mExperience = current->mExperience;
    save->mZukanStates = current->mZukanStates;
    save->mDictionaryStates = current->mDictionaryStates;
    save->mPlayStats = current->mPlayStats;
    save->mMapRandomValue = current->mMapRandomValue;
    save->mMissionRecords = current->mMissionRecords;
    save->mParty = current->mParty;
    save->mScriptFields = current->mScriptFields;
    save->mSoundSeqs = current->mSoundSeqs;
    save->mMissionState = current->mMissionState;
    save->mMapObjectRecords = current->mMapObjectRecords;
    save->mMapState = current->mMapState;
    // Saved script, sound and map states are dropped.
    save->mScriptFields.mIsWritten = 0;
    save->mSoundSeqs.mIsWritten = 0;
    save->mMapObjectRecords.mHasRecords = 0;
    save->mMapState.mIsWritten = 0;
    save->mHp = 999;
    save->mPartnerGauge = 0;
    save->mPartnerGaugeFraction = 0;
    __clear(&blank, 12);
    // The party is just the player and a partner; which partner depends on the chosen character.
    save->mParty.mIsWritten = 1;
    save->mParty.mMemberCount = 1;
    save->mParty.mMembers[0].mIsPlayer = 1;
    save->mParty.mMembers[0].mRecalled = 0;
    save->mParty.mMembers[0].mTalkScriptId = 0;
    save->mParty.mMembers[0].mSpawnCharacterId = 0;
    save->mParty.mMembers[0].mUnk_3c = 0;
    save->mParty.mMembers[0].mKind = PLAYER_CHARACTER_PLAYER;
    save->mParty.mMembers[0].mRideKind = 0;
    __clear(blank.mStatusValues, sizeof(blank.mStatusValues));
    save->mParty.mMembers[0].mStatusValues.mValues[0] = blank.mStatusValues[0];
    save->mParty.mMembers[0].mStatusValues.mValues[1] = blank.mStatusValues[1];
    save->mParty.mMembers[0].mStatusValues.mValues[2] = blank.mStatusValues[2];
    save->mParty.mMembers[0].mStatusValues.mValues[3] = blank.mStatusValues[3];
    save->mParty.mMembers[0].mStatusValues.mValues[4] = blank.mStatusValues[4];
    save->mParty.mMembers[0].mStatusValues.mValues[5] = blank.mStatusValues[5];
    save->mParty.mMembers[0].mPlayerIndex = 0;
    save->mParty.mMembers[0].mPlayerPosition.mVec = blank.mPosition;
    save->mParty.mMembers[0].mPlayerHeading = 0;
    save->mParty.mMembers[0].mPlayerId = save->mPlayerKind == 0 ? 1 : 2;
    save->mParty.mMemberCount++;
    save->mParty.mMembers[1].mIsPlayer = 0;
    save->mParty.mMembers[1].mRecalled = 0;
    save->mParty.mMembers[1].mTalkScriptId = 0;
    save->mParty.mMembers[1].mSpawnCharacterId = SPAWN_CHARACTER_ID_PARTNER;
    save->mParty.mMembers[1].mUnk_3c = 0;
    save->mParty.mMembers[1].mRidden = 0;
    save->mParty.mMembers[1].mNotRemovable = 0;
    {
        s32 species = 0;
        if (save->mPlayerKind == 0) {
            species = SPECIES_MINUN_PARTNER;
        } else if (save->mPlayerKind == 1) {
            species = SPECIES_PLUSLE_PARTNER;
        }
        save->mParty.mMembers[1].mSpecies = species;
    }
    save->mParty.mMembers[1].mKind = POKEMON_KIND_FOLLOWER;
    save->mParty.mMembers[1].mPokemonFlags = 0;
    save->mParty.mMembers[1].mPokemonPosition.mVec = blank.mPosition;
    save->mParty.mMembers[1].mPokemonHeading = 0;
    save->mParty.mMembers[1].mUnk_20 = 0;
    save->mParty.mMembers[1].mUnk_24 = 0;
    save->mParty.mMembers[1].mSpawnIds.mSpawnMapId = -1;
    save->mParty.mMembers[1].mSpawnIds.mSpawnId = -1;
    save->mParty.mMembers[1].mPokemonPlayerIndex.mPlayerIndex = 0;
    save->mParty.mMembers[1].mSourcePokemon = 0;
    save->mMissionState.mIsWritten = 1;
    save->mMissionState.mMissionId = missionId;
    save->mMissionState.mMissionInfoIndex = 0;
    save->mMissionState.mIsFreeMode = 0;
    save->mMissionState.mUnk_11 = 0;
    save->mMissionState.mMapId = 0;
    save->mMissionState.mUnk_14 = 0;
    save->mMissionState.mUnk_18 = 0;
    save->mMissionState.mUnk_1c = 0;
    save->mMissionState.mRestartScriptId = 0;
    save->mMissionState.mRestartMessageId = 0;
    j = 0;
    for (i = 0; i < 32; i++) {
        save->mMissionState.mVariables[i] = j;
    }
    for (j = 0; j < 32; j++) {
        save->mMissionState.mPlayerVariables[j] = 0;
    }
    ApplySaveData(this, save);
    delete save;
}

BOOL IsExcludedVariable(u32 variableId) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (variableId == gExcludedVariableIds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// Writes only the progress parts of the current game into a save and keeps the rest of it.
void CopyProgressToSaveData(GameData *game, SaveData *save) {
    SaveData *built = new SaveData;
    s32 i;
    s32 j;
    BuildSaveData(game, built);
    for (i = 0; i < 0x100; i++) {
        if (IsExcludedVariable(i) == FALSE) {
            save->mVariables.mValues[i] = built->mVariables.mValues[i];
        }
    }
    for (i = 0; i < 0x7b; i++) {
        save->mSecondaryVariables.mValues[i] = built->mSecondaryVariables.mValues[i];
    }
    for (j = 0; j < 0x25; j++) {
        save->mTrialClearFlags.mFlags[j] = built->mTrialClearFlags.mFlags[j];
    }
    save->mRank = built->mRank;
    save->mLevel = built->mLevel;
    save->mReviveCount = built->mReviveCount;
    save->mReviveMaxBonus = built->mReviveMaxBonus;
    save->mHpMaxBonus = built->mHpMaxBonus;
    save->mPokemonMaxBonus = built->mPokemonMaxBonus;
    save->mExperience = built->mExperience;
    for (j = 0; j < 0xd6; j++) {
        save->mZukanStates.mStates[j] = built->mZukanStates.mStates[j];
    }
    for (j = 0; j < 0x90; j++) {
        save->mDictionaryStates.mStates[j] = built->mDictionaryStates.mStates[j];
    }
    save->mPlayStats.mIsWritten = built->mPlayStats.mIsWritten;
    save->mPlayStats.mStatValues = built->mPlayStats.mStatValues;
    save->mPlayStats.mAssistStats = built->mPlayStats.mAssistStats;
    save->mPlayStats.mZukanStats = built->mPlayStats.mZukanStats;
    save->mPlayStats.mMapStats = built->mPlayStats.mMapStats;
    save->mPlayStats.mUnk_4c8 = built->mPlayStats.mUnk_4c8;
    for (i = 0; i < 65; i++) {
        save->mMissionRecords.mRecords[i].mStatus = built->mMissionRecords.mRecords[i].mStatus;
        save->mMissionRecords.mRecords[i].mIsCompleted = built->mMissionRecords.mRecords[i].mIsCompleted;
        save->mMissionRecords.mRecords[i].mUnk_04 = built->mMissionRecords.mRecords[i].mUnk_04;
    }
    delete built;
}

void ResetPendingCount(GameData *gameData) {
    gameData->mPendingCount = 0;
}

void GameData::AddPendingCountToStat() {
    if (GetStat(gPlayStats, 0x11000013) != 0) {
        AddStat(gPlayStats, 0x11000007, mPendingCount);
    }
}

void IncrementPendingCount(GameData *gameData) {
    gameData->mPendingCount++;
}

void NopTrailPointConstructor(void *point) {}

Party *ConstructParty(Party *party) {
    PartyMember *member = party->mMembers;
    do {
        member->mCharacter.mCharacter = 0;
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.z = 0;
        member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y;
        ResetPartyMember(member);
        member++;
    } while (member != &party->mMembers[24]);
    __cxa_vec_ctor(party->mTrail, 0x40, 0x24, NopTrailPointConstructor, NopTrailPointDestructor);
    return party;
}

GameData::GameData() : mUnk_56e0(0) {
    CompressibleFile compressibleFile;
    DataFile dataFile;
    Party *parties;
    u32 fileDataSize;
    void *fileData;
    parties = mParties;
    __cxa_vec_ctor(parties, 1, 0x1340, (void (*)(void *)) ConstructParty, (void (*)(void *)) DestructParty);
    ResetParty(parties, 0);
    InitTuningValues(&mTuningValues);
    gGameData = this;
    mSaveDataLoaded = 0;
    mUnk_56e1 = 2;
    InitAndOpenFile(&compressibleFile, "player/global_csv.dat");
    mGlobalFile = AllocBlock(GetFileTotalSize(&compressibleFile, 1));
    ReadFileData(&compressibleFile, mGlobalFile, 0);
    DC_FlushRange(mGlobalFile, GetFileDataSize(&compressibleFile));
    fileDataSize = GetFileDataSize(&compressibleFile);
    fileData = mGlobalFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, fileData, fileDataSize);
    mRankTable = (RankRow *) FindDataFileEntry(&dataFile, "rankdata");
    mRankMax = *(u16 *) FindDataFileEntry(&dataFile, "rankdatamax");
    mLevelTable = (LevelRow *) FindDataFileEntry(&dataFile, "leveldata");
    mLevelMax = *(u16 *) FindDataFileEntry(&dataFile, "leveldatamax");
    if (IsFileOpen(&compressibleFile)) {
        FS_CloseFile(&compressibleFile);
    }
    ResetPendingCount(this);
    InitCommonData(this);
    SetupNewGame();
}

GameData::~GameData() {
    gGameData = NULL;
    ::operator delete(mGlobalFile);
    __cxa_vec_cleanup(mParties, 1, 0x1340, (void (*)(void *)) DestructParty);
}

void NopTrailPointDestructor(void *point) {}

Party *DestructParty(Party *party) {
    __cxa_vec_cleanup(party->mTrail, 0x40, 0x24, NopTrailPointDestructor);
    return party;
}

s32 ComputeLineLengthLimit(LevelRow *levelRow) {
    return levelRow->mLineLength * 43 / 100;
}

BOOL GameData::IsSaveLoadedWithStatZero() {
    if (mSaveDataLoaded == 0) {
        return FALSE;
    }
    if (GetStat(gPlayStats, 0x11000013) == 0) {
        return TRUE;
    }
    return FALSE;
}
