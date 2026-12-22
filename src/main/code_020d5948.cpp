#include "main/code_020d5948.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *func_020d5948(u8 *dest, const u8 *src, u32 count) {
    u8 *out;
    u8 *written;

    out = dest;
    if (count != 0) {
        do {
            written = out;
            *out++ = *src++;
            if (*written == 0) {
                if (--count != 0) {
                    do {
                        *out++ = 0;
                    } while (--count != 0);
                }
                break;
            }
        } while (--count != 0);
    }
    return dest;
}
