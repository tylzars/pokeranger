#include "main/code_020d5948.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *func_020d5948(u8 *a, const u8 *b, u32 c) {
    u8 *d;
    u8 *e;

    d = a;
    if (c != 0) {
        do {
            e = d;
            *d++ = *b++;
            if (*e == 0) {
                if (--c != 0) {
                    do {
                        *d++ = 0;
                    } while (--c != 0);
                }
                break;
            }
        } while (--c != 0);
    }
    return a;
}
