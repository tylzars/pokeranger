#pragma once

#include "types.h"

struct ExceptionContext {
    /* 00 */ u8 pad_00[0x80];
    /* 80 */ s32 mUnk_80;
};

struct Matrix4x4 {
    /* 00 */ s32 mValues[16];
};

extern "C" {

void DC_FlushAll(void);
void IC_InvalidateAll(void);
void DC_WaitWriteBufferEmpty(void);
}

namespace HSN {

class Camera {
public:
    virtual BOOL SetupView();
    virtual void ReleaseView();
};

class CameraStd : public Camera {
public:
    CameraStd();
    virtual BOOL SetupView();
    virtual void ReleaseView();

    /* 04 */ Vec3 mPosition;
    /* 10 */ Vec3 mLookAt;
    /* 1c */ Vec3 mUpVector;
    /* 28 */ s32 mNear;
    /* 2c */ s32 mFar;
    /* 30 */ s32 mAspectOrTop;
    /* 34 */ s32 mBottom;
    /* 38 */ s32 mFovSinOrLeft;
    /* 3c */ s32 mFovCosOrRight;
    /* 40 */ s32 mProjectionMode;
};

} // namespace HSN

void InstallExceptionHandler(s32 *handler);
s32 *ClearExceptionHandlerPointer(s32 *handler);
void SetExceptionHandlerPointer(s32 *handler);
void OnUserException(ExceptionContext *context);
void SetCameraPosition(HSN::CameraStd *camera, Vec3 *position);
void SetCameraOrthoProjection(HSN::CameraStd *camera, s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far,
                              Matrix4x4 *outMatrix);
