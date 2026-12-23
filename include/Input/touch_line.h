#pragma once

#include "types.h"
#include "Camera/map_camera_class.h"
#include "Effect/effect_base.h"

class TouchLine {
public:
    TouchLine();
    ~TouchLine();
    void Draw();

    /* 00 */ u8 mHidden;
    /* 01 */ u8 mDragging;
    /* 02 */ u8 mHoldAfterDrag;
    /* 03 */ u8 mDragLocked;
    /* 04 */ s32 mHoldTimer;
    /* 08 */ HSN::CameraStd mCamera;
    /* 4c */ Vec3 mStartPos;
    /* 58 */ Vec3 mEndPos;
    /* 64 */ s32 mDotPhase;
    /* 68 */ EffectBase mBodyBillboard;
    /* 320 */ EffectBase mTopBillboard;
};

