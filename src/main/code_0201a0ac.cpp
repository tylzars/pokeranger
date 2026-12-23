#include "main/code_0201a0ac.h"
#include "main/code_0201a564.h"
#include "main/code_0201a2bc.h"

// Only two stats act: one's entries are summed into another stat, the other is copied to mPlayFrames.
void UpdateTotalStats(PlayStats *stats, u32 statId, u32 entry) {
    u32 total;
    u32 highest;
    u32 value;
    s32 i;

    if (statId == 0x21000000) {
        highest = 0;
        total = highest;
        i = highest;
        for (i = 0; i < 19; i++) {
            value = GetStatEntry(stats, 0x21000000, i);
            total += value;
            if (highest < value) {
                highest = value;
            }
        }
        SetStat(stats, 0x1100000a, total);
    } else if (statId == 0x13000000) {
        stats->mPlayFrames = GetStat64(stats, 0x13000000);
    }
}
