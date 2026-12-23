#include "Save/play_stats.h"
#include "Mission/mission_data.h"
#include "types.h"
#include "Mission/mission_triggers.h"
#include "Map/map_bg.h"
#include "Runtime/string_functions.h"
#include "processor_copy_and_fill_loops.h"
#include "string_length_count.h"
#include "Character/character_mgr.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Character/spawns_from_character.h"
#include "Map/spawn_slot.h"
#include "Yakumono/yakumono.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Character/character.h"
#include "Player/player_motions.h"
#include "Character/character_talk.h"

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

PlayStats *gPlayStats;

u32 GetStat(PlayStats *stats, u32 statId) {
    u32 index = statId & STAT_INDEX_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        return stats->mValues[index];
    }
    return 0;
}

u32 GetStatEntry(PlayStats *stats, u32 statId, u32 entry) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 type = statId & STAT_TYPE_MASK;
    if (type == STAT_TYPE_2) {
        return (&stats->mAssistStats[entry])[index];
    }
    if (type == STAT_TYPE_ZUKAN) {
        return (&stats->mZukanStats[entry])[index];
    }
    if (type == STAT_TYPE_4) {
        return (&stats->mMapStats[entry])[index];
    }
    return 0;
}

void SetStat(PlayStats *stats, u32 statId, u32 value) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    u32 type = statId & STAT_TYPE_MASK;
    if (type == STAT_TYPE_VALUE) {
        if (mode != 0) {
            if (mode != STAT_KEEP_MAX || stats->mValues[index] >= value) {
                if (mode != STAT_KEEP_MIN || stats->mValues[index] <= value) {
                    return;
                }
            }
        }
        stats->mValues[index] = value;
        UpdateTotalStats(stats, statId, 0);
    }
}

void SetStatEntry(PlayStats *stats, u32 statId, u32 entry, u32 value) {
    u32 index;
    u32 type;
    u32 mode;

    index = statId & STAT_INDEX_MASK;
    type = statId & STAT_TYPE_MASK;
    mode = statId & STAT_KEEP_MASK;
    if (type == STAT_TYPE_2) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mAssistStats[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mAssistStats[entry])[index] > value)) {
            (&stats->mAssistStats[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_ZUKAN) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mZukanStats[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mZukanStats[entry])[index] > value)) {
            (&stats->mZukanStats[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_4) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mMapStats[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mMapStats[entry])[index] > value)) {
            (&stats->mMapStats[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    }
}

void AddStat(PlayStats *stats, u32 statId, u32 value) {
    u32 index;
    u32 mode;
    u32 type;
    u32 current;
    u32 *slot;

    index = statId & STAT_INDEX_MASK;
    mode = statId & STAT_KEEP_MASK;
    type = statId & STAT_TYPE_MASK;
    if (type != STAT_TYPE_VALUE) {
        return;
    }
    slot = &stats->mValues[index];
    current = *slot;
    value = value + current;
    if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
        *slot = value;
        UpdateTotalStats(stats, statId, 0);
    }
}

// The value is added before the keep test, so a keep-max or keep-min stat compares the sum.
void AddStatEntry(PlayStats *stats, u32 statId, u32 entry, u32 value) {
    u32 index;
    u32 type;
    u32 mode;
    u32 *slot;
    u32 current;

    index = statId & STAT_INDEX_MASK;
    type = statId & STAT_TYPE_MASK;
    mode = statId & STAT_KEEP_MASK;
    if (type == STAT_TYPE_2) {
        slot = &(&stats->mAssistStats[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_ZUKAN) {
        slot = &(&stats->mZukanStats[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_4) {
        slot = &(&stats->mMapStats[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    }
}

s32 NopGetStat(PlayStats *stats, u32 statId) {
    return 0;
}

u64 GetStat64(PlayStats *stats, u32 statId) {
    u32 index = statId & STAT_INDEX_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        return stats->mValues64[index];
    }
    return 0;
}

void SetStat64(PlayStats *stats, u32 statId, u64 value) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mValues64[index] < value) ||
            (mode == STAT_KEEP_MIN && value < stats->mValues64[index])) {
            stats->mValues64[index] = value;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}

void AddStat64(PlayStats *stats, u32 statId, s32 delta) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        u64 sum = delta + stats->mValues64[index];
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mValues64[index] < sum) ||
            (mode == STAT_KEEP_MIN && sum < stats->mValues64[index])) {
            stats->mValues64[index] = sum;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}

s64 GetSignedStat64(PlayStats *stats, u32 statId) {
    u32 index = statId & STAT_INDEX_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        return stats->mSignedValues64[index];
    }
    return 0;
}

void AddSignedStat64(PlayStats *stats, u32 statId, s64 delta) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        s64 sum = delta + stats->mSignedValues64[index];
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mSignedValues64[index] < sum) ||
            (mode == STAT_KEEP_MIN && sum < stats->mSignedValues64[index])) {
            stats->mSignedValues64[index] = sum;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}

// Only two stats act: one's entries are summed into another stat, the other is copied to mPlayFrames.
void UpdateTotalStats(PlayStats *stats, u32 statId, u32 entry) {
    u32 total;
    u32 highest;
    u32 value;
    s32 i;

    if (statId == 0x21000000) {
        highest = 0;
        total = highest;
        i = highest;
        for (i = 0; i < 19; i++) {
            value = GetStatEntry(stats, 0x21000000, i);
            total += value;
            if (highest < value) {
                highest = value;
            }
        }
        SetStat(stats, 0x1100000a, total);
    } else if (statId == 0x13000000) {
        stats->mPlayFrames = GetStat64(stats, 0x13000000);
    }
}
