#include "flush_memcmp_raise_and_string_copy.h"

s32 strlen(const u8 *string) {
    s32 n;

    n = -1;
    do {
        n++;
    } while (*string++ != 0);
    return n;
}
