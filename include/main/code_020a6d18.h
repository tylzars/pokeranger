#pragma once

#include "types.h"

struct TrialSpawnPick;
struct TrialGroupEntry;
struct Trial;
#define PARTNER_SPECIES_ID 236
#define FIRST_SPAWN_GROUP_ID 1000

BOOL UpdateTrialConditions(Trial *trial);
void AddTrialCondition(Trial *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3);
void UpdateTrialSpawns(Trial *trial);
s32 PickTrialSpawns(Trial *trial, u16 variant, s32 spawnId, TrialSpawnPick *picks, s32 count);

typedef struct TrialGroup {
    /* 0 */ TrialGroupEntry *mEntries;
    /* 4 */ u16 mTotalWeight;
    /* 6 */ u16 mEntryCount;
} TrialGroup;

s32 PickUnusedGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count);
s32 PickGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count);
void ResetTrial(Trial *trial);
void StartTrial(Trial *trial);

typedef struct TrialGroupEntry {
    /* 00 */ u16 mGroupId;
    /* 02 */ u16 mSpecies;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mWeight;
    /* 08 */ s16 mTimeBonusSeconds;
    /* 0a */ u16 mScore;
} TrialGroupEntry;
