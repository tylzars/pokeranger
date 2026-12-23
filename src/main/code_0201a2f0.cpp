#include "main/code_0201a2f0.h"
#include "main/code_0201a0ac.h"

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
