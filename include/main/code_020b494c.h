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
    virtual s32 func_v0();
    virtual void func_v1();
};

class CameraStd : public Camera {
public:
    CameraStd();
    virtual s32 func_v0();
    virtual void func_v1();

    /* 04 */ Vec3 mUnk_04;
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

} // namespace HSN

void InstallExceptionHandler(void *handler);
void *ClearExceptionHandlerPointer(void *handler);
void SetExceptionHandlerPointer(s32 handler);
void OnUserException(ExceptionContext *context);
void SetCameraPosition(HSN::CameraStd *camera, Vec3 *position);
void LoadOrthoProjection(HSN::CameraStd *camera, s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far,
                         Matrix4x4 *outMatrix);
