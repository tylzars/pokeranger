#pragma once

#include "types.h"

#define BG_FLAG_SUB_SCREEN 2
#define BG_FLAG_ENTRY_COUNT_SET 0x20
#define BG_FLAG_CHARS_SIZE_SET 0x40
#define BG_FLAG_PALETTE_SIZE_SET 0x80
// the screen map belongs to the caller and is never freed here
#define BG_FLAG_EXTERNAL_SCREEN_MAP 0x200
#define BG_FLAG_NO_CHARS_ALLOC 0x400
#define BG_FLAG_NO_PALETTE_ALLOC 0x800
// BG numbers from this one on are on the sub screen
#define BG_SUB_BASE 4
struct Unk020b5214B;
struct Unk0201c9c4B;
struct BgDesc;

struct Bg {
    Bg(u16 b);
    virtual ~Bg();
    virtual void func_v2();
    virtual void func_v3();

    /* 0x04 */ BgDesc *mDesc;
    /* 0x08 */ Unk0201c9c4B *mCharsBlock;
    /* 0x0c */ Unk020b5214B **mPaletteBlock;
    /* 0x10 */ void *mScreenMap;
    /* 0x14 */ u16 mFlags;
    /* 0x16 */ u16 mBgNumber;
    /* 0x18 */ u16 mScreenEntryCount;
    /* 0x1a */ u16 mCharsSize;
    /* 0x1c */ u16 mPaletteSize;
    /* 0x1e */ u8 pad_1e[2];
    /* 0x20 */ Bg *mNext;
    /* 0x24 */ Bg *mPrev;
};

void AddBgToList(Bg *background, Bg **head);
Bg **GetBgListHead(Bg *background);
