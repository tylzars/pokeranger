#include "string_length_count.h"

s32 strlen(const u8 *string) {
    s32 length;

    length = -1;
    do {
        length++;
    } while (*string++ != 0);
    return length;
}
