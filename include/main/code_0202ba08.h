#pragma once

#include "types.h"
#include "main/code_0201cf50.h"
#include "main/code_0201c9c4.h"
#include "main/code_0202c330.h"

struct BgData {
    /* 0x00 */ void *mData;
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
