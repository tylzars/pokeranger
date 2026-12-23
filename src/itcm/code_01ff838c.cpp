#include "registers.h"
#include "main/code_01ff8000.h"
#include "main/code_02006fd0.h"
#include "main/code_020b62ac.h"
#include "code_020c39b8.h"
#include "main/code_02007048.h"
#include "main/code_0209b2f0.h"
#include "main/code_020295fc.h"

#pragma thumb off

enum TexParamBit {
    TEX_PARAM_BIT_CLEAR,
    TEX_PARAM_BIT_SET,
};

static inline void WriteBillboardTranslation(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void WriteBillboardScale(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

static inline s32 GetBillboardStreamBit(const Billboard *billboard) {
    return billboard->mDrawFlags & 0x10;
}

void Billboard::Draw() {
    TexParamBit texParamBit;
    s32 texAddress, paletteAddress;
    ObjStreamPart *parts;
    s32 partCount, reverseOffset, texOffset, i, texFarS, texEndS, texFarT, texEndT, quadWidth, quadHeight;

    if (mData == NULL) {
        return;
    }
    if ((mDrawFlags & 1) != 0 || (mDrawFlags & 0x200) != 0) {
        return;
    }
    if ((mDrawFlags & 0x80) == 0) {
        AdvanceBillboardAnim(this);
    }
    UpdateBillboardPalette(this);
    texAddress = GetVramTextureOffset(&mTexture);
    paletteAddress = mPaletteOverride;
    if (paletteAddress == 0) {
        paletteAddress = GetVramPaletteOffset(&mPaletteBlend);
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
    parts = (ObjStreamPart *) mCells[mAnim.mCellIndex].mData;
    partCount = mCells[mAnim.mCellIndex].mSize;
    if ((mDrawFlags & 4) != 0) {
        reverseOffset = 0;
        for (i = 0; i < partCount - 1; i++) {
            if (GetBillboardStreamBit(this) != 0) {
                reverseOffset += mTexturePieces[parts[i].mTileIndex].mSize;
            }
        }
    }
    texOffset = 0;
    for (i = 0; i < partCount; i++) {
        s32 j = (mDrawFlags & 4) != 0 ? partCount - i - 1 : i;
        ObjStreamPart *part;
        if ((mDrawFlags & 0x10) != 0) {
            if ((mDrawFlags & 4) != 0) {
                texOffset = reverseOffset;
                if (j > 0) {
                    reverseOffset -= mTexturePieces[parts[j - 1].mTileIndex].mSize;
                }
            }
            part = &parts[j];
            reg_G3_TEXIMAGE_PARAM =
                (texParamBit << 29) | (((u32) (texAddress + texOffset) >> 3) | 0x4c000000 | (part->mSizeShiftS << 20) |
                                       (part->mSizeShiftT << 23) | 0xf0000);
            texOffset += mTexturePieces[part->mTileIndex].mSize;
        } else {
            part = &parts[j];
            texOffset = mTexturePieces[part->mTileIndex].mOffset;
            reg_G3_TEXIMAGE_PARAM =
                (texParamBit << 29) | (((u32) (texAddress + texOffset) >> 3) | 0x4c000000 | (part->mSizeShiftS << 20) |
                                       (part->mSizeShiftT << 23) | 0xf0000);
        }
        reg_G3_TEXPLTT_BASE = (u32) (paletteAddress + part->mPaletteByteOffset + (mPaletteRow << 5)) >> 4;
        texFarS = 0;
        texFarT = 0;
        s32 angleIndex = (mAngle & 0xffff) >> 4;
        s16 *sinCos = gSinCosTable;
        s32 cosAngle = sinCos[angleIndex * 2 + 1];
        s32 sinAngle = sinCos[angleIndex * 2];
        texEndS = (8 << part->mSizeShiftS) << 12;
        texEndT = (8 << part->mSizeShiftT) << 12;
        s32 doubleT = (part->mFlipBits & 2) ? FALSE : TRUE;
        if ((part->mFlipBits & 1) == 0) {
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
        if ((mDrawFlags & 2) != 0) {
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
        if (mAngle == 0) {
            WriteBillboardTranslation(position.x + shiftX, position.y - shiftY, position.z);
        } else {
            WriteBillboardTranslation(mBillboardPos.x + mPivotX, mBillboardPos.y - mPivotY, mBillboardPos.z);
            G3_RotZ(sinAngle, cosAngle);
            WriteBillboardTranslation(shiftX - mPivotX, mPivotY - shiftY, 0);
        }
        s32 topT = (texEndT << 8) >> 16;
        s32 nearS = ((texEndS - 0x1000) << 8) >> 16;
        s32 bottomT = (texFarT << 8) >> 16;
        s32 bottomY = (s16) (quadHeight - 8);
        s32 farS = ((texFarS - 0x1000) << 8) >> 16;
        reg_G3_MTX_MODE = 1;
        WriteBillboardTranslation(-16, 16, 0);
        WriteBillboardScale(mScale.x, mScale.y, mScale.z);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = (u16) nearS | ((u16) topT << 16);
        reg_G3_VTX_10 = 0;
        reg_G3_TEXCOORD = (u16) nearS | ((u16) bottomT << 16);
        reg_G3_VTX_XY = (u16) bottomY << 16;
        reg_G3_TEXCOORD = (u16) farS | ((u16) bottomT << 16);
        reg_G3_VTX_XY = (u16) quadWidth | ((u16) bottomY << 16);
        reg_G3_TEXCOORD = (u16) farS | ((u16) topT << 16);
        reg_G3_VTX_XY = (u16) quadWidth;
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}
