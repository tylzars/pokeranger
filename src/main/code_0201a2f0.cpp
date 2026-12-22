#include "main/code_0201a2f0.h"
#include "main/code_0201a0ac.h"

void func_0201a2f0(Unk0201a5c8 *stats, u32 statId, u32 entry, u32 value) {
    u32 index;
    u32 type;
    u32 mode;
    u32 *slot;
    u32 current;

    index = statId & STAT_INDEX_MASK;
    type = statId & STAT_TYPE_MASK;
    mode = statId & STAT_KEEP_MASK;
    if (type == 0x20000000) {
        slot = &(&stats->mUnk_ac[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == 0x30000000) {
        slot = &(&stats->mUnk_f8[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    } else if (type == 0x40000000) {
        slot = &(&stats->mUnk_450[entry])[index];
        current = *slot;
        value = value + current;
        if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
            *slot = value;
            UpdateTotalStats(stats, statId, entry);
        }
    }
}
