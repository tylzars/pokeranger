#include "main/code_0206fd84.h"
#include "main/code_02029ee4.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

// Stays where the object rests, so that a press moves the object over its shadow.
void TouchShadowObj::UpdateObj() {
    TouchObj *touchObj = mTouchObj;
    signed char pressOffsetY = touchObj->mPressOffsetY;
    signed char pressOffsetX = touchObj->mPressOffsetX;
    s32 x = GetObjX(touchObj);
    s32 y = GetObjY(touchObj);
    SetObjPosition(this, mOffsetX + (x - pressOffsetX), mOffsetY + (y - pressOffsetY));
}

TouchShadowObj::~TouchShadowObj() {}
