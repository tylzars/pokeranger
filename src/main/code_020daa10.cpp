#include "main/code_020daa10.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*destructor)(void *)) {
    u8 *element;

    if (destructor == NULL) {
        return;
    }
    try {
        element = (u8 *) array + count * size;
        for (; count != 0; count--) {
            element -= size;
            destructor(element);
        }
    } catch (...) {
        CallTerminateHandler();
    }
}
