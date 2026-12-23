#include "main/code_020da5a4.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da6b4.h"

#pragma thumb off
#pragma optimize_for_size off

// Looks up the table entry and the action list that cover a code address, for unwinding.
void LookupUnwindInfo(u32 address, Unk020da588B *info) {
    Unk020da588 *entry;
    u32 offset;
    u32 position;
    u32 gap;
    u32 length;
    u32 actions;
    u8 *cursor;

    info->mUnk_04 = NULL;
    info->mUnk_08 = NULL;
    if (__FindExceptionTable(info, address) == 0) {
        return;
    }
    entry = SearchUnwindTable(info->mUnk_0c, info->mUnk_10 - info->mUnk_0c, address);
    if (entry == NULL) {
        return;
    }
    if ((entry->mUnk_04 & 1) != 0) {
        info->mUnk_04 = (u8 *) entry + 8;
    } else {
        info->mUnk_04 = (u8 *) entry->mUnk_08;
    }
    info->mUnk_00 = entry->mUnk_00;
    offset = address - entry->mUnk_00;
    cursor = SkipFrameHeader(info->mUnk_04);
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
    info->mUnk_08 = info->mUnk_04 + actions;
}
