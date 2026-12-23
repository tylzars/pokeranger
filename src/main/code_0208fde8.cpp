#include "main/code_0208fc40.h"
#include "main/code_0206fd84.h"
#include "main/code_02029ee4.h"

#pragma thumb on

TouchObj::TouchObj(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags) : Obj(flags) {
    mPressOriginX = 0;
    mPressOriginY = 0;
    mPressOffsetX = 0;
    mPressOffsetY = 0;
    mPressTargetOffsetX = 0;
    mPressTargetOffsetY = 0;
    mPressTimer = 0;
    mReturnFrameCount = 0;
    mPaletteTimer = 0;
    mRestorePaletteOffset = 0;
    mTouchAreaKind = 0;
    mTouchEnabled = FALSE;
    mPressHold = FALSE;
    SetTouchObjArea(this, areaKind, left, top, right, bottom);
}

TouchObj::TouchObj(TouchObj &source) : Obj(source) {
    mTouchLeft = source.mTouchLeft;
    mTouchTop = source.mTouchTop;
    mTouchRight = source.mTouchRight;
    mTouchBottom = source.mTouchBottom;
    mPressOriginX = source.mPressOriginX;
    mPressOriginY = source.mPressOriginY;
    mPressOffsetX = source.mPressOffsetX;
    mPressOffsetY = source.mPressOffsetY;
    mPressTargetOffsetX = source.mPressTargetOffsetX;
    mPressTargetOffsetY = source.mPressTargetOffsetY;
    mPressTimer = source.mPressTimer;
    mReturnFrameCount = source.mReturnFrameCount;
    mPaletteTimer = source.mPaletteTimer;
    mRestorePaletteOffset = source.mRestorePaletteOffset;
    mTouchAreaKind = source.mTouchAreaKind;
    mTouchEnabled = source.mTouchEnabled;
    mPressHold = source.mPressHold;
}

void TouchObj::UpdateObj() {
    if (mPressTimer != 0) {
        if (mPressHold == FALSE || mPressTimer > mReturnFrameCount) {
            mPressTimer--;
        }
        if (mPressTargetOffsetX != 0 || mPressTargetOffsetY != 0) {
            s32 timer = mPressTimer;
            if (timer == 0) {
                mPressOffsetX = 0;
                mPressOffsetY = 0;
            } else {
                s32 x = 0;
                s32 y = 0;
                if (timer >= mReturnFrameCount) {
                    x = mPressTargetOffsetX;
                    y = mPressTargetOffsetY;
                }
                if (mPressOffsetX < x) {
                    mPressOffsetX = mPressOffsetX + 1;
                } else if (mPressOffsetX > x) {
                    mPressOffsetX = mPressOffsetX - 1;
                }
                if (mPressOffsetY < y) {
                    mPressOffsetY = mPressOffsetY + 1;
                } else if (mPressOffsetY > y) {
                    mPressOffsetY = mPressOffsetY - 1;
                }
            }
            SetObjPosition(this, mPressOriginX + mPressOffsetX, mPressOriginY + mPressOffsetY);
        }
    }
    if (mPaletteTimer != 0) {
        mPaletteTimer = mPaletteTimer - 1;
        if (mPaletteTimer == 0) {
            mPaletteOffset = mRestorePaletteOffset;
        }
    }
}
