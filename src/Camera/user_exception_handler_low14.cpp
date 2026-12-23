#include "Camera/camera.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Camera/map_camera_class.h"
#include "exception_handler_setup.h"

#pragma thumb off
#pragma optimize_for_size off

static s32 gExceptionContextWord;
static void (*gExceptionCallback)(ExceptionContext *a);
static s32 *gExceptionHandler;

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
