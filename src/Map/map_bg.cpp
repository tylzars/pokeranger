#include "Map/map_bg.h"
#include "Map/map_bg_anim.h"
#include "Graphics/call_queue.h"
#include "Menu/menu_screens.h"
#include "processor_copy_and_fill_loops.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "Graphics/bg_plane_bit.h"
#include "Memory/region_alloc.h"
#include "Memory/new_and_block_alloc.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Graphics/bg_handle_construct.h"
#include "Memory/region_allocator.h"
#include "Memory/region_alloc_main_sub.h"
#include "Memory/region_block_offset.h"
#include "Graphics/bg_handle_set_and_activate.h"
#include "Graphics/line_scroll_mgr.h"
#include "Memory/new_and_delete.h"
#include "Mode/mode_mgr_classes.h"
#include "Memory/region_allocator_global.h"
#include "Graphics/line_scroll_mgr_calls.h"
#include "Math/hardware_divide.h"
#include "fixed_divide_and_square_root.h"
#include "registers.h"
#include "Collision/wall_moves_and_map_bg.h"

#pragma thumb off

// Advances the script by one call; returns which kind of change its last color, map or tile command made.
s32 AdvanceBgAnim(BgAnim *anim, s32 background, s32 vramOffset) {
    s32 changed = 0;
    s32 i;
    s32 j;
    if (anim->mScript == 0) {
        return 0;
    }
    anim->mRunFrames++;
    anim->mWaitTimer--;
    if (anim->mWaitTimer < 0) {
        for (i = 0; i < 100 && anim->mWaitTimer < 0; i++) {
            switch (anim->mCommand->mOpcode) {
                case BG_ANIM_WAIT:
                    anim->mWaitTimer = anim->mCommand->mAmount - 1;
                    anim->mCommand++;
                    break;

                case BG_ANIM_HOLD:
                    anim->mWaitTimer = 1;
                    break;

                case BG_ANIM_JUMP:
                    anim->mCommand += anim->mCommand->mAmount;
                    break;

                case BG_ANIM_ROTATE_UP: {
                    BgAnimCommand *command = anim->mCommand;
                    u16 *first = anim->mDest.mPalette + command->mPaletteRow * 16 + command->mFirstColor;
                    s32 span = command->mLastColor - command->mFirstColor;
                    u16 *end = first + span;
                    u16 saved = *end;
                    while (end > first) {
                        *end = end[-1];
                        end--;
                    }

                    *first = saved;
                    anim->mCommand++;
                    changed = BG_ANIM_PALETTE_CHANGED;
                    break;
                }

                case BG_ANIM_ROTATE_DOWN: {
                    BgAnimCommand *command = anim->mCommand;
                    u16 *first = anim->mDest.mPalette + command->mPaletteRow * 16 + command->mFirstColor;
                    s32 span = command->mLastColor - command->mFirstColor;
                    u16 *end = first + span;
                    u16 saved = *first;
                    while (first < end) {
                        *first = first[1];
                        first++;
                    }

                    *end = saved;
                    anim->mCommand++;
                    changed = BG_ANIM_PALETTE_CHANGED;
                    break;
                }

                case BG_ANIM_COPY_TILES:
                    if (background != -1) {
                        BgAnimCommand *command = anim->mCommand;
                        u16 rectStart = command->mRectStart;
                        u16 rectEnd = command->mRectEnd;
                        u16 destPosition = command->mDestPosition;
                        s32 startCol = rectStart & 15;
                        s32 endCol = rectEnd & 15;
                        s32 endRow = rectEnd >> 4;
                        s32 destCol = destPosition & 15;
                        s32 destRow = destPosition >> 4;
                        s32 firstCol = startCol;
                        s32 firstRow = rectStart >> 4;
                        s32 originX;
                        u32 rowCount;
                        s32 sheetWidth;
                        s32 destOffset;
                        s32 rowBytes;
                        s32 row;
                        u8 *dest;
                        if (startCol > endCol) {
                            firstCol = endCol;
                            endCol = startCol;
                        }
                        if (firstRow > endRow) {
                            s32 swapRow = firstRow;
                            firstRow = endRow;
                            endRow = swapRow;
                        }
                        originX = anim->mBounds.mTileRect.mEdges[0];
                        firstRow -= anim->mBounds.mTileRect.mEdges[1];
                        endCol -= originX;
                        firstCol -= originX;
                        rowBytes = anim->mDest.mTileBytes * (endCol - firstCol + 1);
                        endRow -= anim->mBounds.mTileRect.mEdges[1];
                        rowCount = endRow - firstRow + 1;
                        sheetWidth = anim->mBounds.mTileRect.mEdges[2] - originX + 1;
                        for (row = 0; row < rowCount; row++) {
                            destOffset = anim->mDest.mTileBytes * (destCol + (destRow + row << 4));
                            dest = anim->mDest.mChars + destOffset;
                            MI_CpuCopy8(anim->mSourceChars +
                                            anim->mDest.mTileBytes * (sheetWidth * (firstRow + row) + firstCol),
                                        dest, rowBytes);
                            DC_FlushRange(dest, rowBytes);
                            if (background == 2) {
                                gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS, dest,
                                                               vramOffset + destOffset, rowBytes);
                            } else if (background == 3) {
                                gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS, dest,
                                                               vramOffset + destOffset, rowBytes);
                            }
                        }
                    }
                    anim->mCommand++;
                    changed = BG_ANIM_CHARS_CHANGED;
                    break;

                case BG_ANIM_WRITE_MAP:
                    if (background != -1) {
                        BgAnimCommand *command;
                        u16 rectStart;
                        u16 rectEnd;
                        u32 tile;
                        u32 col;
                        u16 destCol;
                        u16 destRow;
                        s32 startCol;
                        s32 firstCol;
                        s32 firstRow;
                        s32 endCol;
                        s32 endRow;
                        u32 colCount;
                        u32 row;
                        u32 rowCount;
                        u16 *dest;
                        u16 *entry;
                        command = anim->mCommand;
                        destCol = command->mDestPosition;
                        rectStart = command->mRectStart;
                        startCol = rectStart & 15;
                        firstCol = startCol;
                        rectEnd = command->mRectEnd;
                        endCol = rectEnd & 15;
                        firstRow = rectStart >> 4;
                        destRow = command[1].mOpcode;
                        endRow = rectEnd >> 4;
                        if (startCol > endCol) {
                            firstCol = endCol;
                            endCol = startCol;
                        }
                        if (firstRow > endRow) {
                            s32 swapRow = firstRow;
                            firstRow = endRow;
                            endRow = swapRow;
                        }
                        colCount = endCol - firstCol + 1;
                        rowCount = endRow - firstRow + 1;
                        for (row = 0; row < rowCount; row++) {
                            tile = firstRow + row;
                            tile = firstCol + (tile << 4);
                            j = anim->mDest.mMapWidth * (destRow + row);
                            dest = anim->mDest.mScreenMap + j;
                            dest += destCol;
                            entry = dest;
                            for (col = 0; col < colCount; col++, entry++) {
                                *entry = tile + col;
                            }

                            DC_FlushRange(dest, colCount);
                        }
                    }
                    anim->mCommand += 2;
                    changed = BG_ANIM_MAP_CHANGED;
                    break;
            }
        }

        return changed;
    }
    return 0;
}

