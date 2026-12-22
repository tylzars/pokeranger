#include "main/code_020dad4c.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

void DestroyElementsDownTo(u8 *array, u8 *end, u32 size, void (*destructor)(void *)) {
    try {
        if (end <= array) {
            return;
        }
        do {
            end -= size;
            destructor(end);
        } while (end > array);
    } catch (...) {
        CallTerminateHandler();
    }
}
