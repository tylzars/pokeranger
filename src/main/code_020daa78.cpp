#include "main/code_020daa78.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

void DestroyArrayElements(void *array, u32 count, u32 size, void (*destructor)(void *)) {
    u8 *element;

    if (destructor == NULL) {
        return;
    }
    element = (u8 *) array + count * size;
    try {
        for (; count != 0; count--) {
            element -= size;
            destructor(element);
        }
    } catch (...) {
        try {
            for (count--; count != 0; count--) {
                element -= size;
                destructor(element);
            }
        } catch (...) {
            CallTerminateHandler();
        }
        throw;
    }
}
