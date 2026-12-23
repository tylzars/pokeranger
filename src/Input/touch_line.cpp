#include "Input/touch_line.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Capture/capture_line_class.h"
#include "Sprite/billboard_set_data_restart.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Runtime/memory_clear.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "Sprite/billboard_position_colors.h"

#pragma thumb on

static const Vec4 gTouchLineOrthoBounds = {-0xc00, 0xc00, 0x1000, -0x1000};

TouchLine::TouchLine() : mHidden(0), mDragging(0), mHoldAfterDrag(0), mDragLocked(0), mHoldTimer(16), mDotPhase(0) {
    LoadEffectBaseFile(&mTopBillboard, "fieldline/top.dat");
    SetBillboardDataAndRestart(mTopBillboard, GetEffectBaseEntry(&mTopBillboard, 1));
    SetEffectBaseAlpha(&mTopBillboard, 30);
    mTopBillboard.mScale.x = 0x1000;
    mTopBillboard.mScale.y = 0x1000;
    mTopBillboard.mScale.z = 0x1000;
    LoadEffectBaseFile(&mBodyBillboard, "fieldline/body.dat");
    SetBillboardDataAndRestart(mBodyBillboard, GetEffectBaseEntry(&mBodyBillboard, 0));
    SetEffectBaseAlpha(&mBodyBillboard, 30);
    mBodyBillboard.mScale.x = 0x1000;
    mBodyBillboard.mScale.y = 0x1000;
    mBodyBillboard.mScale.z = 0x1000;
    Vec3 zero = {0, 0, 0};
    mEndPos = zero;
    Vec3 *end = &mEndPos;
    mStartPos = *end;
    Vec4 values = gTouchLineOrthoBounds;
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = values.x;
    mCamera.mBottom = values.y;
    mCamera.mFovSinOrLeft = values.z;
    mCamera.mFovCosOrRight = values.wComponent;
}

// Draws the line dragged on the touch screen: moving dots from its start to a tip at its end.
void TouchLine::Draw() {
    s32 deltaX;
    s32 deltaY;
    s32 dirY;
    s32 stepX;
    s32 stepY;
    s32 offsetX;
    s32 offsetY;
    s32 startY;
    s32 phase;
    s32 length;
    s32 unusedValue;
    s32 lengthSquaredOrDirX;
    s32 dotX;
    s32 dotY;
    if (mDragging == 0) {
        if (mHoldAfterDrag != 0) {
            if (mHoldTimer != 0) {
                mHoldTimer--;
            }
        } else {
            mHoldTimer = 0;
        }
    }
    if (mHidden != 0) {
        return;
    }
    if (mHoldTimer == 0) {
        return;
    }
    if (mCamera.SetupView() == FALSE) {
        return;
    }
    Vec3 start = mStartPos;
    Vec3 end = mEndPos;
    start.x >>= 7;
    start.y >>= 7;
    end.x >>= 7;
    end.y >>= 7;
    dotX = start.x - 0x1000u;
    startY = ((start.y - 0xc00) << 8) / 0x100;
    Vec3 endDrawPos;
    endDrawPos.x = end.x - 0x1000;
    endDrawPos.y = ((end.y - 0xc00) << 8) / 0x100;
    endDrawPos.z = 0;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    reg_G3_POLYGON_ATTR = 0x001e00c0;
    deltaX = dotX - endDrawPos.x;
    deltaY = startY - endDrawPos.y;
    lengthSquaredOrDirX = MUL_FIXED12_ROUNDED(deltaX, deltaX) + MUL_FIXED12_ROUNDED(deltaY, deltaY);
    // A very short drag shows nothing, and a short one only the tip.
    if (lengthSquaredOrDirX > 40) {
        AdvanceEffectBase(&mTopBillboard);
        SetBillboardPosition(mTopBillboard, endDrawPos);
        mTopBillboard.Billboard::Draw();
    }
    Vec3 dotPos;
    if (lengthSquaredOrDirX > 140) {
        length = FX_Sqrt(lengthSquaredOrDirX);
        s32 distance;
        s32 unusedBodyValue;
        lengthSquaredOrDirX = DivideFixed(deltaX, length);
        dirY = DivideFixed(deltaY, length);
        // The dots' colour shows the kind of line, and whether a lasting one is still being dragged.
        if (mHoldAfterDrag != 0) {
            if (mDragging != 0) {
                mBodyBillboard.mPaletteRow = 0;
            } else {
                mBodyBillboard.mPaletteRow = 1;
            }
        } else {
            mBodyBillboard.mPaletteRow = 2;
        }
        AdvanceEffectBase(&mBodyBillboard);
        distance = 0x400;
        stepX = DivideFixed(lengthSquaredOrDirX, 0x8000);
        stepY = DivideFixed(dirY, 0x8000);
        dotX -= stepX;
        dotY = startY - stepY;
        phase = mDotPhase;
        offsetX = stepX / 32 * phase;
        offsetY = stepY / 32 * phase;
        for (; distance <= length; distance += 0x200) {
            dotPos.x = dotX - offsetX;
            dotPos.y = dotY - offsetY;
            dotPos.z = 0;
            dotX -= stepX;
            dotY -= stepY;
            SetBillboardPosition(mBodyBillboard, dotPos);
            mBodyBillboard.Billboard::Draw();
        }
        // Advance the dots along the line.
        mDotPhase += 4;
        if (mDotPhase > 32) {
            mDotPhase -= 32;
        }
    }
}