// Color range of the rotate commands and tile rectangle of the copy commands, over scripts 1 onward.
BgAnimBounds ComputeBgAnimBounds(BgAnimCommand **scripts, s32 width, u32 tileBytes) {
    BgAnimBounds bounds = gEmptyBgAnimBounds;
    BgAnimCommand **list = scripts;
    s32 i;
    BgAnimCommand *command;
    if (list != NULL) {
        for (i = 1; (command = list[i]) != NULL; i++) {
            while (command != NULL) {
                switch (command->mOpcode) {
                    case BG_ANIM_WAIT:
                        command++;
                        break;
                    case BG_ANIM_HOLD:
                        command = NULL;
                        break;
                    case BG_ANIM_JUMP:
                        command = NULL;
                        break;
                    case BG_ANIM_ROTATE_UP: {
                        u16 first = command->mFirstColor + (command->mPaletteRow << 4);
                        u16 last = command->mLastColor - command->mFirstColor + first;
                        if (bounds.mColorRange[0] == -1) {
                            bounds.mColorRange[0] = first;
                            bounds.mColorRange[1] = last;
                        } else {
                            if (bounds.mColorRange[0] > first) {
                                bounds.mColorRange[0] = first;
                            }
                            if (bounds.mColorRange[1] < last) {
                                bounds.mColorRange[1] = last;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_ROTATE_DOWN: {
                        u16 first = command->mFirstColor + (command->mPaletteRow << 4);
                        u16 last = command->mLastColor - command->mFirstColor + first;
                        if (bounds.mColorRange[0] == -1) {
                            bounds.mColorRange[0] = first;
                            bounds.mColorRange[1] = last;
                        } else {
                            if (bounds.mColorRange[0] > first) {
                                bounds.mColorRange[0] = first;
                            }
                            if (bounds.mColorRange[1] < last) {
                                bounds.mColorRange[1] = last;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_COPY_TILES: {
                        u16 rectStart = command->mRectStart;
                        u16 rectEnd = command->mRectEnd;
                        s32 left = rectStart & 15;
                        s32 top = rectStart >> 4;
                        s32 right = rectEnd & 15;
                        s32 bottom = rectEnd >> 4;
                        if (bounds.mTileRect.mEdges[0] == -1) {
                            bounds.mTileRect.mEdges[0] = left;
                            bounds.mTileRect.mEdges[1] = top;
                            bounds.mTileRect.mEdges[2] = right;
                            bounds.mTileRect.mEdges[3] = bottom;
                        } else {
                            if (bounds.mTileRect.mEdges[0] > left) {
                                bounds.mTileRect.mEdges[0] = left;
                            }
                            if (bounds.mTileRect.mEdges[1] > top) {
                                bounds.mTileRect.mEdges[1] = top;
                            }
                            if (bounds.mTileRect.mEdges[2] < right) {
                                bounds.mTileRect.mEdges[2] = right;
                            }
                            if (bounds.mTileRect.mEdges[3] < bottom) {
                                bounds.mTileRect.mEdges[3] = bottom;
                            }
                        }
                        command++;
                        break;
                    }
                    case BG_ANIM_WRITE_MAP:
                        command += 2;
                        break;
                }
            }
        }
    }
    return bounds;
}

const BgAnimBounds gEmptyBgAnimBounds = {{-1, -1}, {{-1, -1, -1, -1}}, {{-1, -1, -1, -1}}};

#pragma thumb on

s32 GetBgBit(s32 background) {
    if (background == 2) {
        return 4;
    }
    if (background == 3) {
        return 8;
    }
    return 0;
}

BgAffineMgr *gBgAffineMgr;

enum BlankTileIndex { BLANK_TILE_INDEX_FIRST };

// Sets up one map background from its parameters: blank, fully loaded, or streamed in cells.
MapBg::MapBg(MapBgParams *params) {
    s32 value;
    s32 colsOrCell;
    s32 rectRows;
    s32 byteCount;
    s32 colorBytes;
    s32 mapCols;
    s32 mapRows;
    s32 mapBytes;
    s32 blankColor;
    BgAnimBounds bounds;
    mCharsBlock = NULL;
    mParams = *params;
    mIsActivated = FALSE;
    mFullUploadPending = TRUE;
    mPaletteUploadPending = TRUE;
    mScreenMapUploadPending = TRUE;
    mColorsInverted = FALSE;
    mLoadedScrollX = 0;
    mLoadedScrollY = 0;
    mCharsCopy = NULL;
    mPaletteCopy = NULL;
    mScreenMapCopy = NULL;
    mWindowScreenMap = NULL;
    mUploadedSlotCells = NULL;
    mSlotCells = NULL;
    mCellSlots = NULL;
    mWaveAmplitude = 0;
    mWaveFrequencyShift = 0;
    mWaveSpeed = 0;
    mTintColor = MAP_BG_TINT_NONE;
    mTintedPalette = NULL;
    mScale = 0x1000;
    BgAnim *anim = mAnims;
    do {
        anim->mCommand = NULL;
        anim->mScript = anim->mCommand;
        anim->mRunFrames = 0;
        anim++;
    } while (anim != &mAnims[MAP_BG_ANIM_COUNT]);
    SetMapBgLayout(this, params->mBgNumber, 0x40, 0x40, 0x10000);
    // A blank layer needs only one black colour and an empty screen row.
    if (mParams.mIsBlank != 0) {
        mPaletteCopy = (u16 *) AllocBlock(2);
        *mPaletteCopy = 0;
        DC_FlushRange(mPaletteCopy, 1);
        mScreenMapCopy = (u16 *) AllocBlock(0x80);
        for (value = 0; value < 32; value++) {
            mScreenMapCopy[value] = 0;
        }
        DC_FlushRange(mScreenMapCopy, 32);
        mCurrentPalette = mPaletteCopy;
        mCurrentScreenMap = mScreenMapCopy;
    } else if (((const MapBgParams *) &mParams)->mCellTiles == 0) {
        mAnimBounds.mColorRange[0] = 0;
        mAnimBounds.mColorRange[1] = 0xff;
        mAnimBounds.mTileRect.mEdges[1] = 0;
        mAnimBounds.mTileRect.mEdges[0] = mAnimBounds.mTileRect.mEdges[1];
        mAnimBounds.mTileRect.mEdges[2] = 15;
        mAnimBounds.mTileRect.mEdges[3] = 31;
        mAnimBounds.mMapRect.mEdges[1] = 0;
        mAnimBounds.mMapRect.mEdges[0] = mAnimBounds.mMapRect.mEdges[1];
        mAnimBounds.mMapRect.mEdges[2] = mParams.mMapWidth - 1;
        mAnimBounds.mMapRect.mEdges[3] = mParams.mMapHeight - 1;
        // Copy only the parts the animations change, or everything when they write to copies.
        if (mParams.mAnimsWriteCopies != 0) {
            bounds = mAnimBounds;
        } else {
            bounds = ComputeBgAnimBounds(mParams.mAnimScripts, mParams.mMapWidth, mParams.mTileBytes);
        }
        if (((const BgAnimBounds *) &bounds)->mTileRect.mEdges[0] != -1) {
            mAnimBounds.mTileRect.mEdges[0] = bounds.mTileRect.mEdges[0];
            mAnimBounds.mTileRect.mEdges[1] = bounds.mTileRect.mEdges[1];
            mAnimBounds.mTileRect.mEdges[2] = bounds.mTileRect.mEdges[2];
            mAnimBounds.mTileRect.mEdges[3] = bounds.mTileRect.mEdges[3];
            colsOrCell = mAnimBounds.mTileRect.mEdges[2] - mAnimBounds.mTileRect.mEdges[0] + 1;
            rectRows = mAnimBounds.mTileRect.mEdges[3] - mAnimBounds.mTileRect.mEdges[1] + 1;
            byteCount = mParams.mTileBytes;
            byteCount = byteCount * (colsOrCell * rectRows);
            mCharsCopy = (u8 *) AllocBlock(byteCount);
            if (colsOrCell == 16) {
                MI_CpuCopy8(mParams.mChars + mParams.mTileBytes * (mAnimBounds.mTileRect.mEdges[0] +
                                                                   mAnimBounds.mTileRect.mEdges[1] * 16),
                            mCharsCopy, byteCount);
            } else {
                for (value = 0; value < rectRows; value++) {
                    MI_CpuCopy8(mParams.mChars + mParams.mTileBytes * (mAnimBounds.mTileRect.mEdges[0] +
                                                                       (mAnimBounds.mTileRect.mEdges[1] + value) * 16),
                                mCharsCopy + mParams.mTileBytes * (value * colsOrCell),
                                colsOrCell * mParams.mTileBytes);
                }
            }
            DC_FlushRange(mCharsCopy, byteCount);
        } else {
            mCharsCopy = NULL;
        }
        if (((const BgAnimBounds *) &bounds)->mColorRange[0] != -1) {
            mAnimBounds.mColorRange[0] = bounds.mColorRange[0];
            mAnimBounds.mColorRange[1] = bounds.mColorRange[1];
            colorBytes = (mAnimBounds.mColorRange[1] - mAnimBounds.mColorRange[0] + 1) * 2;
            mPaletteCopy = (u16 *) AllocBlock(colorBytes * 2);
            MI_CpuCopy8(mParams.mPalette + mAnimBounds.mColorRange[0], mPaletteCopy, colorBytes);
            DC_FlushRange(mPaletteCopy, colorBytes);
        } else {
            mPaletteCopy = NULL;
        }
        if (((const BgAnimBounds *) &bounds)->mMapRect.mEdges[0] != -1) {
            mAnimBounds.mMapRect.mEdges[0] = bounds.mMapRect.mEdges[0];
            mAnimBounds.mMapRect.mEdges[1] = bounds.mMapRect.mEdges[1];
            mAnimBounds.mMapRect.mEdges[2] = bounds.mMapRect.mEdges[2];
            mAnimBounds.mMapRect.mEdges[3] = bounds.mMapRect.mEdges[3];
            mapCols = mAnimBounds.mMapRect.mEdges[2] - mAnimBounds.mMapRect.mEdges[0] + 1;
            mapRows = mAnimBounds.mMapRect.mEdges[3] - mAnimBounds.mMapRect.mEdges[1] + 1;
            mapBytes = mapCols * mapRows * 2;
            mScreenMapCopy = (u16 *) AllocBlock(mapBytes * 2);
            if (mapCols == mParams.mMapWidth) {
                MI_CpuCopy8(mParams.mScreenMap +
                                (mAnimBounds.mMapRect.mEdges[0] + mAnimBounds.mMapRect.mEdges[1] * mParams.mMapWidth),
                            mScreenMapCopy, mapBytes);
            } else {
                for (value = 0; value < mapRows; value++) {
                    MI_CpuCopy8(mParams.mScreenMap + (mAnimBounds.mMapRect.mEdges[0] +
                                                      mParams.mMapWidth * (mAnimBounds.mMapRect.mEdges[1] + value)),
                                mScreenMapCopy + value * mapCols, mapCols * 2);
                }
            }
            DC_FlushRange(mScreenMapCopy, mapBytes);
        } else {
            mScreenMapCopy = NULL;
        }
        if (mParams.mAnimsWriteCopies != 0) {
            mCurrentChars = mCharsCopy;
            mCurrentPalette = mPaletteCopy;
            mCurrentScreenMap = mScreenMapCopy;
        } else {
            mCurrentChars = mParams.mChars;
            mCurrentPalette = mParams.mPalette;
            mCurrentScreenMap = mParams.mScreenMap;
        }
    } else {
        // A streamed map keeps a window of cells a little larger than the screen.
        value = mParams.mCellTiles * 8;
        mWindowCellWidth = 256 / value;
        mWindowCellHeight = 192 / value;
        while (mParams.mCellTiles * (mParams.mCellTiles * ((mWindowCellWidth + 1) * (mWindowCellHeight + 1))) < 0x400) {
            mWindowCellWidth++;
            mWindowCellHeight++;
        }
        value = (mWindowCellWidth * mWindowCellHeight) * 2;
        mUploadedSlotCells = (s16 *) AllocBlock(value);
        mSlotCells = (s16 *) AllocBlock(value);
        value = mParams.mMapCellWidth * mParams.mMapCellHeight;
        mCellSlots = (s16 *) AllocBlock(value * 2);
        for (colsOrCell = 0; colsOrCell < value; colsOrCell++) {
            mCellSlots[colsOrCell] = -1;
        }
        value = value * mParams.mCellTiles;
        mWindowScreenMap = (s16 *) AllocBlock(mParams.mCellTiles * value * 2);
        mCurrentPalette = mParams.mPalette;
    }
    blankColor = 0;
    if (mParams.mIsBlank == 0) {
        // Find the darkest colour in the palette to fill the blank tile with.
        if (mParams.mCellTiles == 0 || mParams.mCellTiles > 0) {
            s32 darkest;
            s32 brightest;
            s32 color;
            s32 blue;
            s32 green;
            const u16 *entry;
            s32 colorCount;
            darkest = 31;
            entry = (const u16 *) (mParams.mPalette + 2);
            colorCount = mParams.mPaletteSize >> 1;
            s32 redMask = 31;
            s32 greenMask = 31;
            s32 blueMask = 31;
            for (value = 1; value < colorCount; value++, entry++) {
                color = *entry;
                brightest = color & redMask;
                green = (color >> 5) & greenMask;
                blue = (color >> 10) & blueMask;
                if (brightest > green) {
                    if (brightest <= blue) {
                        brightest = blue;
                    }
                } else {
                    if (green <= blue) {
                        green = blue;
                    }
                    brightest = green;
                }
                if (darkest > brightest) {
                    darkest = brightest;
                    blankColor = value;
                }
            }
        }
    }
    u8 *tile = mBlankTile;
    for (BlankTileIndex byteIndex = BLANK_TILE_INDEX_FIRST; (u32) byteIndex < 0x40;
         byteIndex = (BlankTileIndex) (byteIndex + 1)) {
        *tile = blankColor;
        tile++;
    }
    mTintedPalette = (u16 *) AllocBlock(mParams.mPaletteSize & ~1);
    MIi_CpuCopy16(mParams.mPalette, mTintedPalette, mParams.mPaletteSize);
}

#pragma thumb off

MapBg::~MapBg() {
    if (mUploadedSlotCells != NULL) {
        FreeBlock(mUploadedSlotCells);
    }
    if (mSlotCells != NULL) {
        FreeBlock(mSlotCells);
    }
    if (mCellSlots != NULL) {
        FreeBlock(mCellSlots);
    }
    if (mWindowScreenMap != NULL) {
        FreeBlock(mWindowScreenMap);
    }
    if (mCharsCopy != NULL) {
        FreeBlock(mCharsCopy);
    }
    if (mPaletteCopy != NULL) {
        FreeBlock(mPaletteCopy);
    }
    if (mScreenMapCopy != NULL) {
        FreeBlock(mScreenMapCopy);
    }
    if (mTintedPalette != NULL) {
        FreeBlock(mTintedPalette);
    }
    if (mCharsBlock != 0) {
        FreeMainRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
        mCharsBlock = 0;
    }
    LineScrollMgr *lineScrollMgr = gLineScrollMgr;
    StopLineScrollWaves(lineScrollMgr, GetBgBit(mBgNumber));
}

void SetMapBgLayout(MapBg *mapBg, s32 bgNumber, s32 vramMapWidth, s32 vramMapHeight, s32 charsVramSize) {
    mapBg->mBgNumber = bgNumber;
    mapBg->mVramMapWidth = vramMapWidth;
    mapBg->mVramMapHeight = vramMapHeight;
    mapBg->mCharsVramSize = charsVramSize;
    SetBgHandleBg(*mapBg, mapBg->mBgNumber);
}

BOOL QueuePlainMapBgChars(MapBg *mapBg) {
    u32 limit = mapBg->mCharsVramSize;
    u32 size = mapBg->mParams.mCharsSize;
    if (size >= limit) {
        size = limit;
    }
    if (mapBg->mCharsBlock == NULL) {
        mapBg->mCharsBlock = AllocInMainRegion(gRegionAllocator, mapBg->mBgNumber, limit, 64);
    }
    if (mapBg->mCharsBlock != NULL) {
        if (mapBg->mBgNumber == 2) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS, mapBg->mCurrentChars,
                                           GetBlockOffset(mapBg->mCharsBlock), size);
        } else if (mapBg->mBgNumber == 3) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS, mapBg->mCurrentChars,
                                           GetBlockOffset(mapBg->mCharsBlock), size);
        }
        return TRUE;
    }
    return FALSE;
}

// Queues the tiles of the map cells in the window into video memory, all or only changed slots.
BOOL QueueCellMapBgChars(MapBg *mapBg, BOOL uploadAll) {
    void (*queueChars)(const void *, s32, s32);
    s32 bgNumber = mapBg->mBgNumber;
    s32 i;
    s32 cellBytes;
    s32 slotCount;
    s32 j;
    s32 limit;
    s32 cellTiles;
    s32 vramOffset;
    s32 slot;
    s32 runEnd;
    if (bgNumber == 2) {
        queueChars = QueueBg2CharsUpload;
    } else if (bgNumber == 3) {
        queueChars = QueueBg3CharsUpload;
    } else {
        return FALSE;
    }
    cellTiles = mapBg->mParams.mCellTiles;
    cellBytes = (cellTiles * cellTiles) << 6;
    slotCount = mapBg->mWindowCellWidth * mapBg->mWindowCellHeight;
    limit = mapBg->mCharsVramSize;
    // With too little video memory only as many slots as fit are filled.
    if (slotCount * cellBytes + 64 > limit) {
        slotCount = limit / cellBytes;
    }
    if (mapBg->mCharsBlock == NULL) {
        mapBg->mCharsBlock = AllocInMainRegion(gRegionAllocator, bgNumber, limit, 64);
    }
    if (mapBg->mCharsBlock == NULL) {
        return FALSE;
    }
    vramOffset = GetBlockOffset(mapBg->mCharsBlock);
    queueChars(mapBg->mBlankTile, 0, 64);
    if (uploadAll != 0) {
        for (i = 0; i < slotCount; i++) {
            const u8 *x = mapBg->mParams.mChars + cellBytes * mapBg->mSlotCells[i];
            s32 y = vramOffset + 64 + i * cellBytes;
            s32 z = cellBytes;
            j = i;
            // Slots whose cells are neighbors in the source are sent as one copy.
            while (j < slotCount - 1 && mapBg->mSlotCells[j] + 1 == mapBg->mSlotCells[j + 1]) {
                z += cellBytes;
                i++;
                j++;
            }
            queueChars(x, y, z);
        }
    } else {
        for (slot = 0; slot < slotCount; slot++) {
            if (mapBg->mSlotCells[slot] != -1 && mapBg->mUploadedSlotCells[slot] != mapBg->mSlotCells[slot]) {
                const u8 *x = mapBg->mParams.mChars + cellBytes * mapBg->mSlotCells[slot];
                s32 y = vramOffset + 64 + slot * cellBytes;
                s32 z = cellBytes;
                runEnd = slot;
                while (runEnd < slotCount - 1 && mapBg->mSlotCells[runEnd] + 1 == mapBg->mSlotCells[runEnd + 1]) {
                    if (mapBg->mUploadedSlotCells[slot] == mapBg->mSlotCells[slot]) {
                        break;
                    }
                    z += cellBytes;
                    slot++;
                    runEnd++;
                }
                queueChars(x, y, z);
            }
        }
    }
    for (i = 0; i < slotCount; i++) {
        if (mapBg->mSlotCells[i] != -1) {
            if (mapBg->mUploadedSlotCells[i] != mapBg->mSlotCells[i]) {
                mapBg->mCellSlots[mapBg->mUploadedSlotCells[i]] = -1;
            }
            mapBg->mUploadedSlotCells[i] = mapBg->mSlotCells[i];
        }
    }
    return TRUE;
}

void QueueBg2CharsUpload(const void *src, s32 destOffset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS, src, destOffset, size);
}

void QueueBg3CharsUpload(const void *src, s32 destOffset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS, src, destOffset, size);
}

