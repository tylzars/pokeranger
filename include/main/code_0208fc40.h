#pragma once

#include "main/code_020295fc.h"
#include "main/code_020b20e8.h"
#include "types.h"

// Kinds of touch rectangle: edges from the object position, or screen positions.
#define TOUCH_AREA_AT_OBJ 1
#define TOUCH_AREA_ON_SCREEN 2
// A drawn object that can be touched inside a rectangle and shifts when pressed.
class TouchObj : public Obj {
public:
    TouchObj(u32 flags);
    TouchObj(TouchObj &source);
    TouchObj(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    virtual ~TouchObj() {}
    virtual void DrawObj();
    virtual void UpdateObj();

    /* 4c */ s32 mTouchLeft;
    /* 50 */ s32 mTouchTop;
    /* 54 */ s32 mTouchRight;
    /* 58 */ s32 mTouchBottom;
    /* 5c */ s16 mPressOriginX;
    /* 5e */ s16 mPressOriginY;
    /* 60 */ signed char mPressOffsetX;
    /* 61 */ signed char mPressOffsetY;
    /* 62 */ signed char mPressTargetOffsetX;
    /* 63 */ signed char mPressTargetOffsetY;
    /* 64 */ signed char mPressTimer;
    /* 65 */ signed char mReturnFrameCount;
    /* 66 */ signed char mPaletteTimer;
    /* 67 */ signed char mRestorePaletteOffset;
    /* 68 */ u8 mTouchAreaKind;
    /* 69 */ u8 mTouchEnabled;
    /* 6a */ u8 mPressHold;
    /* 6b */ u8 pad_6b;
};

void ResetTouchObjPress(TouchObj *touchObj);

void ClearTouchObjRestorePaletteOffset(TouchObj *touchObj);
void SetTouchObjPressHold(TouchObj *touchObj, u8 holdsPress);
void StartTouchObjPressEx(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                          signed char returnFrameCount, signed char paletteOffset, signed char restorePaletteOffset,
                          u8 holdsPress);

void StartTouchObjPress(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                        signed char returnFrameCount, signed char paletteOffset);
BOOL IsPointInTouchArea(TouchObj *touchObj, s32 x, s32 y);
void SetTouchObjArea(TouchObj *touchObj, u8 areaKind, s32 left, s32 top, s32 right, s32 bottom);

void SetTouchObjParked(TouchObj *touchObj, BOOL parked);
