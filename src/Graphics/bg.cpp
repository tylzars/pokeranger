#include "Graphics/bg_list.h"
#include "Graphics/bg.h"
#include "Memory/region_alloc.h"
#include "Memory/range_allocator.h"
#include "Memory/region_allocator_global.h"
#include "Memory/range_allocator_global.h"
#include "Memory/region_allocator.h"
#include "Character/character_mgr.h"
#include "Memory/block_heap.h"
#include "Graphics/bg_screen_offset.h"
#include "Graphics/bg_queue_screen_rect.h"
#include "Runtime/memory_clear.h"
#include "Memory/region_block_offset.h"
#include "Graphics/bg_screen_rows.h"
#include "Graphics/bg_queue_screen_map.h"
#include "Menu/menu_screens.h"
#include "Graphics/call_queue.h"
#include "Graphics/bg_queue_palette.h"
#include "Graphics/bg_queue_desc_palette.h"
#include "Graphics/bg_queue_chars.h"
#include "Graphics/bg_queue_desc_chars.h"
#include "Graphics/bg_queue_desc.h"
#include "Graphics/bg_queue_desc_screen_map.h"
#include "Graphics/bg_setup_chars.h"
#include "Memory/region_alloc_main_sub.h"
#include "Graphics/bg_setup_palette.h"
#include "Graphics/bg_setup_screen_map.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Graphics/bg_setup.h"
#include "Graphics/bg_sizes_set.h"
#include "Graphics/bg_external_screen_map.h"
#include "Graphics/bg_chars_block.h"
#include "Graphics/bg_palette_block.h"
#include "Graphics/bg_queue_wrappers.h"
#include "Graphics/bg_init.h"
#include "registers.h"

#pragma thumb off

Bg **GetBgListHead(Bg *background) {
    return &gBgMgr->mBgListHead;
}

void AddBgToList(Bg *background, Bg **head) {
    if (*head != NULL) {
        (*head)->mPrev = background;
        background->mNext = *head;
    } else {
        background->mNext = NULL;
    }
    background->mPrev = NULL;
    *head = background;
}

Bg::Bg(u16 flags) {
    mDesc = NULL;
    mCharsBlock = NULL;
    mPaletteBlock = NULL;
    mScreenMap = NULL;
    mFlags = flags;
    mScreenEntryCount = 0;
    mCharsSize = 0;
    mPaletteSize = 0;
    AddBgToList(this, GetBgListHead(this));
}

Bg::~Bg() {
    if ((mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0 && mScreenMap != NULL) {
        FreeBlock(mScreenMap);
    }
    if (mPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mPaletteBlock);
    }
    if (mCharsBlock != NULL) {
        FreeMainRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
    }
    if (mNext != NULL) {
        mNext->mPrev = mPrev;
    }
    if (mPrev != NULL) {
        mPrev->mNext = mNext;
    } else {
        *GetBgListHead(this) = mNext;
    }
}

u32 GetBgScreenOffset(Bg *background, u32 bgNumber, u32 tileX, u32 tileY) {
    u32 offset = (tileY << 6) + (tileX << 1);
    if (tileY >= 32) {
        offset += 0x800;
    }
    if (tileX >= 32) {
        offset += 0x7c0;
    }
    return offset;
}

static inline u16 MakeScreenEntry(u16 entry, u32 paletteSlot, u32 tileNumber) {
    return entry + (paletteSlot << 12) + tileNumber;
}

static inline u32 AddScreenOffset(u32 offset, u32 blockOffset) {
    return offset + blockOffset;
}
// Clips a block of screen entries at tile x, y to the screen and queues its visible rows.