BOOL QueueBlankMapBgChars(MapBg *mapBg) {
    void (*queueChars)(const void *, s32, s32);
    if (mapBg->mBgNumber == 2) {
        queueChars = QueueBg2CharsUpload;
    } else if (mapBg->mBgNumber == 3) {
        queueChars = QueueBg3CharsUpload;
    } else {
        return FALSE;
    }
    queueChars(mapBg->mBlankTile, 0, 0x40);
    return TRUE;
}

BOOL QueueMapBgChars(MapBg *mapBg) {
    if (mapBg->mParams.mIsBlank != 0) {
        return QueueBlankMapBgChars(mapBg);
    }
    if (mapBg->mParams.mCellTiles == 0) {
        return QueuePlainMapBgChars(mapBg);
    }
    return QueueCellMapBgChars(mapBg, IsMapBgFullUploadPending(mapBg));
}

void QueuePlainMapBgPalette(MapBg *mapBg) {
    gCallQueue->QueueCall(QUEUED_CALL_START_MAIN_BG_EXT_PALETTE_UPLOAD);
    if (mapBg->mBgNumber == 2) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x4000,
                                       mapBg->mParams.mPaletteSize);
    } else if (mapBg->mBgNumber == 3) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x6000,
                                       mapBg->mParams.mPaletteSize);
    }
    gCallQueue->QueueCall(QUEUED_CALL_FINISH_MAIN_BG_EXT_PALETTE_UPLOAD);
}

