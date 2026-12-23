#include "Save/play_stats.h"
#include "Save/play_stats_get.h"
#include "Save/play_stats_set.h"
#include "Save/play_stats_set_entry.h"
#include "Save/play_stats_add.h"
#include "Save/play_stats_add_entry.h"
#include "Save/play_stats_get_nop.h"
#include "Save/play_stats_get_64.h"
#include "Save/play_stats_set_add_64.h"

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
