#pragma once

#include "types.h"
#include "Memory/region_block_offset.h"
#include "Memory/region_alloc.h"
#include "Graphics/bg_list.h"

struct BgData {
    /* 0x00 */ u8 *mData;
    /* 0x04 */ u16 mSize;
};

struct BgScreenData {
    /* 0x00 */ u16 *mEntries;
    /* 0x04 */ u16 mHeight;
    /* 0x06 */ u16 mWidth;
};

struct BgDesc {
    /* 0x00 */ BgScreenData *mScreenMap;
    /* 0x04 */ BgData *mChars;
    /* 0x08 */ BgData *mPalette;
};

void QueueBgChars(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset);