void QueueBgScreenRect(Bg *background, u32 bgNumber, s32 tileX, s32 tileY, u16 *entries, s32 width, s32 height) {
    u16 bgWidth = gBgMgr->mBgSizes[bgNumber].mWidth;
    u16 bgHeight = gBgMgr->mBgSizes[bgNumber].mHeight;
    s32 blockOffset = gBgMgr->mBgSizes[bgNumber].mNextBlockOffset;
    u32 rowSpans[4];
    u32 colSpans[4];
    s32 k;
    u32 rowCount;
    u32 i;
    u32 screenOffset;
    u32 j;
    u32 endTile;
    u32 paletteOffset;
    s32 byteCounts[2];
    u16 *rowMap;
    if (tileX > bgWidth) {
        return;
    }
    if (tileX + width < 0) {
        return;
    }
    if (tileY > bgHeight) {
        return;
    }
    if (tileY + height < 0) {
        return;
    }
    // Split the rectangle into the parts falling in each 32-tile screen block, and the parts off the map.
    k = 0;
    __clear(rowSpans, 16);
    __clear(colSpans, 16);
    if (tileX < 0) {
        colSpans[0] = -tileX;
        if ((width - colSpans[0]) <= 32) {
            colSpans[1] = width - colSpans[0];
        } else {
            colSpans[1] = 32;
            colSpans[2] = width - (colSpans[0] + 32);
        }
    } else if (tileX <= 32) {
        endTile = tileX;
        endTile += width;
        if (endTile <= 32) {
            colSpans[1] = width;
        } else {
            colSpans[1] = 32 - tileX;
            if (endTile - 32 <= 32) {
                colSpans[2] = endTile - 32;
            } else {
                colSpans[2] = 32;
                colSpans[3] = endTile - 64;
            }
        }
    } else {
        endTile = tileX;
        endTile += width;
        if (endTile <= 64) {
            colSpans[2] = width;
        } else {
            colSpans[2] = 64 - tileX;
            colSpans[3] = endTile - 64;
        }
    }
    if (tileY < 0) {
        rowSpans[0] = -tileY;
        if ((height - rowSpans[0]) <= 32) {
            rowSpans[1] = height - rowSpans[0];
        } else {
            rowSpans[1] = 32;
            rowSpans[2] = height - (rowSpans[0] + 32);
        }
    } else if (tileY <= 32) {
        endTile = tileY;
        endTile += height;
        if (endTile <= 32) {
            rowSpans[1] = height;
        } else {
            rowSpans[1] = 32 - tileY;
            if (endTile - 32 <= 32) {
                rowSpans[2] = endTile - 32;
            } else {
                rowSpans[2] = 32;
                rowSpans[3] = endTile - 64;
            }
        }
    } else {
        endTile = tileY;
        endTile += height;
        if (endTile <= 64) {
            rowSpans[2] = height;
        } else {
            rowSpans[2] = 64 - tileY;
            rowSpans[3] = endTile - 64;
        }
    }
    if (bgHeight != 64) {
        rowCount = rowSpans[0] + rowSpans[1];
    } else {
        rowCount = rowSpans[0] + rowSpans[1] + rowSpans[2];
    }
    for (i = 0; i < rowCount; i++) {
        screenOffset = GetBgScreenOffset(background, bgNumber, tileX + colSpans[0], tileY + i);
        if (bgWidth == 64) {
            rowMap = GetBgWideScreenRow(background, i);
        } else {
            rowMap = GetBgScreenRow(background, i);
        }
        // Each entry gets the background's palette and tile base.
        for (j = 0; j < width; j++) {
            paletteOffset = (*background->mPaletteBlock)->mStart;
            rowMap[j] = MakeScreenEntry(entries[k], paletteOffset >> 5, GetBlockOffset(background->mCharsBlock) >> 5);
            k++;
        }
        // Rows above the map are consumed but not uploaded.
        if (i >= rowSpans[0]) {
            __clear(byteCounts, 8);
            if (colSpans[1] != 0) {
                byteCounts[0] = colSpans[1] * 2;
                QueueBgScreenMap(background, bgNumber, rowMap + colSpans[0], screenOffset, byteCounts[0]);
                if (bgWidth == 64) {
                    if (colSpans[2] != 0) {
                        byteCounts[1] = colSpans[2] * 2;
                        QueueBgScreenMap(
                            background, bgNumber, rowMap + (colSpans[0] + colSpans[1]),
                            AddScreenOffset(
                                GetBgScreenOffset(background, bgNumber, tileX + colSpans[0] + colSpans[1], tileY + i),
                                blockOffset),
                            byteCounts[1]);
                    }
                }
            } else if (colSpans[2] != 0) {
                byteCounts[0] = colSpans[2] * 2;
                QueueBgScreenMap(background, bgNumber, rowMap, screenOffset, byteCounts[0]);
            }
        }
    }
}

