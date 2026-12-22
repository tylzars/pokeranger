#include "main/code_0201a0ac.h"
#include "main/code_0201a564.h"
#include "main/code_0201a2bc.h"

void UpdateTotalStats(Unk0201a5c8 *stats, u32 statId, u32 entry) {
    u32 total;
    u32 highest;
    u32 value;
    s32 i;

    if (statId == 0x21000000) {
        highest = 0;
        total = highest;
        i = highest;
        for (i = 0; i < 19; i++) {
            value = func_0201a5c8(stats, 0x21000000, i);
            total += value;
            if (highest < value) {
                highest = value;
            }
        }
        func_0201a564(stats, 0x1100000a, total);
    } else if (statId == 0x13000000) {
        stats->mUnk_00 = GetStat64((Unk0201a2bc *) stats, 0x13000000);
    }
}
