#include "main/code_020d579c.h"

#pragma thumb off

s32 func_020d57d8(const void *first, const char *second, u32 count) {
    const u8 *left = (const u8 *) first;
    const u8 *right = (const u8 *) second;
    u32 rightChar;
    u32 leftChar;

    if (count != 0) {
        do {
            rightChar = *right++;
            leftChar = *left++;
            if (leftChar != rightChar) {
                return leftChar - rightChar;
            }
            if (leftChar == 0) {
                break;
            }
            count--;
        } while (count != 0);
    }
    return 0;
}

char *func_020d579c(char *string, s32 letter) {
    u8 *bytes = (u8 *) string;
    u32 current;
    u8 target;
    u8 *next;

    current = *bytes;
    target = letter;
    next = bytes + 1;
    if (current != 0) {
        do {
            if (current == target) {
                return (char *) (next - 1);
            }
            current = *next++;
        } while (current != 0);
    }
    if (target != 0) {
        return NULL;
    }
    return (char *) (next - 1);
}
