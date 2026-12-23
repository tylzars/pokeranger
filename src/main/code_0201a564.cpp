#include "main/code_0201a564.h"
#include "main/code_0201a0ac.h"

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
