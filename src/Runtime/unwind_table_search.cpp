#include "Runtime/unwind_table_search.h"

#pragma thumb off
#pragma optimize_for_size off

// Binary search for the entry that covers address, ignoring bit 0 of its size; NULL when none does.
UnwindEntry *SearchUnwindTable(UnwindEntry *table, s32 count, u32 address) {
    s32 low;
    s32 high;
    s32 mid;
    UnwindEntry *entry;

    high = count - 1;
    low = 0;
    while (low <= high) {
        mid = (low + high) >> 1;
        entry = &table[mid];
        if (address < entry->mFunction) {
            high = mid - 1;
        } else if (address > entry->mFunction + (entry->mSizeFlags & ~1)) {
            low = mid + 1;
        } else {
            return entry;
        }
    }
    return NULL;
}
