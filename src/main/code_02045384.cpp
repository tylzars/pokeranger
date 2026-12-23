#include "main/code_02045384.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02005c60.h"
#include "main/code_02006fc0.h"
#include "main/code_02006fc8.h"
#include "main/code_02007048.h"
#include "main/code_020071b0.h"
#include "registers.h"
#include "code_020c39b8.h"

#pragma thumb on

// Draws the chain's segments with their owner's tint and alpha.
void DrawSegmentChain(SegmentChain *chain) {
    u16 color;
    s32 hiddenDefault;
    s32 fallbackHidden;
    s32 toonAttr;
    s32 plainAttr;
    u32 i;
    u32 hidden;
    s32 enabled = (chain->mFlags & SEGMENT_CHAIN_ENABLED) != 0;
    if (enabled) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 lastPosition = *chain->mOwner->GetPosition();
        color = GetBillboardColor(*chain->mOwner);
        toonAttr = plainAttr = fallbackHidden = hiddenDefault = i = 0;
        for (; i < chain->mData->mSegmentCount; i++) {
            if (chain->mData != NULL && i <= chain->mData->mSegmentCount) {
                hidden =
                    ((chain->mSegments[i].mBillboard->mDrawFlags & BILLBOARD_FLAG_HIDDEN) == 0) ? hiddenDefault : 1;
            } else {
                hidden = fallbackHidden;
            }
            if (hidden > 0) {
                continue;
            }
            Vec3 position = *chain->mSegments[i].mBillboard->GetPosition();
            if (lastPosition.x == position.x && lastPosition.y == position.y && lastPosition.z == position.z) {
                continue;
            }
            lastPosition = position;
            SetBillboardColor(*chain->mSegments[i].mBillboard, color);
            Billboard *billboard = chain->mSegments[i].mBillboard;
            billboard->mPaletteBlend.mWhiteWeights = chain->mOwner->mColorOffset;
            billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            u8 alpha = chain->mOwner->mTintAlpha;
            billboard = chain->mSegments[i].mBillboard;
            billboard->mPaletteBlend.mTintColor = chain->mOwner->mTintColor;
            billboard->mPaletteBlend.mTintWeight = alpha;
            billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (chain->mOwner->GetCharacterKind() != 5 && chain->mOwner->GetCharacterKind() != 3 &&
                chain->mOwner->mToonShaded != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable(GetToonTable());
                SetZSortPolygonAttr(*chain->mSegments[i].mBillboard, toonAttr, 2, 3, 16, chain->mOwner->mAlpha,
                                    toonAttr);
            } else {
                SetZSortPolygonAttr(*chain->mSegments[i].mBillboard, plainAttr, plainAttr, 3, 16, chain->mOwner->mAlpha,
                                    plainAttr);
            }
            DrawOrAddZSort(*chain->mSegments[i].mBillboard, position.z + (i - chain->mData->mSegmentCount - 1) * 100,
                           3);
        }
    }
}
