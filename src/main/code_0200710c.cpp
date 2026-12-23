#include "main/code_0200710c.h"
#include "main/code_020b5bec.h"

#pragma thumb off

void SetBillboardData(Billboard *billboard, ObjDescEntry *data) {
    billboard->mData = data;
    billboard->mTexturePieces = billboard->mData->mTextures->mPieces;
    billboard->mCells = billboard->mData->mCells->mFrames;
    billboard->mDrawFlags |= BILLBOARD_FLAG_CHARS_DIRTY;
    billboard->mDrawFlags &= ~BILLBOARD_FLAG_ANIM_ADVANCED;
    if ((billboard->mDrawFlags & BILLBOARD_FLAG_STREAM_CHARS) == 0) {
        TexturePieceSet *texture = billboard->mData->mTextures;
        UploadVramTexture(&billboard->mTexture, 3, billboard->mTexturePieces->mData, texture->mSize, texture->mPieces,
                          0);
    }
    UploadVramPalette(&billboard->mTexture, billboard->mData->mPalette->mColors, billboard->mData->mPalette->mSize);
}
