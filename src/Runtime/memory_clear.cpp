#include "Runtime/memory_clear.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" u8 *__clear(void *dest, u32 size) {
    u8 *out;

    out = (u8 *) dest;
    if (out != NULL && size != 0) {
        do {
            *out++ = 0;
        } while (--size != 0);
    }
    return (u8 *) dest;
}
