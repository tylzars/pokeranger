#pragma once

#include "types.h"
#include "Memory/region_allocator.h"

struct Bg;

struct BgCntBits {
    /* 00 */ u16 : 14;
    /* 00 */ u16 mScreenSize : 2;
};

union BgCntWord {
    /* 00 */ u16 mRaw;
    /* 00 */ BgCntBits mFields;
    /* 00 */ s16 mSignedRaw;
};

typedef struct BgMapSize {
    /* 00 */ u16 mWidth;
    /* 02 */ u16 mHeight;
    /* 04 */ s32 mNextBlockOffset;
} BgMapSize;

void LookupBg16To64Size(u32 sizeCode, BgMapSize *size);
void BgMgrLookupBg16To128Size(u32 sizeCode, BgMapSize *size);
void LookupBg16To128Size(u32 sizeCode, BgMapSize *size);
void LookupBg32To64Size(u32 sizeCode, BgMapSize *size);

class BgMgrBase {
public:
    BgMgrBase();
    virtual ~BgMgrBase();

    /* 04 */ Bg *mBgListHead;
};

struct DispCntBits {
    /* 00 */ u32 mBgMode : 3;
    /* 00 */ u32 : 29;
};

union DispCntWord {
    /* 00 */ u32 mRaw;
    /* 00 */ DispCntBits mFields;
};

class BgMgr : public BgMgrBase {
public:
    BgMgr();
    virtual ~BgMgr();
    void RefreshBgSizes();
    void RefreshSubBg3SizeByCnt();
    void RefreshSubBg2SizeByCnt();
    void RefreshSubBg3SquareSize();
    void RefreshSubBg2SquareSize();
    void RefreshSubBg3Size();
    void RefreshSubBg2Size();
    void RefreshSubBg01Sizes();
    void RefreshMainBg3SizeByCnt();
    void RefreshMainBg2SizeByCnt();
    void RefreshMainBg3SquareSize();
    void RefreshMainBg2SquareSize();
    void RefreshMainBg3Size();
    void RefreshMainBg2Size();
    void RefreshMainBg01Sizes();

    /* 08 */ BgMapSize mBgSizes[8];
    /* 48 */ DispCntWord mMainDispCnt;
    /* 4c */ DispCntWord mSubDispCnt;
};

extern BgMgr *gBgMgr;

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
struct HeapBlock;
struct RegionBlock;
struct BgDesc;

struct Bg {
    Bg(u16 flags);
    virtual ~Bg();
    virtual void func_v2();
    virtual void func_v3();

    /* 0x04 */ BgDesc *mDesc;
    /* 0x08 */ RegionBlock *mCharsBlock;
    /* 0x0c */ HeapBlock **mPaletteBlock;
    /* 0x10 */ u16 *mScreenMap;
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

RegionBlock *GetBgCharsBlock(Bg *background);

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

void SetBgScreenMap(Bg *background, void *screenMap);

void InitBg(Bg *background, u32 bgNumber, u16 charsSize, u16 paletteSize, u32 screenEntries);

HeapBlock **GetBgPaletteBlock(Bg *background);

void QueueBgDesc(Bg *background, u32 bgNumber, s32 tileX, s32 tileY);

void QueueBgDescChars(Bg *background, u32 bgNumber);

void QueueBgDescPalette(Bg *background, u32 bgNumber);

void QueueBgDescScreenMap(Bg *background, u32 bgNumber, s32 tileX, s32 tileY);

void QueueBgPalette(Bg *background, u32 bgNumber, void *src, u32 size);

void QueueBgScreenMap(Bg *background, u32 bgNumber, void *src, s32 dest, u32 size);

void QueueBgScreenRect(Bg *background, u32 bgNumber, s32 tileX, s32 tileY, u16 *entries, s32 width, s32 height);

void QueueBgCharsWrapper(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset);
void QueueBgPaletteWrapper(Bg *background, u32 bgNumber, void *src, u32 size);

u32 GetBgScreenOffset(Bg *background, u32 bgNumber, u32 tileX, u32 tileY);

u16 *GetBgWideScreenRow(Bg *background, s32 row);
u16 *GetBgScreenRow(Bg *background, s32 row);

void SetupBg(Bg *background, BgDesc *desc, u32 bgNumber, s32 tileX, s32 tileY);

void SetupBgChars(Bg *background, u32 bgNumber);

void SetupBgPalette(Bg *background);

void SetupBgScreenMap(Bg *background);

void SetBgPaletteSize(Bg *background, u16 size);
void SetBgCharsSize(Bg *background, u16 size);
void SetBgScreenEntryCount(Bg *background, u32 entryCount);
