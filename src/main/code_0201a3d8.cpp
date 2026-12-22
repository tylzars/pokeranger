#include "main/code_0201a3d8.h"
#include "main/code_0201a0ac.h"

void func_0201a3d8(Unk0201a5c8 *stats, u32 statId, u32 value) {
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
    slot = &stats->mUnk_08[index];
    current = *slot;
    value = value + current;
    if (mode == 0 || (mode == STAT_KEEP_MAX && current < value) || (mode == STAT_KEEP_MIN && current > value)) {
        *slot = value;
        UpdateTotalStats(stats, statId, 0);
    }
}
