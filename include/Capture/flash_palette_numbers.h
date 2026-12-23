#pragma once

#include "types.h"
#include "Mode/unread_value_table.h"
#include "Message/menu_font_load.h"
#include "Capture/anchor_stems.h"

inline s32 LookupFlashPaletteNumber(s32 flashIndex) {
    static const u8 gFlashPaletteNumbers[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    return gFlashPaletteNumbers[flashIndex];
}

static const s32 gUnreadThreeZeros[3] = {0};
