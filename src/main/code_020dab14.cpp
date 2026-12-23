#include "main/code_020dab14.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*constructor)(void *),
                               void (*destructor)(void *)) {
    if (constructor == NULL) {
        return;
    }
    u8 *first = (u8 *) array;
    if (destructor != NULL) {
        u8 *element;
        try {
            element = first;
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        } catch (...) {
            DestroyElementsDownTo(first, element, size, destructor);
            throw;
        }
    } else {
        for (; count != 0; count--) {
            constructor(first);
            first += size;
        }
    }
}
