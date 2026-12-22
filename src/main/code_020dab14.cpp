#include "main/code_020dab14.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_ctor(u8 *array, u32 count, u32 size, void (*constructor)(void *),
                               void (*destructor)(void *)) {
    if (constructor == NULL) {
        return;
    }
    if (destructor != NULL) {
        u8 *element;
        try {
            element = array;
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        } catch (...) {
            DestroyElementsDownTo(array, element, size, destructor);
            throw;
        }
    } else {
        for (; count != 0; count--) {
            constructor(array);
            array += size;
        }
    }
}
