#include "main/code_020d579c.h"

#pragma thumb off

s32 func_020d57d8(const void *x, const void *y, u32 c) {
    const u8 *a = (const u8 *) x;
    const u8 *b = (const u8 *) y;
    u32 d;
    u32 e;

    if (c != 0) {
        do {
            d = *b++;
            e = *a++;
            if (e != d) {
                return e - d;
            }
            if (e == 0) {
                break;
            }
            c--;
        } while (c != 0);
    }
    return 0;
}

u8 *func_020d579c(u8 *a, s32 b) {
    u32 c;
    u8 d;
    u8 *p;

    c = *a;
    d = b;
    p = a + 1;
    if (c != 0) {
        do {
            if (c == d) {
                return p - 1;
            }
            c = *p++;
        } while (c != 0);
    }
    if (d != 0) {
        return 0;
    }
    return p - 1;
}