void QueueBgScreenMap(Bg *background, u32 bgNumber, void *src, s32 dest, u32 size) {
    DC_FlushRange(src, size);
    if (background->mFlags & BG_FLAG_SUB_SCREEN) {
        bgNumber += BG_SUB_BASE;
    }
    switch (bgNumber) {
        case 0:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG0_SCREEN_MAP, src, dest, size);
            break;
        case 1:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG1_SCREEN_MAP, src, dest, size);
            break;
        case 2:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP, src, dest, size);
            break;
        case 3:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP, src, dest, size);
            break;
        case 4:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG0_SCREEN_MAP, src, dest, size);
            break;
        case 5:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG1_SCREEN_MAP, src, dest, size);
            break;
        case 6:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG2_SCREEN_MAP, src, dest, size);
            break;
        case 7:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG3_SCREEN_MAP, src, dest, size);
            break;
    }
}

void QueueBgPalette(Bg *background, u32 bgNumber, void *src, u32 size) {
    DC_FlushRange(src, size);
    if ((background->mFlags & BG_FLAG_SUB_SCREEN) || bgNumber >= BG_SUB_BASE) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, src, (*background->mPaletteBlock)->mStart,
                                       size);
    } else {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, src, (*background->mPaletteBlock)->mStart,
                                       size);
    }
}

void QueueBgDescPalette(Bg *background, u32 bgNumber) {
    BgData *palette = background->mDesc->mPalette;
    QueueBgPalette(background, bgNumber, palette->mData, palette->mSize);
}

// Queues a copy of tile data into the character memory of a background on either screen.
void QueueBgChars(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset) {
    s32 dest;

    DC_FlushRange(src, size);
    if (background->mFlags & BG_FLAG_SUB_SCREEN) {
        bgNumber += BG_SUB_BASE;
    }
    switch (bgNumber) {
        case 0:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG0_CHARS, src, dest, size);
            break;
        case 1:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG1_CHARS, src, dest, size);
            break;
        case 2:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS, src, dest, size);
            break;
        case 3:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS, src, dest, size);
            break;
        case 4:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG0_CHARS, src, dest, size);
            break;
        case 5:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG1_CHARS, src, dest, size);
            break;
        case 6:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG2_CHARS, src, dest, size);
            break;
        case 7:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG3_CHARS, src, dest, size);
            break;
    }
}

void QueueBgDescChars(Bg *background, u32 bgNumber) {
    BgData *chars = background->mDesc->mChars;
    QueueBgChars(background, bgNumber, chars->mData, chars->mSize, 0);
}

void QueueBgDesc(Bg *background, u32 bgNumber, s32 tileX, s32 tileY) {
    QueueBgDescScreenMap(background, bgNumber, tileX, tileY);
    QueueBgDescChars(background, bgNumber);
    QueueBgDescPalette(background, bgNumber);
}

u16 *GetBgScreenRow(Bg *background, s32 row) {
    return background->mScreenMap + (row << 5);
}

u16 *GetBgWideScreenRow(Bg *background, s32 row) {
    return background->mScreenMap + (row << 6);
}

