#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007558.h"
#include "main/code_020071b0.h"
#include "main/code_020b60f8.h"

struct ObjDescPalette {
    /* 0x00 */ u16 *mColors;
    /* 0x04 */ u16 mSize;
};

struct TexturePieceSet {
    /* 0x00 */ TexturePiece *mPieces;
    /* 0x04 */ u16 mSize;
};

struct ObjDescEntry {
    /* 0x00 */ AnimList *mAnimList;
    /* 0x04 */ TexturePieceSet *mCells;
    /* 0x08 */ TexturePieceSet *mTextures;
    /* 0x0c */ ObjDescPalette *mPalette;
};

struct Billboard : public ZSort {
    Billboard();
    Billboard(ObjDescEntry *data);
    virtual void Draw();
    inline virtual Vec3 *GetPosition();
    inline virtual ~Billboard();

    /* 0x030 */ ObjDescEntry *mData;
    /* 0x034 */ TexturePiece *mTexturePieces;
    /* 0x038 */ TexturePiece *mCells;
    /* 0x03c */ TextureVram mTexture;
    /* 0x048 */ s32 mPaletteOverride;
    /* 0x04c */ Vec3 mBillboardPos;
    /* 0x058 */ u32 mOffsetVelocityX;
    /* 0x05c */ u32 mOffsetVelocityY;
    /* 0x060 */ u32 mOffsetVelocityZ;
    /* 0x064 */ u32 mOffsetAccelerationX;
    /* 0x068 */ u32 mOffsetAccelerationY;
    /* 0x06c */ u32 mOffsetAccelerationZ;
    /* 0x070 */ Vec3 mScale;
    /* 0x07c */ s16 mPivotX;
    /* 0x07e */ s16 mPivotY;
    /* 0x080 */ s16 mAngle;
    /* 0x082 */ s16 mClipHeight;
    /* 0x084 */ u16 mDrawFlags;
    /* 0x086 */ u8 mLoadedCell;
    /* 0x087 */ u8 mPaletteRow;
    /* 0x088 */ u16 mColor;
    /* 0x08a */ u8 pad_08a[0x2];
    /* 0x08c */ PaletteBlendBuffer mPaletteBlend;
    /* 0x2a0 */ AnimPlayer mAnim;
};

void ResetBillboardAnim(Billboard *billboard);
void RestartBillboardAnim(Billboard *billboard);