void QueueCellMapBgPalette(MapBg *mapBg) {
    gCallQueue->QueueCall(QUEUED_CALL_START_MAIN_BG_EXT_PALETTE_UPLOAD);
    if (mapBg->mBgNumber == 2) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x4000,
                                       mapBg->mParams.mPaletteSize);
    } else if (mapBg->mBgNumber == 3) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x6000,
                                       mapBg->mParams.mPaletteSize);
    }
    gCallQueue->QueueCall(QUEUED_CALL_FINISH_MAIN_BG_EXT_PALETTE_UPLOAD);
}

void QueueBlankMapBgPalette(MapBg *mapBg) {
    gCallQueue->QueueCall(QUEUED_CALL_START_MAIN_BG_EXT_PALETTE_UPLOAD);
    if (mapBg->mBgNumber == 2) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x4000,
                                       mapBg->mParams.mPaletteSize);
    } else if (mapBg->mBgNumber == 3) {
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE, mapBg->mTintedPalette, 0x6000,
                                       mapBg->mParams.mPaletteSize);
    }
    gCallQueue->QueueCall(QUEUED_CALL_FINISH_MAIN_BG_EXT_PALETTE_UPLOAD);
}

BOOL QueueMapBgPalette(MapBg *mapBg) {
    if (mapBg->mParams.mIsBlank != 0) {
        QueueBlankMapBgPalette(mapBg);
    } else if (mapBg->mParams.mCellTiles == 0) {
        QueuePlainMapBgPalette(mapBg);
    } else {
        QueueCellMapBgPalette(mapBg);
    }
    return TRUE;
}

