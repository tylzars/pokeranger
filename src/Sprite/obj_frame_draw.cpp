#include "Graphics/obj_palette_vram_mgr.h"
#include "Sprite/capture_and_obj_draw.h"
#include "registers.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Yakumono/yakumono_reactions.h"
#include "Sprite/obj.h"
#include "Sprite/obj_staging_words.h"
#include "Sprite/obj_base.h"
#include "Sprite/obj_matrix.h"
#include "Sprite/obj_mgr_bits.h"
#include "fixed_divide_and_square_root.h"
#include "Graphics/call_queue.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "background_sprite_and_palette_loading.h"

#include "Menu/hp_gauge.h"
#include "Capture/capture_line_class.h"
#include "Math/vector_arithmetic.h"
#include "Effect/flying_effect.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Character/character_mgr.h"
#include "fixed_arctangent.h"
#include "Mode/mode_mgr_classes.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Map/map.h"
#include "Sprite/billboard.h"

#pragma thumb off

u8 gObjHeights[3][4] = {
    {8, 16, 32, 64},
    {8, 8, 16, 32},
    {16, 32, 32, 64},
};
u8 gObjWidths[3][4] = {
    {8, 16, 32, 64},
    {16, 32, 32, 64},
    {8, 8, 16, 32},
};

// Gathers one frame's tiles in the staging buffer and queues their copy into OBJ video memory.
extern "C" void QueueObjFrameChars(Obj *obj, s32 frameIndex) {
    ObjDescEntry *desc;
    ObjStreamFrame *frame;
    TexturePiece *tiles;
    u32 *pending;
    s32 size, vramOffset, part, partCount;
    ObjStreamPart *framePart;
    s32 height, width, row, column, tileWord;
    u32 *staging;
    s32 rowStart, word;

    desc = obj->mDesc;
    pending = NULL;
    size = 0;
    vramOffset = 0;
    frame = desc->mCells->mFrames + frameIndex;
    tiles = desc->mTextures->mPieces;
    partCount = frame->mCount;
    for (part = 0; part < partCount; part++) {
        framePart = &frame->mParts[part];
        if (framePart->mSizeShiftT == 3) {
            height = 8;
        } else if (framePart->mSizeShiftT != 0) {
            height = framePart->mSizeShiftT << 1;
        } else {
            height = 1;
        }
        if (framePart->mSizeShiftS == 3) {
            width = 8;
        } else if (framePart->mSizeShiftS != 0) {
            width = framePart->mSizeShiftS << 1;
        } else {
            width = 1;
        }
        // The source holds full-width pixel rows; each pass picks out the eight rows of one tile.
        for (row = 0; row < height; row++) {
            column = 0;
            rowStart = width * (row * 8);
            for (; column < width; column++) {
                tileWord = column + rowStart;
                staging = TakeStagingWords(8);
                if (pending == NULL) {
                    pending = staging;
                }
                // The staging buffer wrapped around, so what was gathered before is queued first.
                if (staging == gStagingWords && size != 0) {
                    size <<= 2;
                    DC_FlushRange(pending, size);
                    if ((obj->mFlags & OBJ_FLAG_SUB_SCREEN) != 0) {
                        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GXS_LoadOBJ, pending,
                                                      vramOffset + obj->mCharsVram->mBlock->mStart, size);
                    } else {
                        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, pending,
                                                      vramOffset + obj->mCharsVram->mBlock->mStart, size);
                    }
                    vramOffset += size;
                    size = 0;
                    pending = staging;
                }
                for (word = 0; word < 8; word++) {
                    size++;
                    staging[word] = tiles[framePart->mTileIndex].mData[tileWord];
                    tileWord += width;
                }
            }
        }
    }
    size <<= 2;
    DC_FlushRange(pending, size);
    if ((obj->mFlags & OBJ_FLAG_SUB_SCREEN) != 0) {
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GXS_LoadOBJ, pending,
                                      vramOffset + obj->mCharsVram->mBlock->mStart, size);
    } else {
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, pending,
                                      vramOffset + obj->mCharsVram->mBlock->mStart, size);
    }
}

static inline void WriteObjTileEntry(ObjEntry *entry, u32 x, u32 y, u32 attr2Bits, u32 attr0Bits, u32 flag2Set,
                                     u32 attrBits, u32 sizeBits, u32 tile, u32 palette, u32 matrixIndex) {
    if (attrBits == 0x100 || attrBits == 0x300) {
        entry->mAttr01 =
            attrBits | (sizeBits | ((matrixIndex << 25) | (y & 0xff) | (attr0Bits << 10) | (flag2Set << 12)) |
                        ((x & 0x1ff) << 16));
    } else {
        entry->mAttr01 =
            attrBits | (sizeBits | ((y & 0xff) | (attr0Bits << 10) | (flag2Set << 12)) | ((x & 0x1ff) << 16));
    }
    entry->mAttr2 = tile | (attr2Bits << 10) | (palette << 12);
}