void SetupBgChars(Bg *background, u32 bgNumber) {
    u16 flags = background->mFlags;
    if ((flags & BG_FLAG_NO_CHARS_ALLOC) == 0) {
        u16 storedSize = background->mCharsSize;
        u16 size = storedSize != 0 ? storedSize : background->mDesc->mChars->mSize;
        if (background->mDesc != NULL && (flags & BG_FLAG_CHARS_SIZE_SET) == 0 && background->mCharsBlock != NULL &&
            storedSize != size) {
            FreeMainRegionBlock(gRegionAllocator, &background->mCharsBlock->mNode);
            background->mCharsBlock = NULL;
        }
        if (background->mCharsBlock == NULL) {
            if ((background->mFlags & BG_FLAG_SUB_SCREEN) != 0) {
                background->mCharsBlock = AllocInSubRegion(gRegionAllocator, bgNumber, size, 0x20);
            } else if (bgNumber >= BG_SUB_BASE) {
                background->mCharsBlock = AllocInSubRegion(gRegionAllocator, bgNumber - BG_SUB_BASE, size, 0x20);
            } else {
                background->mCharsBlock = AllocInMainRegion(gRegionAllocator, bgNumber, size, 0x20);
            }
        }
        background->mCharsSize = size;
    }
}

void SetupBgPalette(Bg *background) {
    u16 flags = background->mFlags;
    if ((flags & BG_FLAG_NO_PALETTE_ALLOC) == 0) {
        u16 setSize = background->mPaletteSize;
        u16 size;
        if (setSize != 0) {
            size = setSize;
        } else {
            size = background->mDesc->mPalette->mSize;
        }
        if ((flags & BG_FLAG_PALETTE_SIZE_SET) == 0 && background->mPaletteBlock != NULL && setSize != size) {
            FreeRangeBlock(gRangeAllocator, background->mPaletteBlock);
            background->mPaletteBlock = NULL;
        }
        if (background->mPaletteBlock == NULL) {
            if ((background->mFlags & BG_FLAG_SUB_SCREEN) != 0 || background->mBgNumber >= BG_SUB_BASE) {
                background->mPaletteBlock = AllocInRange(gRangeAllocator, size, FALSE);
            } else {
                background->mPaletteBlock = AllocInRange(gRangeAllocator, size, TRUE);
            }
        }
        background->mPaletteSize = size;
    }
}