static inline BOOL IsMapBgAnimAbsentOrHeld(BgAnimCommand *command) {
    BOOL isAbsentOrHeld = TRUE;
    if (command != NULL) {
        if (command->mOpcode != 2) {
            isAbsentOrHeld = FALSE;
        }
    }
    return isAbsentOrHeld;
}

BOOL IsMapBgFullUploadPending(MapBg *mapBg) {
    return mapBg->mFullUploadPending;
}

BOOL IsMapBgPaletteUploadPending(MapBg *mapBg) {
    return mapBg->mPaletteUploadPending;
}

void ClearMapBgFullUploadPending(MapBg *mapBg) {
    mapBg->mFullUploadPending = FALSE;
}

void ClearMapBgPaletteUploadPending(MapBg *mapBg) {
    mapBg->mPaletteUploadPending = FALSE;
}

// Queues the part of the screen map around a scroll position into the background's video memory.
void QueuePlainMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY) {
    u16 *screenMap;
    s32 skippedCols;
    s32 top;
    s32 skippedRows;
    s32 rowCount;
    s32 i;
    s32 left;
    s32 width;
    s32 right;
    s32 bottom;
    s32 colCount;
    mapBg->mLoadedScrollX = (scrollX / 8) << 3;
    mapBg->mLoadedScrollY = (scrollY / 8) << 3;
    mapBg->mWindowCol = mapBg->mLoadedScrollX / 8 - (mapBg->mVramMapWidth >> 1);
    mapBg->mWindowRow = mapBg->mLoadedScrollY / 8 - (mapBg->mVramMapHeight >> 1);
    mapBg->mWindowOffsetX = scrollX - mapBg->mLoadedScrollX;
    mapBg->mWindowOffsetY = scrollY - mapBg->mLoadedScrollY;
    skippedCols = skippedRows = 0;
    left = mapBg->mWindowCol;
    width = mapBg->mVramMapWidth;
    top = mapBg->mWindowRow;
    right = left + width;
    bottom = top + mapBg->mVramMapHeight;
    if (left < 0) {
        skippedCols -= left;
        left = 0;
    }
    screenMap = mapBg->mCurrentScreenMap;
    if (right > mapBg->mParams.mMapWidth) {
        right = mapBg->mParams.mMapWidth;
    }
    if (top < 0) {
        skippedRows = skippedRows - top;
        top = 0;
    }
    if (bottom > mapBg->mParams.mMapHeight) {
        bottom = mapBg->mParams.mMapHeight;
    }
    colCount = right - left;
    rowCount = bottom - top;
    if (colCount > 0 && rowCount > 0) {
        for (i = 0; i < rowCount; i++) {
            const u16 *src = screenMap + mapBg->mParams.mMapWidth * (top + i) + left;
            s32 destOffset = (skippedCols + mapBg->mVramMapWidth * (skippedRows + i)) * 2;
            if (mapBg->mBgNumber == 2) {
                gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP, src, destOffset, colCount * 2);
            } else if (mapBg->mBgNumber == 3) {
                gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP, src, destOffset, colCount * 2);
            }
        }
    }
}

