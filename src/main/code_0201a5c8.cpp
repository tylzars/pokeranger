#include "main/code_0201a5c8.h"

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
