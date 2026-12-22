#include "main/code_020da6b4.h"

#pragma thumb off
#pragma optimize_for_size off

Unk020da588 *SearchUnwindTable(Unk020da588 *table, s32 count, u32 address) {
    s32 low;
    s32 high;
    s32 mid;
    Unk020da588 *entry;

    high = count - 1;
    low = 0;
    while (low <= high) {
        mid = (low + high) >> 1;
        entry = &table[mid];
        if (address < entry->mUnk_00) {
            high = mid - 1;
        } else if (address > entry->mUnk_00 + (entry->mUnk_04 & ~1)) {
            low = mid + 1;
        } else {
            return entry;
        }
    }
    return NULL;
}
