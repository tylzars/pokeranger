#include "string_length_count.h"

s32 strlen(const char *string) {
    const u8 *bytes = (const u8 *) string;
    s32 length;

    length = -1;
    do {
        length++;
    } while (*bytes++ != 0);
    return length;
}
