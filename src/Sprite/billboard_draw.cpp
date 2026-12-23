#include "Sprite/billboard_draw.h"
#include "Sprite/anim_command_runner.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/obj.h"
#include "Math/hardware_divide.h"
#include "Graphics/call_queue.h"
#include "Graphics/texture_vram.h"
#include "Graphics/vram_upload.h"
#include "Math/vector_math.h"
#include "Camera/map_camera.h"
#include "Collision/map_collision.h"
#include "Map/map_access_queries.h"
#include "Player/player.h"
#include "Yakumono/yakumono_reactions.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "cache_flush_and_invalidate.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "registers.h"
#include "Character/character_mgr.h"
#include "Map/map_params.h"
#include "Map/map.h"
#include "Graphics/shadow_settings.h"
#include "Yakumono/yakumono.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Mode/mode_mgr.h"
#include "types.h"
#include "Sprite/billboard.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Script/script_commands.h"
#include "Graphics/geometry_commands.h"

#pragma thumb off

// Steps a fade one frame, blending color and alpha from start to end; FALSE when none is running.
BOOL AdvanceColorFade(ColorFade *fade) {
    s32 startRed;
    s32 red;
    s32 startGreen;
    s32 startBlue;
    s32 ratio;
    s32 alphaDelta;
    s32 startColor;
    s32 blue;
    s32 alpha;
    s32 remaining;
    s32 startAlpha;
    s32 total;
    s32 endColor;
    s32 green;

    remaining = fade->mFadeTimer;
    if (remaining > 0) {
        total = fade->mFadeFrameCount;
        // The blend factor has 14 fraction bits and comes from the hardware divider.
        StartDivide(0x4000, total);
        startColor = fade->mStartColor;
        startAlpha = fade->mStartAlpha;
        alphaDelta = fade->mEndAlpha - startAlpha;
        startRed = startColor & 0x1f;
        startGreen = (startColor & 0x3e0) >> 5;
        startBlue = (startColor & 0x7c00) >> 10;
        endColor = fade->mEndColor;
        ratio = (total - remaining) * GetDivideQuotient();
        s32 redDelta = (endColor & 0x1f) - startRed;
        s32 greenDelta = ((endColor & 0x3e0) >> 5) - startGreen;
        s32 blueDelta = ((endColor & 0x7c00) >> 10) - startBlue;
        red = startRed + ((redDelta * ratio) >> 14);
        green = startGreen + ((greenDelta * ratio) >> 14);
        blue = startBlue + ((blueDelta * ratio) >> 14);
        alpha = startAlpha + ((alphaDelta * ratio) >> 14);
        if (red > 31) {
            red = 31;
        } else if (red < 0) {
            red = 0;
        }
        if (green > 31) {
            green = 31;
        } else if (green < 0) {
            green = 0;
        }
        if (blue > 31) {
            blue = 31;
        } else if (blue < 0) {
            blue = 0;
        }
        if (alpha > 31) {
            alpha = 31;
        } else if (alpha < 0) {
            alpha = 0;
        }
        fade->mColor = red | (green << 5) | (blue << 10);
        fade->mAlpha = alpha;
        fade->mFadeTimer = fade->mFadeTimer - 1;
        if (fade->mFadeTimer == 0) {
            fade->mColor = fade->mEndColor;
            fade->mAlpha = fade->mEndAlpha;
        }
        return TRUE;
    }
    return FALSE;
}