void SetupBgScreenMap(Bg *background) {
    u32 count;
    u32 setCount;
    BgScreenData *screen;

    if ((background->mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0) {
        setCount = background->mScreenEntryCount;
        if (setCount != 0) {
            count = setCount;
        } else {
            screen = background->mDesc->mScreenMap;
            count = screen->mWidth * screen->mHeight;
        }
        if ((background->mFlags & BG_FLAG_ENTRY_COUNT_SET) == 0 && background->mScreenMap != NULL &&
            setCount != count) {
            FreeBlock(background->mScreenMap);
            background->mScreenMap = NULL;
        }
        if (background->mScreenMap == NULL) {
            background->mScreenMap = (u16 *) AllocBlock(count * 2);
        }
        background->mScreenEntryCount = count;
    }
}

// Stores a description, sets up the blocks again and queues it, the screen at tile x, y.
void SetupBg(Bg *background, BgDesc *desc, u32 bgNumber, s32 tileX, s32 tileY) {
    background->mDesc = desc;
    background->mBgNumber = bgNumber;
    SetupBgChars(background, bgNumber);
    SetupBgPalette(background);
    SetupBgScreenMap(background);
    QueueBgDesc(background, bgNumber, tileX, tileY);
}

void SetBgScreenEntryCount(Bg *background, u32 entryCount) {
    background->mFlags |= BG_FLAG_ENTRY_COUNT_SET;
    background->mScreenEntryCount = entryCount;
}

void SetBgCharsSize(Bg *background, u16 size) {
    background->mFlags |= BG_FLAG_CHARS_SIZE_SET;
    background->mCharsSize = size;
}

void SetBgPaletteSize(Bg *background, u16 size) {
    background->mFlags |= BG_FLAG_PALETTE_SIZE_SET;
    background->mPaletteSize = size;
}

void SetBgScreenMap(Bg *background, void *screenMap) {
    if (background->mScreenMap != NULL && (background->mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0) {
        FreeBlock(background->mScreenMap);
    }
    background->mFlags |= BG_FLAG_EXTERNAL_SCREEN_MAP;
    background->mScreenMap = (u16 *) screenMap;
}

RegionBlock *GetBgCharsBlock(Bg *background) {
    return background->mCharsBlock;
}

HeapBlock **GetBgPaletteBlock(Bg *background) {
    return background->mPaletteBlock;
}

void QueueBgDescScreenMap(Bg *background, u32 bgNumber, s32 tileX, s32 tileY) {
    BgScreenData *screen = background->mDesc->mScreenMap;
    QueueBgScreenRect(background, bgNumber, tileX, tileY, screen->mEntries, screen->mWidth, screen->mHeight);
}

void QueueBgPaletteWrapper(Bg *background, u32 bgNumber, void *src, u32 size) {
    QueueBgPalette(background, bgNumber, src, size);
}

void QueueBgCharsWrapper(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset) {
    QueueBgChars(background, bgNumber, src, size, offset);
}

// Sets the sizes and BG number, then sets up the chars, palette and screen map blocks.
void InitBg(Bg *background, u32 bgNumber, u16 charsSize, u16 paletteSize, u32 screenEntries) {
    SetBgCharsSize(background, charsSize);
    SetBgPaletteSize(background, paletteSize);
    SetBgScreenEntryCount(background, screenEntries);
    background->mBgNumber = bgNumber;
    SetupBgChars(background, bgNumber);
    SetupBgPalette(background);
    SetupBgScreenMap(background);
}

BgMgr *gBgMgr;

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}


BgMgrBase::BgMgrBase() {
    mBgListHead = NULL;
}

BgMgr::BgMgr() {
    gBgMgr = this;
    RefreshBgSizes();
}

static inline BgCntWord MakeBgCntWord(u16 value) {
    BgCntWord word;
    word.mRaw = value;
    return word;
}

// Each lookup turns a layer's size code into its width, height and next block offset.
void LookupBg32To64Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 64;
            size->mHeight = 32;
            size->mNextBlockOffset = 1984;
            break;
        case 2:
            size->mWidth = 32;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 1984;
            break;
    }
}

void LookupBg16To128Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 128;
            size->mHeight = 128;
            size->mNextBlockOffset = 0;
            break;
    }
}

void BgMgrLookupBg16To128Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 128;
            size->mHeight = 128;
            size->mNextBlockOffset = 0;
            break;
    }
}

void LookupBg16To64Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
    }
}

void BgMgr::RefreshMainBg01Sizes() {
    BgCntWord bg0Cnt;
    volatile BgCntWord bg0Read;
    BgCntWord bg1Read;
    BgCntWord bg1Cnt;
    bg0Read.mRaw = reg_G2_BG0CNT;
    bg0Read.mSignedRaw;
    bg0Cnt.mRaw = bg0Read.mRaw;
    LookupBg32To64Size(bg0Cnt.mFields.mScreenSize, &mBgSizes[0]);
    bg1Read.mRaw = reg_G2_BG1CNT;
    ((volatile BgCntWord &) bg1Read).mSignedRaw;
    bg1Cnt = bg1Read;
    LookupBg32To64Size(bg1Cnt.mFields.mScreenSize, &mBgSizes[1]);
}

void BgMgr::RefreshMainBg2Size() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3Size() {
    BgCntWord cnt = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SquareSize() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3SquareSize() {
    BgCntWord cnt = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    volatile BgCntWord squareRead;
    volatile BgCntWord otherRead;
    if ((reg_G2_BG2CNT & 0x84) == 0) {
        squareRead.mRaw = reg_G2_BG2CNT;
        squareRead.mSignedRaw;
        squareCnt.mRaw = squareRead.mRaw;
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[2]);
    } else {
        otherRead.mRaw = reg_G2_BG2CNT;
        otherRead.mSignedRaw;
        otherCnt.mRaw = otherRead.mRaw;
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[2]);
    }
}

