#include "memory_copy_fill_and_search.h"

void WriteHookNop(void) {}

// Fills memory with a byte, whole words at a time when long.
void MemsetBody(u8 *dest, s32 value, u32 total) {
    u32 fill;
    u32 j;
    u32 k;
    u32 *wordOut;
    fill = (u8) value;
    if (total >= 32) {
        k = -((s32) dest) & 3;
        if (k != 0) {
            total -= k;
            do {
                *(dest++) = (u8) fill;
                k--;
            } while (k != 0);
        }
        if (fill != 0) {
            fill |= fill << 24 | fill << 16 | fill << 8;
        }
        wordOut = (u32 *) dest;
        for (k = total >> 5; k != 0; k--) {
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
        }

        for (j = (total & 31) >> 2; j != 0; j--) {
            *(wordOut++) = fill;
        }

        total &= 3;
        dest = (u8 *) wordOut;
    }
    if (total != 0) {
        do {
            *(dest++) = (u8) fill;
            total--;
        } while (total != 0);
    }
}

void *memcpy(void *dest, const void *source, u32 total) {
    u8 *out;
    const u8 *input;

    out = (u8 *) dest;
    input = (const u8 *) source;
    while (total != 0) {
        *out++ = *input++;
        total--;
    }
    return dest;
}

void *memset(void *dest, s32 value, u32 total) {
    MemsetBody((u8 *) dest, value, total);
    return dest;
}

void *memchr(const void *source, s32 value, u32 total) {
    const u8 *bytes = source;
    u8 target;

    target = value;
    while (total != 0) {
        if (*bytes++ == target) {
            return (void *) (bytes - 1);
        }
        total--;
    }
    return 0;
}

u8 *MemChrBackward(const u8 *source, s32 value, u32 total) {
    u8 target;

    target = value;
    source += total;
    while (total != 0) {
        if (*--source == target) {
            return (u8 *) source;
        }
        total--;
    }
    return 0;
}

s32 MbtowcSingleByte(u16 *dest, const u8 *source, u32 limit) {
    if (source == 0) {
        return 0;
    }
    if (limit == 0) {
        return -1;
    }
    if (dest != 0) {
        *dest = *source;
    }
    if (*source == 0) {
        return 0;
    }
    return 1;
}
