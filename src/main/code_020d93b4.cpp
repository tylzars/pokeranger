#include "main/code_020d93b4.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" u8 *__clear(void *a, u32 b) {
    u8 *p;

    p = (u8 *) a;
    if (p != 0 && b != 0) {
        do {
            *p++ = 0;
        } while (--b != 0);
    }
    return (u8 *) a;
}