// Builds a whitened or tinted copy of a sprite's palette and uploads it; FALSE when neither is on.
BOOL BlendBillboardPalette(PaletteBlend *palette, ObjDescEntry *data) {
    BOOL hasWhite;
    BOOL hasTint;
    s32 whiteRed;
    s32 tintRed;
    s32 whiteGreen;
    s32 whiteBlue;
    s32 tintGreen;
    s32 tintBlue;
    s32 tintWeight;
    u16 *dest;
    s32 value;
    s32 i;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;
    u16 *source;
    u32 size;
    hasWhite = palette->mWhiteWeights != 0;
    hasTint = palette->mTintWeight != 0;
    if (hasWhite == 0 && hasTint == 0) {
        ReleaseTextureVram(&palette->mVram);
        return FALSE;
    }
    if (hasWhite != 0) {
        // Whitening weights are per channel; the tint mixes toward one colour.
        whiteRed = FX_DivS32((palette->mWhiteWeights & 0x1f) << 14, 31);
        whiteGreen = FX_DivS32((palette->mWhiteWeights & 0x3e0) >> 5 << 14, 31);
        whiteBlue = FX_DivS32((palette->mWhiteWeights & 0x7c00) >> 10 << 14, 31);
    }
    if (hasTint != 0) {
        value = palette->mTintColor;
        tintGreen = (value & 0x3e0) >> 5;
        tintRed = value & 0x1f;
        tintBlue = (value & 0x7c00) >> 10;
        tintWeight = FX_DivS32(palette->mTintWeight << 14, 31);
    }
    size = data->mPalette->mSize;
    value = size >> 1;
    dest = palette->mColors;
    source = data->mPalette->mColors;
    // Separate loops for whitening alone, tint alone and both.
    if (hasTint == 0) {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((31 - red) * whiteRed >> 14);
            green = green + ((31 - green) * whiteGreen >> 14);
            blue = blue + ((31 - blue) * whiteBlue >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }

    } else if (hasWhite == 0) {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((tintRed - red) * tintWeight >> 14);
            green = green + ((tintGreen - green) * tintWeight >> 14);
            blue = blue + ((tintBlue - blue) * tintWeight >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }

    } else {
        for (i = 0; i < value; i++) {
            color = *(source++);
            red = color & 0x1f;
            green = (color & 0x3e0) >> 5;
            blue = (color & 0x7c00) >> 10;
            red = red + ((31 - red) * whiteRed >> 14);
            green = green + ((31 - green) * whiteGreen >> 14);
            blue = blue + ((31 - blue) * whiteBlue >> 14);
            red = red + ((tintRed - red) * tintWeight >> 14);
            green = green + ((tintGreen - green) * tintWeight >> 14);
            blue = blue + ((tintBlue - blue) * tintWeight >> 14);
            if (red > 31) {
                red = 31;
            } else if (red < 0) {
                red = 0;
            }
            if (green > 31) {
                green = 31;
            } else if (green < 0) {
                green = 0;
            }
            if (blue > 31) {
                blue = 31;
            } else if (blue < 0) {
                blue = 0;
            }
            *(dest++) = red | green << 5 | blue << 10;
        }
    }
    DC_FlushRange(palette->mColors, data->mPalette->mSize);
    if (GetVramPaletteOffset(&palette->mVram) == 0) {
        AllocTextureVram(&palette->mVram, 0, data->mPalette->mSize);
    }
    UploadVramPalette(&palette->mVram, palette->mColors, data->mPalette->mSize);
    return TRUE;
}

// Draws the sorted objects in order and empties the list.
void ZSortCamera::ReleaseView() {
    ZSort *next;
    s32 posX;
    s32 leftBound;
    s32 rightBound;
    s32 polygonId;
    s32 rightId;
    s32 leftId;
    s32 middleId;
    ZSort *entry;
    s32 k;

    StartDivide(gZSortMinX + gZSortMaxX, 3);
    ClearPolygonAttr(&mCurrentPolygonAttr);
    leftBound = GetDivideQuotient();
    rightBound = leftBound * 2;
    rightId = 23;
    leftId = 23;
    middleId = 63;
    entry = gZSortHead;
    while (entry != NULL) {
        polygonId = entry->mPolygonId;
        if (polygonId == -1) {
            posX = entry->GetPosition()->x;
            if (posX > rightBound) {
                polygonId = rightId;
                rightId++;
                if (rightId == 64) {
                    rightId = 63;
                }
            } else if (posX < leftBound) {
                polygonId = leftId;
                leftId++;
                if (leftId == 64) {
                    leftId = 63;
                }
            } else {
                polygonId = middleId;
                middleId--;
                if (middleId < 23) {
                    middleId = 23;
                }
            }
        }
        WritePolygonAttr(&mCurrentPolygonAttr, &entry->mAttr, polygonId);
        entry->Draw();
        next = entry->mNext;
        entry->mNext = NULL;
        entry->mPrev = NULL;
        entry = next;
    }
    gZSortHead = NULL;
    reg_G3_MTX_POP = 1;
}

void AdvanceBillboardAnim(Billboard *billboard) {
    s32 cell;

    if (billboard->mData == NULL) {
        return;
    }
    billboard->mDrawFlags = billboard->mDrawFlags | BILLBOARD_FLAG_PALETTE_DIRTY;
    if (billboard->mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS) {
        AdvanceAnim(&billboard->mAnim, billboard->mData, &billboard->mOffsetVelocityX, &billboard->mOffsetAccelerationX,
                    FALSE);
        cell = billboard->mAnim.mCellIndex;
        if ((billboard->mDrawFlags & BILLBOARD_FLAG_CHARS_DIRTY) != 0 || billboard->mLoadedCell != cell) {
            QueueBillboardCellLoad(billboard, cell);
            billboard->mLoadedCell = cell;
        }
    } else {
        AdvanceAnim(&billboard->mAnim, billboard->mData, &billboard->mOffsetVelocityX, &billboard->mOffsetAccelerationX,
                    FALSE);
    }
    billboard->mDrawFlags = billboard->mDrawFlags & ~BILLBOARD_FLAG_CHARS_DIRTY;
    billboard->mDrawFlags = billboard->mDrawFlags | BILLBOARD_FLAG_ANIM_ADVANCED;
}

