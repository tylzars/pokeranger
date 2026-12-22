#include "main/code_020dabc8.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

u8 *ConstructArrayInBuffer(u8 *buffer, u32 count, u32 size, u32 header, void (*constructor)(void *),
                           void (*destructor)(void *)) {
    u8 *element;
    u8 *first;

    if (header != 0) {
        *(u32 *) (buffer + header - 4) = count;
        if (header >= 8) {
            *(u32 *) (buffer + header - 8) = size;
        }
    }
    if (constructor != NULL) {
        first = buffer + header;
        element = first;
        if (destructor != NULL) {
            try {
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
                constructor(element);
                element += size;
            }
        }
    }
    return buffer + header;
}
