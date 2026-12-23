#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "code_020c3de4.h"
#include "main/code_02053f40.h"
#include "code_020c7ce8.h"

#pragma thumb off
#pragma optimize_for_size off

static const Vec3 gCameraDefaultTarget = {0, 0, 0x1000};
static const Vec3 gCameraDefaultUp = {0, 0x1000, 0};
static s32 gExceptionHandler;
static s32 data_020f4ffc;
static void (*gExceptionCallback)(ExceptionContext *a);

void HSN::Camera::func_v1() {
    reg_G3_MTX_POP = 1;
}

s32 HSN::Camera::func_v0() {
    Vec3 eye = {0, 0, 0};
    Vec3 target = gCameraDefaultTarget;
    Vec3 upVector = gCameraDefaultUp;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    LoadOrWriteMatrix44(0xddb, 0xddb, 1, 0x1000, 0x190000, 0x1000, 1, 0);
    G3i_LookAt_(&eye, &upVector, &target, 1, NULL);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return 1;
}

HSN::CameraStd::CameraStd() {
    func_020b1468(&mUnk_04, 0, 0, 0);
    func_020b1468(&mUnk_10, 0, 0, 0x1000);
    func_020b1468(&mUnk_1c, 0, 0x1000, 0);
    mUnk_28 = 0x1000;
    mUnk_2c = 0x190000;
    mUnk_40 = 0;
    mUnk_30 = 0x1000;
    *(u16 *) &mUnk_34 = 0x1555;
    mUnk_38 = 0x800;
    mUnk_3c = 0xddb;
}

s32 HSN::CameraStd::func_v0() {
    reg_G3_VIEWPORT = 0xbfff0000;
    switch (mUnk_40) {
        case 0:
            LoadOrWriteMatrix44(mUnk_38, mUnk_3c, mUnk_30, mUnk_28, mUnk_2c, 0x1000, 1, 0);
            break;
        case 2:
            LoadOrthoProjection(this, mUnk_30, mUnk_34, mUnk_38, mUnk_3c, mUnk_28, mUnk_2c, NULL);
            break;
    }
    G3i_LookAt_(&mUnk_04, &mUnk_1c, &mUnk_10, 1, NULL);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return 1;
}

// Loads an orthographic projection matrix and copies it to outMatrix when one is given.
void LoadOrthoProjection(HSN::CameraStd *camera, s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far,
                         Matrix4x4 *outMatrix) {
    s64 invWidth;
    s32 scaleX;
    s64 invHeight;
    s32 scaleY;
    s64 invDepth;
    s32 scaleZ;
    FX_InvAsync(right - left);
    reg_G3_MTX_MODE = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[1] = 0;
        outMatrix->mValues[2] = 0;
        outMatrix->mValues[3] = 0;
        outMatrix->mValues[4] = 0;
        outMatrix->mValues[6] = 0;
        outMatrix->mValues[7] = 0;
        outMatrix->mValues[8] = 0;
        outMatrix->mValues[9] = 0;
        outMatrix->mValues[11] = 0;
        outMatrix->mValues[15] = 0x1000;
    }
    invWidth = FX_GetDivResult();
    reg_CP_DIV_NUMER = (u64) 0x1000 << 32;
    reg_CP_DIV_DENOM = (u32) (top - bottom);
    scaleX = (invWidth * 0x2000 + 0x800) >> 12;
    reg_G3_MTX_LOAD_4x4 = scaleX;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[0] = scaleX;
    }
    reg_G3_MTX_LOAD_4x4 = 0;
    invHeight = FX_GetDivResult();
    reg_CP_DIV_NUMER = (u64) 0x1000 << 32;
    reg_CP_DIV_DENOM = (u32) (near - far);
    scaleY = (invHeight * 0x2000 + 0x800) >> 12;
    reg_G3_MTX_LOAD_4x4 = scaleY;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[5] = scaleY;
    }
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    invDepth = FX_GetDivResult();
    scaleZ = (invDepth * 0x2000 + 0x800) >> 12;
    reg_G3_MTX_LOAD_4x4 = scaleZ;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[10] = scaleZ;
    }
    {
        s32 sumX = -(right + left);
        s32 sumY = -(top + bottom);
        s32 sumZ = far + near;
        s32 transX = ((s64) sumX * invWidth + 0x800) >> 12;
        s32 transY = ((s64) sumY * invHeight + 0x800) >> 12;
        s32 transZ = ((s64) sumZ * invDepth + 0x800) >> 12;
        if (outMatrix != NULL) {
            outMatrix->mValues[12] = transX;
            outMatrix->mValues[13] = transY;
            outMatrix->mValues[14] = transZ;
        }
        reg_G3_MTX_LOAD_4x4 = transX;
        reg_G3_MTX_LOAD_4x4 = transY;
        reg_G3_MTX_LOAD_4x4 = transZ;
        reg_G3_MTX_LOAD_4x4 = 0x1000;
    }
}

void SetCameraPosition(HSN::CameraStd *camera, Vec3 *position) {
    Vec3 copy;
    copy = *position;
    func_020b144c(&camera->mUnk_04, &copy);
}

void OnUserException(ExceptionContext *context) {
    if (data_020f4ffc != 0) {
        context->mUnk_80 = data_020f4ffc;
    } else {
        context->mUnk_80 = 0;
    }
    if (gExceptionCallback != NULL) {
        gExceptionCallback(context);
    }
}

void SetExceptionHandlerPointer(s32 handler) {
    gExceptionHandler = handler;
}

void *ClearExceptionHandlerPointer(void *handler) {
    gExceptionHandler = 0;
    return handler;
}

void InstallExceptionHandler(void *handler) {
    SetUserExceptionHandler(OnUserException, 0);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}
