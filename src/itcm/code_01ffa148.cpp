#include "main/code_02095d48.h"
#include "itcm/code_01ffa148.h"
#include "registers.h"
#include "main/code_020415d8.h"
#include "main/code_02091280.h"
#include "main/code_0203f27c.h"
#include "main/code_020295fc.h"
#include "main/code_0202ac88.h"
#include "main/code_02029284.h"
#include "main/code_02029c5c.h"
#include "main/code_0202ac08.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "main/code_020b6508.h"
#include "main/code_02001afc.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"

#include "main/code_020621d8.h"
#include "main/code_02021cc0.h"
#include "main/code_02048acc.h"
#include "main/code_020b132c.h"
#include "main/code_0206facc.h"
#include "main/code_0204307c.h"
#include "main/code_02003260.h"
#include "fixed_arctangent.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02047210.h"

#pragma thumb off

const s32 gDiscAlphaCycle[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0,
};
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

// Draws the pulsing disc at a Pokemon while its capture ring or shrink ring is visible.
extern "C" void DrawPokemonDisc(Pokemon *pokemon) {
    Vec3 *position;
    s32 posZ, offsetY, posY;
    s32 radius, angle, color, segment, negRadius, tableIndex;
    s32 discY;

    if (pokemon->mCaptureRingVisible != 0 || pokemon->mShrinkRingVisible != 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        position = pokemon->GetPosition();
        posZ = position->z;
        posY = position->y;
        offsetY = pokemon->mRecord->mDrawParams->mRingHeight;
        discY = posY + (offsetY << 9);
        reg_G3_MTX_TRANS = position->x;
        reg_G3_MTX_TRANS = discY;
        reg_G3_MTX_TRANS = posZ;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x120000c0 | ((gDiscAlphaCycle[pokemon->mUpdateFrames & 15] * 2 + 4) << 16);
        radius = (pokemon->mRecord->mDrawParams->mRingRadius << 9) * pokemon->mRingScale >> 12;
        angle = 0;
        if (pokemon->IsCaptured() != FALSE) {
            color = 0x421f;
        } else if (pokemon->mShrinkRingVisible == 0) {
            color = 0x3ff;
        } else {
            color = 0x7e10;
        }
        reg_G3_BEGIN_VTXS = 0;
        negRadius = -radius;
        // Each slice is a triangle shading from a white center to the rim color.
        for (segment = 0; segment < 32; segment++) {
            reg_G3_COLOR = 0x7fff;
            tableIndex = ((angle & 0xffff) >> 4) * 2;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_COLOR = color;
            angle += 0x800;
            reg_G3_VTX_XY = PACK_HALFWORDS(negRadius * gSinCosTable[tableIndex] * 16 >> 16,
                                           radius * gSinCosTable[tableIndex + 1] * 16 >> 16);
            tableIndex = ((angle & 0xffff) >> 4) * 2;
            reg_G3_VTX_XY = PACK_HALFWORDS(negRadius * gSinCosTable[tableIndex] * 16 >> 16,
                                           radius * gSinCosTable[tableIndex + 1] * 16 >> 16);
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

struct Unk01ffb1d4A {
    s32 mWords[3];
};
extern "C" void DrawPokemonShadow(Pokemon *pokemon) {
    Vec3 position;
    s32 offsetX, offsetZ;

    if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 && pokemon->mHiddenInObject == 0) {
        *(Unk01ffb1d4A *) &position = *(Unk01ffb1d4A *) pokemon->GetPosition();
        offsetX = pokemon->mRecord->mDrawParams->mShadowOffsetX;
        offsetZ = pokemon->mRecord->mDrawParams->mShadowOffsetZ;
        if (pokemon->GetFacing() >= 2) {
            offsetX = -offsetX;
        }
        offsetX += pokemon->mAnim.mOffsetX >> 8;
        position.y = 0;
        position.x += offsetX << 9;
        position.z += offsetZ << 9;
        pokemon->mShadow.mPosition = position;
        DrawShadowQuad(&pokemon->mShadow);
    }
}

// Gathers one frame's tiles in the staging buffer and queues their copy into OBJ video memory.
extern "C" void QueueObjFrameChars(Obj *obj, s32 frameIndex) {
    ObjDescStreamView *desc;
    ObjStreamFrame *frame;
    ObjStreamTiles *tiles;
    u32 *pending;
    s32 size, vramOffset, part, partCount;
    ObjStreamPart *framePart;
    s32 height, width, row, column, tileWord;
    u32 *staging;
    s32 rowStart, word;

    desc = (ObjDescStreamView *) obj->mDesc;
    pending = NULL;
    size = 0;
    vramOffset = 0;
    frame = *desc->mFrameTable + frameIndex;
    tiles = *desc->mTiles;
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
                        QueueCallFourArgs(gCallQueue, QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GXS_LoadOBJ, (s32) pending,
                                          vramOffset + obj->mCharsVram->mBlock->mStart, size);
                    } else {
                        QueueCallFourArgs(gCallQueue, QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GX_LoadOBJ, (s32) pending,
                                          vramOffset + obj->mCharsVram->mBlock->mStart, size);
                    }
                    vramOffset += size;
                    size = 0;
                    pending = staging;
                }
                for (word = 0; word < 8; word++) {
                    size++;
                    staging[word] = tiles[framePart->mTileIndex].mWords[tileWord];
                    tileWord += width;
                }
            }
        }
    }
    size <<= 2;
    DC_FlushRange(pending, size);
    if ((obj->mFlags & OBJ_FLAG_SUB_SCREEN) != 0) {
        QueueCallFourArgs(gCallQueue, QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GXS_LoadOBJ, (s32) pending,
                          vramOffset + obj->mCharsVram->mBlock->mStart, size);
    } else {
        QueueCallFourArgs(gCallQueue, QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GX_LoadOBJ, (s32) pending,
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
    partCount = (*((ObjDescStreamView *) obj->mDesc)->mFrameTable)[cellIndex].mCount;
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
    frame = &(*((ObjDescStreamView *) obj->mDesc)->mFrameTable)[cellIndex];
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
            switch (part->mFlipBits & 3) {
                case 1:
                    attrBits = 0x10000000;
                    break;
                case 2:
                    attrBits = 0x20000000;
                    break;
                case 3:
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
                          obj->mUnk_2e, flag2Set, attrBits, sizeBits, tile, palette, matrixIndex);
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
                adjustX = (float) (centerX * (elementX - 0x1000)) / (float) elementX;
                if (adjustX >= zeroX) {
                    x = 1.0f + adjustX;
                } else {
                    x = adjustX - 1.0f;
                }
            }
            if (centerY != 0) {
                adjustY = (float) (centerY * (elementY - 0x1000)) / (float) elementY;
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
        attr0Bits = obj->mUnk_2e;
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

// Whether two segments cross; on one level or upright line, also when the second has an end inside the first.
extern "C" BOOL DoesSegmentCross(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY,
                                 s32 otherEndX, s32 otherEndY) {
    s32 deltaX;
    s32 deltaY;
    s32 toStartX;
    s32 toStartY;
    s32 toEndX;
    s32 toEndY;
    s32 sideOrMin;
    s32 sideOrMax;
    s32 otherStartSide;

    deltaX = endX - startX;
    deltaY = endY - startY;
    if (deltaX == 0 && deltaY == 0) {
        return FALSE;
    }
    toStartY = otherStartY - startY;
    toStartX = otherStartX - startX;
    toEndX = otherEndX - endX;
    toEndY = otherEndY - endY;
    sideOrMin = deltaX * toStartY - deltaY * toStartX;
    sideOrMax = deltaX * toEndY - deltaY * toEndX;
    sideOrMax = sideOrMax < 0 ? -1 : 1;
    otherStartSide = sideOrMin < 0 ? -1 : 1;
    if (otherStartSide != sideOrMax) {
        s32 endToStartX, endToStartY, otherDeltaX, otherDeltaY;

        endToStartX = otherStartX - endX;
        endToStartY = otherStartY - endY;
        otherDeltaX = otherEndX - otherStartX;
        otherDeltaY = otherEndY - otherStartY;
        if (otherDeltaX == 0 && otherDeltaY == 0) {
            return FALSE;
        }
        sideOrMin = otherDeltaX * toStartY - otherDeltaY * toStartX;
        sideOrMax = otherDeltaX * endToStartY - otherDeltaY * endToStartX;
        sideOrMax = sideOrMax < 0 ? -1 : 1;
        sideOrMin = sideOrMin < 0 ? -1 : 1;
        if (sideOrMin != sideOrMax) {
            return TRUE;
        }
    } else if (deltaY == 0 && toStartY == 0 && toEndY == 0) {
        if (startX < endX) {
            sideOrMin = startX;
            sideOrMax = endX;
        } else {
            sideOrMin = endX;
            sideOrMax = startX;
        }
        if ((otherStartX > sideOrMin && otherStartX < sideOrMax) || (otherEndX > sideOrMin && otherEndX < sideOrMax)) {
            return TRUE;
        }
    } else if (deltaX == 0 && toStartX == 0 && toEndX == 0) {
        if (startY < endY) {
            sideOrMin = startY;
            sideOrMax = endY;
        } else {
            sideOrMin = endY;
            sideOrMax = startY;
        }
        if ((otherStartY > sideOrMin && otherStartY < sideOrMax) || (otherEndY > sideOrMin && otherEndY < sideOrMax)) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" BOOL ComputeLineCrossPoint(s32 startX, s32 startY, s32 endX, s32 endY, s32 otherStartX, s32 otherStartY,
                                      s32 otherEndX, s32 otherEndY, s32 *outX, s32 *outY) {
    s32 deltaX, deltaY, otherDeltaX, otherDeltaY, toStartX, toStartY, unitY, unitX, distance;

    deltaX = endX - startX;
    deltaY = endY - startY;
    otherDeltaX = otherEndX - otherStartX;
    otherDeltaY = otherEndY - otherStartY;
    toStartX = otherStartX - startX;
    toStartY = otherStartY - startY;
    if (deltaX == 0 && deltaY == 0) {
        return FALSE;
    }
    if (otherDeltaX == 0 && otherDeltaY == 0) {
        return FALSE;
    }
    unitY = otherDeltaY << 12;
    unitX = otherDeltaX << 12;
    distance = FX_Sqrt(MUL_FIXED12_ROUNDED(unitX, unitX) + MUL_FIXED12_ROUNDED(unitY, unitY));
    unitX = DivideFixed(unitX, distance);
    unitY = DivideFixed(unitY, distance);
    distance = DivideFixed(MUL_FIXED12_ROUNDED(deltaY << 12, toStartX << 12) -
                               MUL_FIXED12_ROUNDED(deltaX << 12, toStartY << 12),
                           MUL_FIXED12_ROUNDED(deltaX << 12, unitY) - MUL_FIXED12_ROUNDED(deltaY << 12, unitX));
    *outX = otherStartX + (MUL_FIXED12_ROUNDED(unitX, distance) >> 12);
    *outY = otherStartY + (MUL_FIXED12_ROUNDED(unitY, distance) >> 12);
    return TRUE;
}

static inline Vec3 GetParticleViewOrigin() {
    Vec3 zeroVec;
    if (gMapMgr->mCurrentMap != NULL) {
        return gMapMgr->mCurrentMap->mOrigin;
    }
    zeroVec.z = 0;
    zeroVec.y = 0;
    zeroVec.x = 0;
    return zeroVec;
}

// Sends particles from a newly drawn loop toward the Pokemon inside it.
extern "C" void SpawnLoopEffects(CaptureLine *line, Pokemon *pokemon) {
    Vec3 pokemonPos, destPos;
    Vec3 *worldPos;
    u8 particleKind;
    s32 stepX, stepY;
    s16 particleX, particleY;
    s32 offsetX, offsetY;
    s32 distance;
    s32 loopIndex, viewX, viewY, walkedLength, k, startSpawnLength, segmentEnd, currentLength, nextSpawnLength,
        currentX, currentY, segmentAngle, offsetAngle;
    s16 pokemonX, pokemonY, x, y;
    s32 deltaX, deltaY;
    s32 originX, originZ;
    s32 destX, destY;

    loopIndex = line->mLoopIndex;
    particleKind = pokemon->IgnoresLoops() == 1 ? 8 : 7;
    const Vec3 &viewOrigin = GetParticleViewOrigin();
    originX = viewOrigin.x;
    originZ = viewOrigin.z;
    worldPos = pokemon->GetShapePosition();
    pokemonPos.x = worldPos->x;
    pokemonPos.y = worldPos->y;
    pokemonPos.z = worldPos->z;
    viewX = ((pokemonPos.x - originX - 0x1000) >> 9) - 0x80;
    viewY = ((pokemonPos.z - pokemonPos.y - originZ - 0x600) >> 9) - 0x60;
    pokemonX = viewX << 5;
    pokemonY = viewY << 5;
    walkedLength = 0;
    startSpawnLength = 0x10000;
    // One particle for every 16 pixels of the loop's length.
    for (k = 1; k <= line->mLoops[loopIndex].mPointCount; k++) {
        segmentEnd = walkedLength + line->mLoopPoints[loopIndex][k].mLength;
        if (segmentEnd >= 0x10000) {
            x = (line->mLoopPoints[loopIndex][k - 1].mSignedX - 0x80) << 5;
            y = (line->mLoopPoints[loopIndex][k - 1].mSignedY - 0x60) << 5;
            deltaX = x - (s16) ((line->mLoopPoints[loopIndex][k].mSignedX - 0x80) << 5);
            deltaY = y - (s16) ((line->mLoopPoints[loopIndex][k].mSignedY - 0x60) << 5);
            currentLength = walkedLength;
            walkedLength = segmentEnd;
            nextSpawnLength = startSpawnLength;
            currentX = x << 12;
            currentY = y << 12;
            segmentAngle = FX_Atan2Idx(deltaX, deltaY) >> 4;
            stepX = -(gSinCosTable[segmentAngle * 2] << 5);
            stepY = -(gSinCosTable[segmentAngle * 2 + 1] << 5);
            while (currentLength <= segmentEnd) {
                currentLength += 0x1000;
                currentX += stepX;
                currentY += stepY;
                if (currentLength >= nextSpawnLength) {
                    particleX = currentX >> 12;
                    particleY = currentY >> 12;
                    walkedLength -= 0x10000;
                    offsetX = particleX - pokemonX;
                    offsetY = particleY - pokemonY;
                    nextSpawnLength += 0x10000;
                    distance = (u16) (FX_Sqrt((offsetX * offsetX + offsetY * offsetY) << 2) << 4 >> 16);
                    offsetAngle = FX_Atan2Idx(offsetX, offsetY) >> 4;
                    if (SpawnLineParticle(line, particleKind, particleX, particleY,
                                          -(gSinCosTable[offsetAngle * 2] >> 5),
                                          -(gSinCosTable[offsetAngle * 2 + 1] >> 5), distance >> 2) == -1) {
                        break;
                    }
                }
            }
        } else {
            walkedLength = segmentEnd;
        }
    }
    // A Pokemon that counts loops also sends a flying effect to the HP gauge.
    if (pokemon->IgnoresLoops() == 0) {
        GetHpGaugeDiskPosition(&gMenuMgr->mHpGauge, &destX, &destY);
        destX = originX + ((destX + 8) << 9);
        destY = originZ + ((destY + 3) << 9);
        SetVec(&destPos, destX, 0, destY);
        line->mFlyingEffects.StartNextEffect(&pokemonPos, &destPos);
    }
}
