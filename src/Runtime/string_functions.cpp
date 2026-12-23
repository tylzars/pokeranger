#include "Runtime/string_functions.h"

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

s32 strncmp(const void *first, const char *second, u32 count) {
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

char *strchr(const char *string, s32 letter) {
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

#pragma thumb on
