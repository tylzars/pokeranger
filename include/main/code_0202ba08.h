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

struct Unk0202ba08 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ BgDesc *mDesc;
    /* 0x08 */ Unk0201c9c4B *mCharsBlock;
    /* 0x0c */ Unk020b5214B **mPaletteBlock;
    /* 0x10 */ void *mScreenMap;
    /* 0x14 */ u16 mFlags;
    /* 0x16 */ u16 mBgNumber;
    /* 0x18 */ u16 mScreenEntryCount;
    /* 0x1a */ u16 mCharsSize;
    /* 0x1c */ u16 mPaletteSize;
    /* 0x1e */ u8 pad_1e[0xa];
};

void QueueBgChars(Unk0202ba08 *background, u32 bgNumber, void *src, u32 size, s32 offset);
