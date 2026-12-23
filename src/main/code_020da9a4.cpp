#include "main/code_020da9a4.h"
#include "main/code_020a9470.h"
#include "main/code_020b20b0.h"
#include "main/code_020daa78.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_delete(void *array, u32 size, u32 header, void (*destructor)(void *)) {
    if (array == NULL) {
        return;
    }
    if (destructor != NULL) {
        DestroyArrayElements(array, ((u32 *) array)[-1], size, destructor);
    }
    FreeBlock((u8 *) array - header);
}

void DefaultTerminateHandler(void) {
    abort();
}

void CallTerminateHandler(void) {
    gTerminateHandler();
}

void (*gTerminateHandler)(void) = DefaultTerminateHandler;
