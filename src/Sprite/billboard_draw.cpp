#include "registers.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/billboard_palette.h"
#include "Graphics/texture_vram.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Sprite/billboard_anim_restart.h"
#include "Script/script_commands.h"
#include "Sprite/obj.h"
#include "Graphics/geometry_commands.h"

#pragma thumb off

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
