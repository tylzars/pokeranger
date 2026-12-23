#include "Runtime/string_copy.h"

#pragma thumb off

char *strcpy(char *dest, const char *src) {
    u8 *destBytes = (u8 *) dest;
    const u8 *srcBytes = (const u8 *) src;
    u8 *out;
    u32 srcAlign;
    u32 destAlign;
    u32 word;
    u32 magic;
    u32 highBits;
    u32 zeroBits;

    out = destBytes;
    srcAlign = (u32) srcBytes & 3;
    destAlign = (u32) destBytes & 3;
    if (destAlign == srcAlign) {
        if (srcAlign != 0) {
            *out = *srcBytes;
            if (*out == 0) {
                return dest;
            }
            srcAlign = 3 - srcAlign;
            if (srcAlign != 0) {
                do {
                    *++out = *++srcBytes;
                    if (*out == 0) {
                        return dest;
                    }
                    srcAlign--;
                } while (srcAlign != 0);
            }
            out++;
            srcBytes++;
        }
        word = *(u32 *) srcBytes;
        // Added to a word and masked, these flag a word that may hold a zero byte
        magic = 0xfefefeff;
        highBits = 0x80808080;
        zeroBits = (word + magic) & highBits;
        if (zeroBits == 0) {
            out -= 4;
            do {
                *(u32 *) (out += 4) = word;
                word = *(u32 *) (srcBytes += 4);
                zeroBits = (word + magic) & highBits;
            } while (zeroBits == 0);
            out += 4;
        }
    }
    *out = *srcBytes;
    if (*out == 0) {
        return dest;
    }
    do {
        *++out = *++srcBytes;
    } while (*out != 0);
    return dest;
}
