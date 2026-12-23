#include "Runtime/string_append_and_compare.h"

#pragma thumb off

char *strcat(char *dest, const char *src) {
    u8 *out = (u8 *) dest;
    const u8 *source = (const u8 *) src;
    u8 *end;
    u8 *written;
    u32 letter;

    end = out;
    do {
        letter = *end++;
    } while (letter != 0);
    end--;
    do {
        letter = *source++;
        written = end;
        *end++ = letter;
    } while (*written != 0);
    return dest;
}

s32 strcmp(const char *first, const char *second) {
    const u8 *left = (const u8 *) first;
    const u8 *right = (const u8 *) second;
    u32 byteOne;
    u32 byteTwo;
    s32 diff;
    u32 leftAlign;
    u32 rightAlign;
    u32 zeroBits;
    u32 rightWord;
    u32 magic;
    u32 highBits;

    byteOne = *left;
    byteTwo = *right;
    diff = byteOne - byteTwo;
    if (diff != 0) {
        return diff;
    }
    leftAlign = (u32) left & 3;
    rightAlign = (u32) right & 3;
    if (rightAlign == leftAlign) {
        if (leftAlign != 0) {
            if (byteOne == 0) {
                return 0;
            }
            leftAlign = 3 - leftAlign;
            if (leftAlign != 0) {
                do {
                    byteTwo = *++left;
                    byteOne = *++right;
                    diff = byteTwo - byteOne;
                    if (diff != 0) {
                        return diff;
                    }
                    if (byteTwo == 0) {
                        return 0;
                    }
                    leftAlign--;
                } while (leftAlign != 0);
            }
            left++;
            right++;
        }
        byteOne = *(u32 *) left;
        // Added to a word and masked, these flag a word that may hold a zero byte
        magic = 0xfefefeff;
        highBits = 0x80808080;
        zeroBits = (byteOne + magic) & highBits;
        rightWord = *(u32 *) right;
        if (zeroBits != 0) {
            goto L_tail;
        }
        if (byteOne == rightWord) {
            do {
                byteOne = *(u32 *) (left += 4);
                rightWord = *(u32 *) (right += 4);
                zeroBits = (byteOne + magic) & highBits;
                if (zeroBits != 0) {
                    goto L_tail;
                }
            } while (byteOne == rightWord);
        }
        left--;
        right--;
        goto L_bytes;
    L_tail:
        byteOne = *left;
        byteTwo = *right;
        diff = byteOne - byteTwo;
        if (diff != 0) {
            return diff;
        }
    }
L_bytes:
    if (byteOne == 0) {
        return 0;
    }
    do {
        byteTwo = *++left;
        byteOne = *++right;
        diff = byteTwo - byteOne;
        if (diff != 0) {
            return diff;
        }
    } while (byteTwo != 0);
    return 0;
}
