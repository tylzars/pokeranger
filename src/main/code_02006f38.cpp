#include "main/code_02006f38.h"
#include "main/code_02007010.h"

#pragma thumb off

void InitBillboard(Billboard *billboard) {
    billboard->mPaletteRow = 0;
    billboard->mPaletteOverride = 0;
    billboard->mData = NULL;
    billboard->mTexturePieces = NULL;
    billboard->mCells = NULL;
    billboard->mBillboardPos.z = 0;
    billboard->mBillboardPos.y = billboard->mBillboardPos.z;
    billboard->mBillboardPos.x = billboard->mBillboardPos.y;
    billboard->mAngle = 0;
    billboard->mPivotY = 0;
    billboard->mPivotX = billboard->mPivotY;
    billboard->mDrawFlags = BILLBOARD_FLAG_REVERSE_PARTS;
    billboard->mLoadedCell = 0xff;
    billboard->mClipHeight = 0;
    billboard->mScale.z = 0x1000;
    billboard->mScale.y = billboard->mScale.z;
    billboard->mScale.x = billboard->mScale.y;
    RestartBillboardAnim(billboard);
    ResetBillboardColors(billboard);
}