void QueueBillboardCellLoad(Billboard *billboard, u32 cell) {
    s32 loadedSize;
    ObjStreamPart *parts;
    u32 partCount;
    s32 texAddress;
    u32 i;
    u32 size;
    u32 irqMask;
    TexturePiece *texture;

    parts = billboard->mCells[cell].mParts;
    loadedSize = 0;
    texAddress = GetVramTextureOffset(&billboard->mTexture);
    partCount = billboard->mCells[cell].mCount;
    irqMask = reg_OS_IE;
    OS_SetIrqMask(irqMask & ~1);
    gCallQueue->QueueCall(QUEUED_CALL_START_TEXTURE_UPLOAD);
    for (i = 0; i < partCount; i++) {
        texture = &billboard->mTexturePieces[parts[i].mTileIndex];
        size = texture->mSize;
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE, billboard->mTexturePieces[parts[i].mTileIndex].mData,
                                       texAddress + loadedSize, size);
        loadedSize += size;
    }
    gCallQueue->QueueCall(QUEUED_CALL_FINISH_TEXTURE_UPLOAD);
    OS_SetIrqMask(irqMask);
}

enum TexParamBit {
    TEX_PARAM_BIT_CLEAR,
    TEX_PARAM_BIT_SET,
};

static inline s32 GetBillboardStreamBit(const Billboard *billboard) {
    return billboard->mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS;
}

