#include "main/code_0201a104.h"
#include "main/code_0201a0ac.h"

#pragma thumb on

void func_0201a234(Unk0201a5c8 *stats, u32 statId, u64 value) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mUnk_7c[index] < value) ||
            (mode == STAT_KEEP_MIN && value < stats->mUnk_7c[index])) {
            stats->mUnk_7c[index] = value;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}

void AddStat64(Unk0201a5c8 *stats, u32 statId, s32 delta) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        u64 sum = (s64) delta + stats->mUnk_7c[index];
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mUnk_7c[index] < sum) ||
            (mode == STAT_KEEP_MIN && sum < stats->mUnk_7c[index])) {
            stats->mUnk_7c[index] = sum;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}

s64 func_0201a180(Unk0201a5c8 *stats, u32 statId) {
    u32 index = statId & STAT_INDEX_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        return stats->mUnk_8c[index];
    }
    return 0;
}

void func_0201a104(Unk0201a5c8 *stats, u32 statId, s64 delta) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        s64 sum = delta + stats->mUnk_8c[index];
        if (mode == 0 || (mode == STAT_KEEP_MAX && stats->mUnk_8c[index] < sum) ||
            (mode == STAT_KEEP_MIN && sum < stats->mUnk_8c[index])) {
            stats->mUnk_8c[index] = sum;
            UpdateTotalStats(stats, statId, 0);
        }
    }
}