// Gives each map cell in the window a char VRAM slot (kept cells keep theirs), then queues the window's screen map.
void QueueCellMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY) {
    s32 windowWidth;
    s32 cellTop;
    s32 cellTiles;
    s32 windowHeight;
    s16 *screenMap;
    s16 *slotCells;
    s32 tileInCell;
    s32 drawSlot;
    s32 drawCount;
    s32 drawCell;
    s32 mapCols;
    s32 cellLeft;
    s32 clearCellTiles;
    s32 tileRow;
    s16 *cellSlots;
    s32 cellPixels;
    s32 firstCol;
    s32 firstRow;
    s32 mapBytes;
    s16 *oldOrNewCells;
    s32 tileCol;
    s32 rowCellTiles;
    s32 rowTiles;
    s32 rowCount;
    s32 row;
    u16 zero[2];
    cellPixels = mapBg->mParams.mCellTiles << 3;
    mapBg->mLoadedScrollX = (scrollX / cellPixels) * cellPixels;
    mapBg->mLoadedScrollY = (scrollY / cellPixels) * cellPixels;
    mapBg->mWindowCol = mapBg->mLoadedScrollX / 8 - (mapBg->mWindowCellWidth * mapBg->mParams.mCellTiles) / 2;
    mapBg->mWindowRow = mapBg->mLoadedScrollY / 8 - (mapBg->mWindowCellHeight * mapBg->mParams.mCellTiles) / 2;
    mapBg->mWindowOffsetX = scrollX - mapBg->mLoadedScrollX;
    mapBg->mWindowOffsetY = scrollY - mapBg->mLoadedScrollY;
    cellSlots = mapBg->mCellSlots;
    slotCells = mapBg->mSlotCells;
    oldOrNewCells = (IsMapBgFullUploadPending(mapBg) != FALSE) ? NULL : mapBg->mUploadedSlotCells;
    cellTiles = mapBg->mParams.mCellTiles;
    windowHeight = mapBg->mWindowCellHeight;
    windowWidth = mapBg->mWindowCellWidth;
    firstCol = mapBg->mWindowCol / cellTiles;
    firstRow = mapBg->mWindowRow / cellTiles;
    if (oldOrNewCells == NULL) {
        s32 j = mapBg->mParams.mMapCellWidth * mapBg->mParams.mMapCellHeight;
        for (s32 k = 0; k < j; k++) {
            cellSlots[k] = -1;
        }
        s32 slot = 0;
        for (s32 y = 0; y < windowHeight; y++) {
            for (s32 x = 0; x < windowWidth; x++) {
                s32 col = firstCol + x;
                s32 cellRow = firstRow + y;
                if (col >= 0 && col < mapBg->mParams.mMapCellWidth && cellRow >= 0 &&
                    cellRow < mapBg->mParams.mMapCellHeight) {
                    s16 index = cellRow * mapBg->mParams.mMapCellWidth + col;
                    slotCells[slot] = index;
                    cellSlots[index] = slot;
                    slot++;
                }
            }
        }
    } else {
        s32 slotCount = windowWidth * windowHeight;
        oldOrNewCells = (s16 *) AllocBlock(slotCount * 2);
        s32 newCount = 0;
        for (s32 k = 0; k < slotCount; k++) {
            slotCells[k] = -1;
        }
        for (s32 y = 0; y < windowHeight; y++) {
            for (s32 x = 0; x < windowWidth; x++) {
                s32 col = firstCol + x;
                s32 cellRow = firstRow + y;
                if (col >= 0 && col < mapBg->mParams.mMapCellWidth && cellRow >= 0 &&
                    cellRow < mapBg->mParams.mMapCellHeight) {
                    s16 index = cellRow * mapBg->mParams.mMapCellWidth + col;
                    if (cellSlots[index] != -1) {
                        slotCells[cellSlots[index]] = index;
                    } else {
                        oldOrNewCells[newCount] = index;
                        newCount++;
                    }
                }
            }
        }
        s32 j;
        s32 k = 0;
        for (j = 0; j < newCount; j++) {
            for (; k < slotCount; k++) {
                if (slotCells[k] == -1) {
                    slotCells[k] = oldOrNewCells[j];
                    cellSlots[oldOrNewCells[j]] = k;
                    break;
                }
            }
        }
        FreeBlock(oldOrNewCells);
    }
    clearCellTiles = mapBg->mParams.mCellTiles;
    zero[0] = 0;
    mapBytes = clearCellTiles * (clearCellTiles * (mapBg->mWindowCellWidth * mapBg->mWindowCellHeight)) * 2;
    MIi_CpuClear16(*(u16 *) zero, mapBg->mWindowScreenMap, mapBytes);
    drawCount = mapBg->mWindowCellWidth * mapBg->mWindowCellHeight;
    screenMap = mapBg->mWindowScreenMap;
    for (drawSlot = 0; drawSlot < drawCount; drawSlot++) {
        drawCell = mapBg->mSlotCells[drawSlot];
        if (drawCell != -1) {
            mapCols = mapBg->mParams.mMapCellWidth;
            cellLeft = mapBg->mParams.mCellTiles * (drawCell % mapCols) - mapBg->mWindowCol;
            cellTop = mapBg->mParams.mCellTiles * (drawCell / mapCols) - mapBg->mWindowRow;
            tileInCell = 0;
            for (tileRow = 0; tileRow < mapBg->mParams.mCellTiles; tileRow++) {
                for (tileCol = 0; tileCol < mapBg->mParams.mCellTiles; tileCol++) {
                    s32 screenCol = cellLeft + tileCol;
                    s32 screenRow = cellTop + tileRow;
                    if (screenCol >= 0 && screenCol < mapBg->mWindowCellWidth * mapBg->mParams.mCellTiles &&
                        screenRow >= 0 && screenRow < mapBg->mWindowCellHeight * mapBg->mParams.mCellTiles) {
                        screenMap[mapBg->mParams.mCellTiles * (screenRow * mapBg->mWindowCellWidth) + screenCol] =
                            mapBg->mParams.mCellTiles * (drawSlot * mapBg->mParams.mCellTiles) + tileInCell + 1;
                    }
                    tileInCell++;
                }
            }
        }
    }
    DC_FlushRange(mapBg->mWindowScreenMap, mapBytes);
    rowCellTiles = mapBg->mParams.mCellTiles;
    rowTiles = mapBg->mWindowCellWidth * rowCellTiles;
    rowCount = mapBg->mWindowCellHeight * rowCellTiles;
    for (row = 0; row < rowCount; row++) {
        s32 x = (s32) mapBg->mWindowScreenMap + row * rowTiles * 2;
        s32 y = row * mapBg->mVramMapWidth * 2;
        if (mapBg->mBgNumber == 2) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP, x, y, rowTiles * 2);
        } else if (mapBg->mBgNumber == 3) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP, x, y, rowTiles * 2);
        }
    }
}

