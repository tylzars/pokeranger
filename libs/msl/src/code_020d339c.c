#include "code_020d339c.h"

void func_020d350c(void) {}

// non-matching: regs: the shift of r2 by 5 at +0x40 and the decrement at +0x6c use r1 where they use r3
void func_020d3460(u8 *a, s32 b, u32 c) {
    u32 v;
    u32 j;
    u32 k;
    u32 *w;

    v = (u8) b;
    if (c >= 32) {
        k = -(s32) a & 3;
        if (k != 0) {
            c -= k;
            do {
                *a++ = (u8) v;
                k--;
            } while (k != 0);
        }
        if (v != 0) {
            v |= (v << 24) | (v << 16) | (v << 8);
        }
        w = (u32 *) a;
        for (k = c >> 5; k != 0; k--) {
            w[0] = v;
            w[1] = v;
            w[2] = v;
            w[3] = v;
            w[4] = v;
            w[5] = v;
            w[6] = v;
            w[7] = v;
            w += 8;
        }
        for (j = (c & 31) >> 2; j != 0; j--) {
            *w++ = v;
        }
        c &= 3;
        a = (u8 *) w;
    }
    if (c != 0) {
        do {
            *a++ = (u8) v;
            c--;
        } while (c != 0);
    }
}

void *func_020d3440(void *a, const void *b, u32 c) {
    u8 *d;
    const u8 *s;

    d = (u8 *) a;
    s = (const u8 *) b;
    while (c != 0) {
        *d++ = *s++;
        c--;
    }
    return a;
}

void *func_020d342c(void *a, s32 b, u32 c) {
    func_020d3460((u8 *) a, b, c);
    return a;
}

u8 *func_020d3400(const u8 *a, s32 b, u32 c) {
    u8 v;

    v = b;
    while (c != 0) {
        if (*a++ == v) {
            return (u8 *) a - 1;
        }
        c--;
    }
    return 0;
}

u8 *func_020d33d4(const u8 *a, s32 b, u32 c) {
    u8 v;

    v = b;
    a += c;
    while (c != 0) {
        if (*--a == v) {
            return (u8 *) a;
        }
        c--;
    }
    return 0;
}

s32 func_020d339c(u16 *a, const u8 *b, u32 c) {
    if (b == 0) {
        return 0;
    }
    if (c == 0) {
        return -1;
    }
    if (a != 0) {
        *a = *b;
    }
    if (*b == 0) {
        return 0;
    }
    return 1;
}
