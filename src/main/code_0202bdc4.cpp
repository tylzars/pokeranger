#include "main/code_0202bdc4.h"
#include "main/code_020d93b4.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b990.h"
#include "main/code_0202bc5c.h"
#include "main/code_0202c174.h"
#include "main/code_0202ad04.h"

#pragma thumb off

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
        if ((u32) (width - colSpans[0]) <= 32) {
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
        if ((u32) (height - rowSpans[0]) <= 32) {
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