void QueueBg2ScreenUpload(const void *src, s32 destOffset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP, src, destOffset, size);
}

void QueueBg3ScreenUpload(const void *src, s32 destOffset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP, src, destOffset, size);
}

// Sets the load window, then fills the screen map with the first piece of mCurrentScreenMap, repeated.
void QueueBlankMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY) {
    void (*queueScreenMap)(const void *, s32, s32);
    s32 i;
    mapBg->mLoadedScrollX = (scrollX / 8) << 3;
    mapBg->mLoadedScrollY = (scrollY / 8) << 3;
    mapBg->mWindowCol = mapBg->mLoadedScrollX / 8 - (mapBg->mVramMapWidth >> 1);
    mapBg->mWindowRow = mapBg->mLoadedScrollY / 8 - (mapBg->mVramMapHeight >> 1);
    mapBg->mWindowOffsetX = scrollX - mapBg->mLoadedScrollX;
    mapBg->mWindowOffsetY = scrollY - mapBg->mLoadedScrollY;
    if (mapBg->mBgNumber == 2) {
        queueScreenMap = QueueBg2ScreenUpload;
    } else if (mapBg->mBgNumber == 3) {
        queueScreenMap = QueueBg3ScreenUpload;
    } else {
        return;
    }
    for (i = 0; i < 24; i++) {
        queueScreenMap(mapBg->mCurrentScreenMap, i << 7, 128);
    }
}

BOOL QueueMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY) {
    if (mapBg->mParams.mIsBlank != 0) {
        QueueBlankMapBgScreenMap(mapBg, scrollX, scrollY);
    } else if (mapBg->mParams.mCellTiles == 0) {
        QueuePlainMapBgScreenMap(mapBg, scrollX, scrollY);
    } else {
        QueueCellMapBgScreenMap(mapBg, scrollX, scrollY);
    }
    mapBg->mScreenMapUploadPending = FALSE;
    return TRUE;
}

void NopMapBg(MapBg *mapBg) {}

// Sets up this background on the main screen and queues its screen map, tiles, palette and wave.
void MapBg::SetupHandleBg() {
    DispCntBgWord dispCnt;
    volatile DispCntBgWord dispCntRead;
    dispCntRead.mRaw = reg_GX_DISPCNT;
    dispCnt.mRaw = dispCntRead.mRaw;
    s32 bgNumber = mBgNumber;
    if (bgNumber == 2) {
        if (dispCnt.mBits.mBgMode != 5 || dispCnt.mBits.mBg0Is3d != 1) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 5, 1);
        }
        u32 visibleLayers = dispCnt.mBits.mVisibleLayers;
        if ((visibleLayers & 4) == 0) {
            gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, visibleLayers | 4);
        }
        gCallQueue->QueueCallFourArgs(76, 2, 0, 1, 4);
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, mParams.mPriority);
    } else if (bgNumber == 3) {
        if (dispCnt.mBits.mBgMode != 5 || dispCnt.mBits.mBg0Is3d != 1) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 5, 1);
        }
        u32 visibleLayers = dispCnt.mBits.mVisibleLayers;
        if ((visibleLayers & 8) == 0) {
            gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, visibleLayers | 8);
        }
        gCallQueue->QueueCallFourArgs(82, 2, 0, 5, 8);
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG3_PRIORITY, mParams.mPriority);
    }
    s32 queuedOrAmplitude = TRUE;
    if (QueueMapBgScreenMap(this, mScrollX, mScrollY) == FALSE) {
        queuedOrAmplitude = FALSE;
    }
    if (QueueMapBgChars(this) == FALSE) {
        queuedOrAmplitude = FALSE;
    }
    if (QueueMapBgPalette(this) == FALSE) {
        queuedOrAmplitude = FALSE;
    }
    // A full tile upload stays pending until all three parts have been queued.
    if (queuedOrAmplitude != 0) {
        ClearMapBgFullUploadPending(this);
    }
    queuedOrAmplitude = mWaveAmplitude;
    if (queuedOrAmplitude != 0) {
        LineScrollMgr *lineScrollMgr = gLineScrollMgr;
        StartLineScrollWave(lineScrollMgr, GetBgBit(mBgNumber), queuedOrAmplitude, mWaveFrequencyShift, mWaveSpeed, 0,
                            127);
    } else {
        LineScrollMgr *lineScrollMgr = gLineScrollMgr;
        StopLineScrollWaves(lineScrollMgr, GetBgBit(mBgNumber));
    }
}

