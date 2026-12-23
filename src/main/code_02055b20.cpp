#include "main/code_02055b20.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_02053f70.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"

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