void BgMgr::RefreshMainBg3SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    if ((reg_G2_BG3CNT & 0x84) == 0) {
        squareCnt = MakeBgCntWord(reg_G2_BG3CNT);
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[3]);
    } else {
        otherCnt = MakeBgCntWord(reg_G2_BG3CNT);
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[3]);
    }
}

void BgMgr::RefreshSubBg01Sizes() {
    BgCntWord bg0Cnt;
    volatile BgCntWord bg0Read;
    BgCntWord bg1Read;
    BgCntWord bg1Cnt;
    bg0Read.mRaw = reg_G2S_DB_BG0CNT;
    bg0Cnt.mRaw = bg0Read.mRaw;
    LookupBg32To64Size(bg0Cnt.mFields.mScreenSize, &mBgSizes[4]);
    bg1Read.mRaw = reg_G2S_DB_BG1CNT;
    ((volatile BgCntWord &) bg1Read).mSignedRaw;
    bg1Cnt = bg1Read;
    LookupBg32To64Size(bg1Cnt.mFields.mScreenSize, &mBgSizes[5]);
}

void BgMgr::RefreshSubBg2Size() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2S_DB_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3Size() {
    BgCntWord cnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SquareSize() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2S_DB_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3SquareSize() {
    BgCntWord cnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    volatile BgCntWord squareRead;
    volatile BgCntWord otherRead;
    if ((reg_G2S_DB_BG2CNT & 0x84) == 0) {
        squareRead.mRaw = reg_G2S_DB_BG2CNT;
        squareRead.mSignedRaw;
        squareCnt.mRaw = squareRead.mRaw;
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[6]);
    } else {
        otherRead.mRaw = reg_G2S_DB_BG2CNT;
        otherRead.mSignedRaw;
        otherCnt.mRaw = otherRead.mRaw;
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[6]);
    }
}

void BgMgr::RefreshSubBg3SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    if ((reg_G2S_DB_BG3CNT & 0x84) == 0) {
        squareCnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[7]);
    } else {
        otherCnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[7]);
    }
}

// Rereads both display controls and works out each background's size.
void BgMgr::RefreshBgSizes() {
    u32 mainValue = reg_GX_DISPCNT;
    volatile u32 mainRead = mainValue;
    mainRead;
    mMainDispCnt.mRaw = mainValue;
    u32 subValue = reg_GXS_DB_DISPCNT;
    volatile u32 subRead = subValue;
    subRead;
    mSubDispCnt.mRaw = subValue;
    // The BG mode decides what kind of layers two and three are.
    switch (mMainDispCnt.mFields.mBgMode) {
        case 0:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3Size();
            break;
        case 1:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3SquareSize();
            break;
        case 2:
            RefreshMainBg01Sizes();
            RefreshMainBg2SquareSize();
            RefreshMainBg3SquareSize();
            break;
        case 3:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3SizeByCnt();
            break;
        case 4:
            RefreshMainBg01Sizes();
            RefreshMainBg2SquareSize();
            RefreshMainBg3SizeByCnt();
            break;
        case 5:
            RefreshMainBg01Sizes();
            RefreshMainBg2SizeByCnt();
            RefreshMainBg3SizeByCnt();
            break;
    }
    switch (mSubDispCnt.mFields.mBgMode) {
        case 0:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3Size();
            break;
        case 1:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3SquareSize();
            break;
        case 2:
            RefreshSubBg01Sizes();
            RefreshSubBg2SquareSize();
            RefreshSubBg3SquareSize();
            break;
        case 3:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3SizeByCnt();
            break;
        case 4:
            RefreshSubBg01Sizes();
            RefreshSubBg2SquareSize();
            RefreshSubBg3SizeByCnt();
            break;
        case 5:
            RefreshSubBg01Sizes();
            RefreshSubBg2SizeByCnt();
            RefreshSubBg3SizeByCnt();
            break;
    }
}

void Bg::func_v3() {}

void Bg::func_v2() {}