void MapBg::ReleaseBg() {
    mFullUploadPending = TRUE;
    FreeMainRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
    mCharsBlock = NULL;
    LineScrollMgr *lineScrollMgr = gLineScrollMgr;
    StopLineScrollWaves(lineScrollMgr, GetBgBit(mBgNumber));
}

void SetMapBgScroll(MapBg *mapBg, s32 scrollX, s32 scrollY) {
    mapBg->mScrollX = scrollX;
    mapBg->mScrollY = scrollY;
    AdvanceMapBgScroll(mapBg);
}

// Rebuilds the tinted palette from the current one: multiplies by the tint, then inverts if set.
void BuildMapBgPalette(MapBg *mapBg) {
    s32 count = mapBg->mParams.mPaletteSize >> 1;
    const u16 *source = (const u16 *) mapBg->mCurrentPalette;
    u16 *dest = mapBg->mTintedPalette;
    s32 i;
    u32 redGreen;
    u32 blue;
    u32 green;
    s32 unusedFirst;
    s32 unusedSecond;
    for (i = 0; i < count; i++, source++, dest++) {
        u16 tint = mapBg->mTintColor;
        u16 color = *source;
        if (tint != MAP_BG_TINT_NONE) {
            StartDivide((color & 31) * (tint & 31), 31);
            enum GreenProduct { GREEN_PRODUCT_ZERO };
            GreenProduct greenProduct = (GreenProduct) (((color & 0x3e0) >> 5) * ((tint & 0x3e0) >> 5));
            redGreen = GetDivideQuotient();
            StartDivide(greenProduct, 31);
            enum BlueProduct { BLUE_PRODUCT_ZERO };
            BlueProduct blueProduct = (BlueProduct) (((color & 0x7c00) >> 10) * ((tint & 0x7c00) >> 10));
            green = GetDivideQuotient();
            blue = FX_DivS32(blueProduct, 31);
            redGreen |= green << 5;
            color = (blue << 10) | redGreen;
        }
        if (mapBg->mColorsInverted != 0) {
            color =
                (31 - (color & 31)) | ((31 - ((color & 0x3e0) >> 5)) << 5) | ((31 - ((color & 0x7c00) >> 10)) << 10);
        }
        *dest = color;
    }
}

void SetMapBgTintColor(MapBg *mapBg, u16 tintColor) {
    if (mapBg->mTintColor != tintColor) {
        mapBg->mTintColor = tintColor;
        BuildMapBgPalette(mapBg);
        mapBg->mPaletteUploadPending = TRUE;
    }
}

void SetMapBgColorsInverted(MapBg *mapBg, BOOL inverted) {
    if (mapBg->mColorsInverted != inverted) {
        mapBg->mColorsInverted = inverted;
        BuildMapBgPalette(mapBg);
        mapBg->mPaletteUploadPending = TRUE;
    }
}

s32 StartMapBgAnim(MapBg *mapBg, BgAnimCommand *script) {
    s32 i;
    for (i = 0; i < MAP_BG_ANIM_COUNT; i++) {
        if (IsMapBgAnimAbsentOrHeld(mapBg->mAnims[i].mCommand)) {
            mapBg->mAnims[i].mCommand = script;
            mapBg->mAnims[i].mScript = mapBg->mAnims[i].mCommand;
            mapBg->mAnims[i].mWaitTimer = 0;
            return i;
        }
    }
    return -1;
}

s32 StartMapBgAnimByIndex(MapBg *mapBg, s32 index) {
    BgAnimCommand **scripts = mapBg->mParams.mAnimScripts;
    if (scripts != NULL) {
        BgAnimCommand *script = scripts[index];
        if (script != NULL) {
            return StartMapBgAnim(mapBg, script);
        }
    }
    return -1;
}

void StopMapBgAnim(MapBg *mapBg, BgAnimCommand *script) {
    s32 i;
    for (i = 0; i < MAP_BG_ANIM_COUNT; i++) {
        if (!IsMapBgAnimAbsentOrHeld(mapBg->mAnims[i].mCommand)) {
            if (mapBg->mAnims[i].mScript == script) {
                mapBg->mAnims[i].mCommand = NULL;
                mapBg->mAnims[i].mScript = mapBg->mAnims[i].mCommand;
                mapBg->mAnims[i].mRunFrames = 0;
            }
        }
    }
}

void StartMapBgAnimWrapper(MapBg *mapBg, BgAnimCommand *script) {
    StartMapBgAnim(mapBg, script);
}

BgAffineMgr::BgAffineMgr() {
    Matrix2x2 identity;
    gBgAffineMgr = this;
    MTX_Identity22_(&identity);
    s32 i;
    for (i = 0; i < 4; i++) {
        mNextMatrices.mMatrices[i] = identity;
        mNextScrollX.mValues[i] = 0;
        mNextScrollY.mValues[i] = 0;
    }
    mCurrentMatrices = mNextMatrices;
    mCurrentScrollX = mNextScrollX;
    mCurrentScrollY = mNextScrollY;
}

BgAffineMgr::~BgAffineMgr() {
    gBgAffineMgr = NULL;
}

void BgAffineMgr::CopyNextToCurrent() {
    mCurrentMatrices = mNextMatrices;
    mCurrentScrollX = mNextScrollX;
    mCurrentScrollY = mNextScrollY;
}

#pragma thumb on
