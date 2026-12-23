#include "main/code_0201a104.h"
#include "main/code_0201a0ac.h"

#pragma thumb on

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
        u64 sum = (s64) delta + stats->mValues64[index];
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
