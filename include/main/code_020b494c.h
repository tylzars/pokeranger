#pragma once

#include "types.h"
#include "main/code_02053f40.h"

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

void InstallExceptionHandler(void *handler);
void *ClearExceptionHandlerPointer(void *handler);
void SetExceptionHandlerPointer(s32 handler);
void OnUserException(ExceptionContext *context);
void SetCameraPosition(HSN::CameraStd *camera, Vec3 *position);
void LoadOrthoProjection(HSN::CameraStd *camera, s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far,
                         Matrix4x4 *outMatrix);

class UnkStruct_020b4d5cB : public HSN::CameraStd {
public:
    virtual s32 func_v0();
    virtual void func_v1();
};
