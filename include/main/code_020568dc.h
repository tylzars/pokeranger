#pragma once

#include "types.h"
#include "main/code_02047210.h"

#include "main/code_020d579c.h"

struct MapBmpData {
    /* 00 */ u16 mWidth;
    /* 02 */ u16 mHeight;
    /* 04 */ u16 mColorCount;
    /* 06 */ u16 mBlockTiles;
    /* 08 */ u8 *mChars;
    /* 0c */ const u8 *mPalette;
};
