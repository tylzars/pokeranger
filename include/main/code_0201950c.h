#pragma once

#include "types.h"

struct PlayerRecord;
struct PlayStats;
struct GameData;
struct LevelRow;

struct SaveData;

struct Unk020dd284 {
    /* 0x0 */ u32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
};

struct Unk020dd264 {
    /* 0x00 */ const char *mUnk_00[8];
};

extern const Unk020dd264 gDeliveryMissionPaths;

void SetProgressVariable(PlayerRecord *record);
void SyncStatusVariables(PlayerRecord *record);
void RefreshLevelStats(PlayerRecord *record);
LevelRow *GetLevelRowForExperience(PlayerRecord *record);
void AddExperience(PlayerRecord *record, u32 points);
u32 GetLevelExperience(PlayerRecord *record);
u32 GetNextLevelExperience(PlayerRecord *record);
u8 GetLevelCap(PlayerRecord *record);
u32 func_02019824(PlayerRecord *record);
u32 GetMissionProgress(PlayerRecord *record);
void SetPartnerGaugeFraction(PlayerRecord *record, s32 hundredths);
void SetPartnerGauge(PlayerRecord *record, s32 value);
void SetHp(PlayerRecord *record, s32 value);
void func_02019940(PlayerRecord *record, s32 value);
void SavePlayerRecord(PlayerRecord *record, SaveData *save);
void LoadPlayerRecord(PlayerRecord *record, SaveData *save);
u32 GetPlayerType(PlayerRecord *record);
void ResetSaveData(GameData *game);
SaveData *GetSaveData(GameData *game);
void ApplySaveData(GameData *game, SaveData *save);
void InitSaveData(SaveData *save);
void InitCommonData(GameData *game);
void LoadDeliveryMissions();
void RefreshAllTotalStats(PlayStats *stats);
