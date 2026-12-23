#include "main/code_0201a2bc.h"
#include "main/code_0201a5c8.h"

u64 GetStat64(PlayStats *stats, u32 statId) {
    u32 index = statId & STAT_INDEX_MASK;
    if ((statId & STAT_TYPE_MASK) == STAT_TYPE_VALUE) {
        return stats->mValues64[index];
    }
    return 0;
}
