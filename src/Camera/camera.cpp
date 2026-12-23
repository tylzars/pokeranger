#include "Camera/camera.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Camera/map_camera_class.h"
#include "exception_handler_setup.h"

#pragma thumb off
#pragma optimize_for_size off

static const Vec3 gCameraDefaultTarget = {0, 0, 0x1000};
static const Vec3 gCameraDefaultUp = {0, 0x1000, 0};
static s32 *gExceptionHandler;
static s32 gExceptionContextWord;
static void (*gExceptionCallback)(ExceptionContext *a);

void HSN::Camera::ReleaseView() {
    reg_G3_MTX_POP = 1;
}

BOOL HSN::Camera::SetupView() {
    Vec3 eye = {0, 0, 0};
    Vec3 target = gCameraDefaultTarget;
    Vec3 upVector = gCameraDefaultUp;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    LoadOrWriteMatrix44(0xddb, 0xddb, 1, 0x1000, 0x190000, 0x1000, 1, 0);
    G3i_LookAt_(&eye, &upVector, &target, 1, NULL);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return TRUE;
}

HSN::CameraStd::CameraStd() {
    SetVec(&mPosition, 0, 0, 0);
    SetVec(&mLookAt, 0, 0, 0x1000);
    SetVec(&mUpVector, 0, 0x1000, 0);
    mNear = 0x1000;
    mFar = 0x190000;
    mProjectionMode = CAMERA_PROJECTION_PERSPECTIVE;
    mAspectOrTop = 0x1000;
    *(u16 *) &mBottom = 0x1555;
    mFovSinOrLeft = 0x800;
    mFovCosOrRight = 0xddb;
}

BOOL HSN::CameraStd::SetupView() {
    reg_G3_VIEWPORT = 0xbfff0000;
    switch (mProjectionMode) {
        case CAMERA_PROJECTION_PERSPECTIVE:
            LoadOrWriteMatrix44(mFovSinOrLeft, mFovCosOrRight, mAspectOrTop, mNear, mFar, 0x1000, 1, 0);
            break;
        case CAMERA_PROJECTION_ORTHO:
            LoadOrthoProjection(this, mAspectOrTop, mBottom, mFovSinOrLeft, mFovCosOrRight, mNear, mFar, NULL);
            break;
    }
    G3i_LookAt_(&mPosition, &mUpVector, &mLookAt, 1, NULL);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return TRUE;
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
    scaleX = MUL_FIXED12_ROUNDED(invWidth, 0x2000);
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
    scaleY = MUL_FIXED12_ROUNDED(invHeight, 0x2000);
    reg_G3_MTX_LOAD_4x4 = scaleY;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[5] = scaleY;
    }
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    invDepth = FX_GetDivResult();
    scaleZ = MUL_FIXED12_ROUNDED(invDepth, 0x2000);
    reg_G3_MTX_LOAD_4x4 = scaleZ;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (outMatrix != NULL) {
        outMatrix->mValues[10] = scaleZ;
    }
    {
        s32 sumX = -(right + left);
        s32 sumY = -(top + bottom);
        s32 sumZ = far + near;
        s32 transX = MUL_FIXED12_ROUNDED(sumX, invWidth);
        s32 transY = MUL_FIXED12_ROUNDED(sumY, invHeight);
        s32 transZ = MUL_FIXED12_ROUNDED(sumZ, invDepth);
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
    CopyPosition(&camera->mPosition, position);
}

void OnUserException(ExceptionContext *context) {
    if (gExceptionContextWord != 0) {
        context->mUnk_80 = gExceptionContextWord;
    } else {
        context->mUnk_80 = 0;
    }
    if (gExceptionCallback != NULL) {
        gExceptionCallback(context);
    }
}

void SetExceptionHandlerPointer(s32 *handler) {
    gExceptionHandler = handler;
}

s32 *ClearExceptionHandlerPointer(s32 *handler) {
    gExceptionHandler = NULL;
    return handler;
}

void InstallExceptionHandler(s32 *handler) {
    SetUserExceptionHandler(OnUserException, 0);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}