// Writes a sprite entry for each part of the current frame, the parts' tiles following one another.
extern "C" void DrawObjTileParts(Obj *obj) {
    s32 tile;
    s32 palette;
    u32 paletteBase;
    ObjStreamPart *part;
    s32 matrixIndex;
    s32 partCount;
    ObjStreamFrame *frame;
    s32 sizeBits;
    s32 flag2Set;
    s32 width;
    s32 tileOffset;
    s32 attrBits;
    s32 i;
    s32 cellIndex;
    s32 height;
    ObjEntry *entry;

    cellIndex = obj->mAnim.mCellIndex;
    partCount = obj->mDesc->mCells->mFrames[cellIndex].mCount;
    switch (obj->mFlags & 2) {
        default:
            flag2Set = 1;
            break;
        case 0:
            flag2Set = 0;
            break;
    }
    matrixIndex = obj->mMatrixIndex;
    if (matrixIndex == -1) {
        matrixIndex = 0;
    }
    frame = &obj->mDesc->mCells->mFrames[cellIndex];
    tileOffset = 0;
    // In reverse order the tile offset starts past the last part and counts down.
    if ((obj->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
        for (i = 0; i < partCount; i++) {
            part = &frame->mParts[i];
            if (part->mSizeShiftT == 3) {
                height = 8;
            } else if (part->mSizeShiftT != 0) {
                height = part->mSizeShiftT << 1;
            } else {
                height = 1;
            }
            if (part->mSizeShiftS == 3) {
                width = 8;
            } else if (part->mSizeShiftS != 0) {
                width = part->mSizeShiftS << 1;
            } else {
                width = 1;
            }
            tileOffset += height * width;
        }
    }
    for (i = 0; i < partCount; i++) {
        if (obj->mPaletteVram == NULL) {
            paletteBase = 0;
        } else {
            paletteBase = obj->mPaletteVram->mEntry->mBlock->mStart / (obj->mPaletteVram->mEntry->mColorCount << 1);
        }
        entry = TakeObjOamEntry(obj);
        if ((obj->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            part = &frame->mParts[partCount - 1 - i];
        } else {
            part = &frame->mParts[i];
        }
        if (part->mSizeShiftT == 3) {
            height = 8;
        } else if (part->mSizeShiftT != 0) {
            height = part->mSizeShiftT << 1;
        } else {
            height = 1;
        }
        if (part->mSizeShiftS == 3) {
            width = 8;
        } else if (part->mSizeShiftS != 0) {
            width = part->mSizeShiftS << 1;
        } else {
            width = 1;
        }
        attrBits = *(u32 *) &obj->mAttrBits;
        // Without a rotation matrix the part's own flip bits apply.
        if (attrBits != 0x100 && attrBits != 0x300) {
            switch (part->mFlipBits & (OBJ_PART_FLIP_S | OBJ_PART_FLIP_T)) {
                case OBJ_PART_FLIP_S:
                    attrBits = 0x10000000;
                    break;
                case OBJ_PART_FLIP_T:
                    attrBits = 0x20000000;
                    break;
                case OBJ_PART_FLIP_S | OBJ_PART_FLIP_T:
                    attrBits = 0x30000000;
                    break;
                default:
                    attrBits = *(u32 *) &obj->mAttrBits;
                    break;
            }
        } else {
            attrBits = obj->mAttrBits;
        }
        if ((obj->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            tileOffset -= height * width;
        }
        palette = obj->mPaletteOffset + (paletteBase + ((u32) part->mPaletteByteOffset >> 5));
        tile = tileOffset + (obj->mCharsVram->mBlock->mStart >> 5);
        sizeBits = GetObjSizeBits(part->mSizeShiftS, part->mSizeShiftT);
        s32 partY = part->mY + obj->mY;
        s32 partX = part->mX + obj->mX;
        WriteObjTileEntry(entry, partX + (obj->mAnim.mOffsetX >> 8), partY + (obj->mAnim.mOffsetY >> 8), obj->mPriority,
                          obj->mAttr0Mode, flag2Set, attrBits, sizeBits, tile, palette, matrixIndex);
        if ((obj->mFlags & OBJ_FLAG_REVERSE_PARTS) == 0) {
            tileOffset += height * width;
        }
    }
}

// Writes the sprite entries of a frame whose parts come as ready attribute values.
extern "C" void DrawObjAttrParts(Obj *obj) {
    ObjPartAttr *part;
    s32 partCount;
    ObjEntry *entry;
    s16 x, y;
    s32 flag2Set, paletteBase, i, elementX, elementY, centerY, centerX;
    ObjMatrix *matrix;
    s32 cellIndex;
    s32 matrixIndex;
    u32 flags;
    s32 attrBits;
    u32 charsAddr;
    float adjustX, adjustY, zeroX, zeroY;
    u8 shape, size, attr0Bits;

    flags = obj->mFlags;
    cellIndex = obj->mAnim.mCellIndex;
    partCount = (*((ObjDescFrameView *) obj->mDesc)->mFrameTable)[cellIndex].mCount;
    switch (flags & 2) {
        default:
            flag2Set = 1;
            break;
        case 0:
            flag2Set = 0;
            break;
    }
    matrixIndex = obj->mMatrixIndex;
    if (matrixIndex == -1) {
        matrixIndex = 0;
    }
    part = (*((ObjDescFrameView *) obj->mDesc)->mFrameTable)[cellIndex].mParts;
    if (obj->mCharsVram != NULL) {
        charsAddr = obj->mCharsVram->mBlock->mStart;
    } else {
        charsAddr = 0;
    }
    if (obj->mPaletteVram == NULL) {
        paletteBase = 0;
    } else {
        paletteBase = obj->mPaletteVram->mEntry->mBlock->mStart / (obj->mPaletteVram->mEntry->mColorCount << 1);
    }
    if ((flags & OBJ_FLAG_REVERSE_PARTS) != 0) {
        part = (ObjPartAttr *) ((u16 *) part + (partCount - 1) * 3);
    }
    zeroX = 0;
    zeroY = 0;
    for (i = 0; i < partCount; i++) {
        entry = TakeObjOamEntry(obj);
        x = 0;
        y = x;
        // With a matrix each part's center follows the matrix scale, so the parts stay joined.
        if (obj->mMatrixIndex != -1) {
            matrix = &GetObjMgr(obj)->mOamBuffer[obj->mMatrixIndex];
            elementX = matrix->mEntries[0].mMatrixElement << 4;
            elementY = matrix->mEntries[3].mMatrixElement << 4;
            if ((part->mAttr0 & 0x80) != 0) {
                centerY = (part->mAttr0 & 0xff) - 0x100;
            } else {
                centerY = part->mAttr0 & 0xff;
            }
            if ((part->mAttr1 & 0x100) != 0) {
                centerX = (part->mAttr1 & 0x1ff) - 0x200;
            } else {
                centerX = part->mAttr1 & 0x1ff;
            }
            shape = (part->mAttr0 & 0xc000) >> 14;
            size = (part->mAttr1 & 0xc000) >> 14;
            centerX = centerX + (gObjWidths[shape][size] >> 1);
            centerY = centerY + (gObjHeights[shape][size] >> 1);
            if (centerX != 0) {
                adjustX = (centerX * (elementX - 0x1000)) / (float) elementX;
                if (adjustX >= zeroX) {
                    x = 1.0f + adjustX;
                } else {
                    x = adjustX - 1.0f;
                }
            }
            if (centerY != 0) {
                adjustY = (centerY * (elementY - 0x1000)) / (float) elementY;
                if (adjustY >= zeroY) {
                    y = 1.0f + adjustY;
                } else {
                    y = adjustY - 1.0f;
                }
            }
        }
        s32 partY = obj->mY + ((part->mAttr0 & 0xff) - y);
        entry->mAttr0 = (part->mAttr0 & 0xff00) | ((partY + (obj->mAnim.mOffsetY >> 8)) & 0xff);
        s32 partX = obj->mX + ((part->mAttr1 & 0x1ff) - x);
        entry->mAttr1 = (part->mAttr1 & 0xfe00) | ((partX + (obj->mAnim.mOffsetX >> 8)) & 0x1ff);
        entry->mAttr2 = part->mAttr2 & 0xf3ff;
        entry->mAttr2 += (charsAddr >> 5) | ((paletteBase + obj->mPaletteOffset) << 12);
        if ((obj->mFlags & OBJ_FLAG_REVERSE_PARTS) != 0) {
            part--;
        } else {
            part++;
        }
        if (flag2Set != 0) {
            entry->mAttr01 |= 0x1000;
        } else {
            entry->mAttr01 &= ~0x1000;
        }
        entry->mAttr2 = (entry->mAttr2 & ~0xc00) | (obj->mPriority << 10);
        attr0Bits = obj->mAttr0Mode;
        if (attr0Bits != 0) {
            entry->mAttr01 = (entry->mAttr01 & ~0xc00) | (attr0Bits << 10);
        }
        if (*(u32 *) &obj->mAttrBits == 0x100 || *(u32 *) &obj->mAttrBits == 0x300) {
            attrBits = obj->mAttrBits;
            if (attrBits != 0x100 && attrBits != 0x300) {
                entry->mAttr01 = (entry->mAttr01 & 0xc1fffcff) | attrBits;
            } else {
                entry->mAttr01 = ((entry->mAttr01 & 0xc1fffcff) | attrBits) | (matrixIndex << 25);
            }
        }
    }
}
