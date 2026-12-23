#include "Runtime/string_copy_limited.h"

#pragma thumb off
#pragma optimize_for_size off

char *strncpy(char *dest, const char *src, u32 count) {
    const u8 *bytes = (const u8 *) src;
    u8 *out;
    u8 *written;

    out = (u8 *) dest;
    if (count != 0) {
        do {
            written = out;
            *out++ = *bytes++;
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
