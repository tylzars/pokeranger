#pragma once

#include "types.h"
#include "main/code_02000b88_a.h"
#include "main/code_020e89dc.h"
#include "main/code_020e3ec4.h"

inline s32 LookupFlashPaletteNumber(s32 flashIndex) {
    static const u8 gFlashPaletteNumbers[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    return gFlashPaletteNumbers[flashIndex];
}

static const s32 data_02000b88_c[3] = {0};
