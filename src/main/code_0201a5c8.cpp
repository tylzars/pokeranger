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
    if (type == 0x20000000) {
        return (&stats->mUnk_ac[entry])[index];
    }
    if (type == 0x30000000) {
        return (&stats->mZukanStats[entry])[index];
    }
    if (type == 0x40000000) {
        return (&stats->mUnk_450[entry])[index];
    }
    return 0;
}
