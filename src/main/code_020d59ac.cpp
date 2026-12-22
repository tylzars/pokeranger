#include "main/code_020d59ac.h"

#pragma thumb off

char *func_020d59ac(char *dest, const char *src) {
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
    if (destAlign != srcAlign) {
        goto L_bytes;
    }
    if (srcAlign != 0) {
        *out = *srcBytes;
        if (*out == 0) {
            return (char *) destBytes;
        }
        srcAlign = 3 - srcAlign;
        if (srcAlign != 0) {
            do {
                *++out = *++srcBytes;
                if (*out == 0) {
                    return (char *) destBytes;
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
    if (zeroBits != 0) {
        goto L_bytes;
    }
    out -= 4;
    do {
        *(u32 *) (out += 4) = word;
        word = *(u32 *) (srcBytes += 4);
        zeroBits = (word + magic) & highBits;
    } while (zeroBits == 0);
    out += 4;
L_bytes:
    *out = *srcBytes;
    if (*out == 0) {
        return (char *) destBytes;
    }
    do {
        *++out = *++srcBytes;
    } while (*out != 0);
    return (char *) destBytes;
}
