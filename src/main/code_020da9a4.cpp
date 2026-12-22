#include "main/code_020da9a4.h"
#include "main/code_020aef18.h"
#include "main/code_020b20b0.h"
#include "main/code_020daa78.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" void __cxa_vec_delete(void *array, u32 size, u32 header, void (*destructor)(void *)) {
    if (array == NULL) {
        return;
    }
    if (destructor != NULL) {
        DestroyArrayElements(array, ((u32 *) array)[-1], size, destructor);
    }
    func_020b20b0((u8 *) array - header);
}

void DefaultTerminateHandler(void) {
    func_020d2c84();
}

void CallTerminateHandler(void) {
    gTerminateHandler();
}

void (*gTerminateHandler)(void) = DefaultTerminateHandler;
