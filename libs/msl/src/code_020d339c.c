#include "code_020d339c.h"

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

void *func_020d3440(void *dest, const void *source, u32 total) {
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

void *func_020d342c(void *dest, s32 value, u32 total) {
    MemsetBody((u8 *) dest, value, total);
    return dest;
}

u8 *func_020d3400(const u8 *source, s32 value, u32 total) {
    u8 target;

    target = value;
    while (total != 0) {
        if (*source++ == target) {
            return (u8 *) source - 1;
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

s32 func_020d339c(u16 *dest, const u8 *source, u32 limit) {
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