// Draws one sprite as textured quads, one for each part of the current animation cell.
void Billboard::Draw() {
    TexParamBit texParamBit;
    u32 texAddress, paletteAddress;
    ObjStreamPart *parts;
    s32 partCount, reverseOffset, texOffset, i, texFarS, texEndS, texFarT, texEndT, quadWidth, quadHeight;

    if (mData == NULL) {
        return;
    }
    if ((mDrawFlags & BILLBOARD_FLAG_HIDDEN) != 0 || (mDrawFlags & BILLBOARD_FLAG_HIDDEN_AS_OTHER) != 0) {
        return;
    }
    if ((mDrawFlags & BILLBOARD_FLAG_ANIM_ADVANCED) == 0) {
        AdvanceBillboardAnim(this);
    }
    UpdateBillboardPalette(this);
    texAddress = GetVramTextureOffset(&mTexture);
    paletteAddress = mPaletteOverride;
    if (paletteAddress == 0) {
        paletteAddress = GetVramPaletteOffset(&mPaletteBlend.mVram);
    }
    if (paletteAddress == 0) {
        paletteAddress = GetVramPaletteOffset(&mTexture);
    }
    if (texAddress == 0 || paletteAddress == 0) {
        return;
    }
    Vec3 position = mBillboardPos;
    texParamBit = (mDrawFlags & 0x20) ? TEX_PARAM_BIT_CLEAR : TEX_PARAM_BIT_SET;
    reg_G3_COLOR = mColor;
    parts = mCells[mAnim.mCellIndex].mParts;
    partCount = mCells[mAnim.mCellIndex].mCount;
    // With the parts drawn in reverse, find where the last part's texture starts.
    if ((mDrawFlags & BILLBOARD_FLAG_REVERSE_PARTS) != 0) {
        reverseOffset = 0;
        for (i = 0; i < partCount - 1; i++) {
            if (GetBillboardStreamBit(this) != 0) {
                reverseOffset += mTexturePieces[parts[i].mTileIndex].mSize;
            }
        }
    }
    texOffset = 0;
    for (i = 0; i < partCount; i++) {
        s32 j = (mDrawFlags & BILLBOARD_FLAG_REVERSE_PARTS) != 0 ? partCount - i - 1 : i;
        ObjStreamPart *part;
        // Parts either share one running texture stream or each have their own fixed place.
        if ((mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS) != 0) {
            if ((mDrawFlags & BILLBOARD_FLAG_REVERSE_PARTS) != 0) {
                texOffset = reverseOffset;
                if (j > 0) {
                    reverseOffset -= mTexturePieces[parts[j - 1].mTileIndex].mSize;
                }
            }
            part = &parts[j];
            reg_G3_TEXIMAGE_PARAM =
                (texParamBit << 29) | (((texAddress + texOffset) >> 3) | 0x4c000000 | (part->mSizeShiftS << 20) |
                                       (part->mSizeShiftT << 23) | 0xf0000);
            texOffset += mTexturePieces[part->mTileIndex].mSize;
        } else {
            part = &parts[j];
            texOffset = mTexturePieces[part->mTileIndex].mOffset;
            reg_G3_TEXIMAGE_PARAM =
                (texParamBit << 29) | (((texAddress + texOffset) >> 3) | 0x4c000000 | (part->mSizeShiftS << 20) |
                                       (part->mSizeShiftT << 23) | 0xf0000);
        }
        // Each quad takes its size from the part's shape and its own place; flip bits mirror the texture.
        reg_G3_TEXPLTT_BASE = (paletteAddress + part->mPaletteByteOffset + (mPaletteRow << 5)) >> 4;
        texFarS = 0;
        texFarT = 0;
        s32 angleIndex = (mAngle & 0xffff) >> 4;
        s16 *sinCos = gSinCosTable;
        s32 cosAngle = sinCos[angleIndex * 2 + 1];
        s32 sinAngle = sinCos[angleIndex * 2];
        texEndS = (8 << part->mSizeShiftS) << 12;
        texEndT = (8 << part->mSizeShiftT) << 12;
        s32 doubleT = (part->mFlipBits & OBJ_PART_FLIP_T) ? FALSE : TRUE;
        if ((part->mFlipBits & OBJ_PART_FLIP_S) == 0) {
            texFarS = texEndS;
            texEndS <<= 1;
            if (cosAngle <= sinAngle) {
                texFarS += 0x1000;
                texEndS += 0x1000;
            }
        }
        if (doubleT != 0) {
            texFarT = texEndT;
            texEndT <<= 1;
            if (cosAngle <= -sinAngle) {
                texFarT += 0x1000;
                texEndT += 0x1000;
            }
        }
        quadWidth = ((0x1000 << part->mSizeShiftS) << 12) >> 16;
        quadHeight = (-(0x1000 << part->mSizeShiftT) << 12) >> 16;
        texFarT -= 0x1000;
        texEndT -= 0x1000;
        s32 partX = (part->mX + (mAnim.mOffsetX >> 8)) << 5;
        s32 partY = (part->mY + (mAnim.mOffsetY >> 8)) << 5;
        // Cut off what lies below the clip line.
        if ((mDrawFlags & BILLBOARD_FLAG_CLIPPED) != 0) {
            s32 clipHeight = mClipHeight;
            if ((partY >> 5) >= -clipHeight) {
                continue;
            }
            if (((quadHeight - partY) >> 5) < clipHeight) {
                texFarT += (-(partY + quadHeight) << 7) - (clipHeight << 12) + 0x1000;
                quadHeight = (s16) (partY + (clipHeight << 5));
                texEndT += 0x1000;
            }
        }
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        s32 shiftX = MUL_FIXED12_ROUNDED(partX, mScale.x);
        s32 shiftY = MUL_FIXED12_ROUNDED(partY, mScale.y);
        // A rotated sprite turns about its pivot.
        if (mAngle == 0) {
            WriteTranslation(position.x + shiftX, position.y - shiftY, position.z);
        } else {
            WriteTranslation(mBillboardPos.x + mPivotX, mBillboardPos.y - mPivotY, mBillboardPos.z);
            G3_RotZ(sinAngle, cosAngle);
            WriteTranslation(shiftX - mPivotX, mPivotY - shiftY, 0);
        }
        s32 topT = (texEndT << 8) >> 16;
        s32 nearS = ((texEndS - 0x1000) << 8) >> 16;
        s32 bottomT = (texFarT << 8) >> 16;
        s32 bottomY = (s16) (quadHeight - 8);
        s32 farS = ((texFarS - 0x1000) << 8) >> 16;
        reg_G3_MTX_MODE = 1;
        WriteTranslation(-16, 16, 0);
        WriteScale(mScale.x, mScale.y, mScale.z);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = PACK_HALFWORDS(nearS, topT);
        reg_G3_VTX_10 = 0;
        reg_G3_TEXCOORD = PACK_HALFWORDS(nearS, bottomT);
        reg_G3_VTX_XY = (u16) bottomY << 16;
        reg_G3_TEXCOORD = PACK_HALFWORDS(farS, bottomT);
        reg_G3_VTX_XY = PACK_HALFWORDS(quadWidth, bottomY);
        reg_G3_TEXCOORD = PACK_HALFWORDS(farS, topT);
        reg_G3_VTX_XY = (u16) quadWidth;
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

#pragma thumb on
