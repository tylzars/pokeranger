#include "main/code_020dac8c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void *__cxa_vec_new(u32 count, u32 size, u32 header, void (*constructor)(void *),
                               void (*destructor)(void *)) {
    u8 *element;
    u8 *block;
    u8 *first;

    block = (u8 *) func_020b20e8(count * size + header);
    if (block == NULL) {
        return NULL;
    }
    if (header != 0) {
        *(u32 *) (block + header - 4) = count;
        if (header >= 8) {
            *(u32 *) (block + header - 8) = size;
        }
    }
    if (constructor != NULL) {
        first = block + header;
        element = first;
        try {
            for (; count != 0; count--) {
                constructor(element);
                element += size;
            }
        } catch (...) {
            if (destructor != NULL) {
                DestroyElementsDownTo(first, element, size, destructor);
            }
            func_020b20b0(block);
            throw;
        }
    }
    return block + header;
}
