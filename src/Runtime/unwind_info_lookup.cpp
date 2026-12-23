#include "Runtime/unwind_info_lookup.h"
#include "Runtime/unwind_frame_tables.h"
#include "Runtime/packed_read_and_swi_stream.h"
#include "Runtime/unwind_table_search.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

// Looks up the table entry and the action list that cover a code address, for unwinding.
void LookupUnwindInfo(u32 address, UnwindInfo *info) {
    UnwindEntry *entry;
    u32 offset;
    u32 position;
    u32 gap;
    u32 length;
    u32 actions;
    u8 *cursor;

    info->mFrameHeader = NULL;
    info->mAction = NULL;
    if (__FindExceptionTable(info, address) == 0) {
        return;
    }
    entry = SearchUnwindTable(info->mTableStart, info->mTableEnd - info->mTableStart, address);
    if (entry == NULL) {
        return;
    }
    if ((entry->mSizeFlags & 1) != 0) {
        info->mFrameHeader = (u8 *) entry + 8;
    } else {
        info->mFrameHeader = (u8 *) entry->mData;
    }
    info->mFunction = entry->mFunction;
    offset = address - entry->mFunction;
    cursor = SkipFrameHeader(info->mFrameHeader);
    position = 0;
    // The ranges are stored as gaps and lengths; an address inside a gap has no actions.
    for (;;) {
        cursor = ReadPackedUnsigned(cursor, &gap);
        if (gap == 0) {
            return;
        }
        cursor = ReadPackedUnsigned(cursor, &length);
        cursor = ReadPackedUnsigned(cursor, &actions);
        if (offset < position + gap) {
            return;
        }
        position += gap;
        position += length;
        if (offset <= position) {
            break;
        }
    }
    info->mAction = info->mFrameHeader + actions;
}
