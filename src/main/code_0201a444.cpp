#include "main/code_0201a444.h"
#include "main/code_0201a0ac.h"

void SetStatEntry(PlayStats *stats, u32 statId, u32 entry, u32 value) {
    u32 index;
    u32 type;
    u32 mode;

    index = statId & STAT_INDEX_MASK;
    type = statId & STAT_TYPE_MASK;
    mode = statId & STAT_KEEP_MASK;
    if (type == STAT_TYPE_2) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mUnk_ac[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mUnk_ac[entry])[index] > value)) {
            (&stats->mUnk_ac[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_ZUKAN) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mZukanStats[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mZukanStats[entry])[index] > value)) {
            (&stats->mZukanStats[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == STAT_TYPE_4) {
        if (mode == 0 || (mode == STAT_KEEP_MAX && (&stats->mUnk_450[entry])[index] < value) ||
            (mode == STAT_KEEP_MIN && (&stats->mUnk_450[entry])[index] > value)) {
            (&stats->mUnk_450[entry])[index] = value;
            UpdateTotalStats(stats, statId, entry);
        }
    }
}
