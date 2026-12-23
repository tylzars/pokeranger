#include "Runtime/string_find_last_char.h"

#pragma thumb off

char *strrchr(char *string, s32 letter) {
    u8 *bytes = (u8 *) string;
    u8 *next;
    u32 current;
    u8 *last;
    u8 target;

    current = *bytes;
    target = letter;
    last = NULL;
    next = bytes + 1;
    if (current != 0) {
        do {
            if (current == target) {
                last = next - 1;
            }
            current = *next++;
        } while (current != 0);
    }
    if (last != NULL) {
        return (char *) (last);
    }
    if (target != 0) {
        return NULL;
    }
    return (char *) (next - 1);
}
