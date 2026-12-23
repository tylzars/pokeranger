#pragma once

#include "types.h"

// stat id fields: type, keep rule, index
#define STAT_TYPE_MASK 0xf0000000
#define STAT_TYPE_VALUE 0x10000000
#define STAT_KEEP_MASK 0xf00000
#define STAT_KEEP_MIN 0x100000
#define STAT_KEEP_MAX 0x200000
#define STAT_INDEX_MASK 0xfffff
#define STAT_TYPE_ZUKAN 0x30000000
#define STAT_TYPE_2 0x20000000
#define STAT_TYPE_4 0x40000000
struct PlayStats {
    PlayStats();
    ~PlayStats();
    /* 0x000 */ u64 mPlayFrames;
    /* 0x008 */ u32 mValues[1];
    /* 0x00c */ u8 pad_00c[0x70];
    /* 0x07c */ u64 mValues64[2];
    /* 0x08c */ s64 mSignedValues64[1];
    /* 0x094 */ u8 pad_094[0x18];
    /* 0x0ac */ u32 mAssistStats[1];
    /* 0x0b0 */ u8 pad_0b0[0x48];
    /* 0x0f8 */ u32 mZukanStats[1];
    /* 0x0fc */ u8 pad_0fc[0x354];
    /* 0x450 */ u32 mMapStats[1];
    /* 0x454 */ u8 pad_454[0x70];
    /* 0x4c4 */ u8 mUnk_4c4[1];
};

u32 GetStatEntry(PlayStats *stats, u32 statId, u32 entry);
u32 GetStat(PlayStats *stats, u32 statId);

void RefreshTotalStats(PlayStats *stats, u32 statId, u32 entry);

void AddSignedStat64(PlayStats *stats, u32 statId, s64 delta);
s64 GetSignedStat64(PlayStats *stats, u32 statId);
void AddStat64(PlayStats *stats, u32 statId, s32 delta);
void SetStat64(PlayStats *stats, u32 statId, u64 value);

struct PlayStats;

u64 GetStat64(PlayStats *stats, u32 statId);

s32 NopGetStat(PlayStats *stats, u32 statId);

void AddStatEntry(PlayStats *stats, u32 statId, u32 entry, u32 value);

void AddStat(PlayStats *stats, u32 statId, u32 value);

void SetStatEntry(PlayStats *stats, u32 statId, u32 entry, u32 value);

void SetStat(PlayStats *stats, u32 statId, u32 value);

struct SaveData;
struct StoredPlayStats;

void LoadPlayStats(PlayStats *stats, SaveData *save);
void SavePlayStats(PlayStats *stats, SaveData *save);
void ClearStoredPlayStats(StoredPlayStats *stored);
s32 ConvertLineLength(s64 value);
s32 ConvertRiddenDistance(s64 value);
s32 ConvertWalkedDistance(s64 value);
