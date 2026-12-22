#include "main/code_0201a564.h"
#include "main/code_0201a0ac.h"

void func_0201a564(Unk0201a5c8 *stats, u32 statId, u32 value) {
    u32 index = statId & STAT_INDEX_MASK;
    u32 mode = statId & STAT_KEEP_MASK;
    u32 type = statId & STAT_TYPE_MASK;
    if (type == STAT_TYPE_VALUE) {
        if (mode != 0) {
            if (mode != STAT_KEEP_MAX || stats->mUnk_08[index] >= value) {
                if (mode != STAT_KEEP_MIN || stats->mUnk_08[index] <= value) {
                    return;
                }
            }
        }
        stats->mUnk_08[index] = value;
        UpdateTotalStats(stats, statId, 0);
    }
}
