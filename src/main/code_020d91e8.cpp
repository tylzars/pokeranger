#include "main/code_020d91e8.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *func_020d931c(u8 *a, s32 *b) {
    s32 c;
    u32 e;
    u32 d;
    u32 f;

    c = (s8) a[0];
    if ((c & 1) == 0) {
        *b = c >> 1;
        return a + 1;
    }
    d = a[1];
    if ((c & 2) == 0) {
        *b = (c >> 2) << 8 | d;
        return a + 2;
    }
    e = a[2];
    if ((c & 4) == 0) {
        *b = (c >> 3) << 16 | d << 8 | e;
        return a + 3;
    }
    f = a[3];
    *b = (c >> 3) << 24 | d << 16 | e << 8 | f;
    return a + 4;
}

u8 *func_020d9284(u8 *a, u32 *b) {
    u32 c;
    u32 e;
    u32 d;
    u32 f;

    c = a[0];
    if ((c & 1) == 0) {
        *b = c >> 1;
        return a + 1;
    }
    d = a[1];
    if ((c & 2) == 0) {
        *b = (c >> 2) << 8 | d;
        return a + 2;
    }
    e = a[2];
    if ((c & 4) == 0) {
        *b = (c >> 3) << 16 | d << 8 | e;
        return a + 3;
    }
    f = a[3];
    *b = (c >> 3) << 24 | d << 16 | e << 8 | f;
    return a + 4;
}

s32 func_020d9224(s32 a, u8 *b, u32 *c) {
    u32 e;
    u32 d;
    u8 f;

    d = *c;
    for (e = 0; e < d; e++) {
        b[e] = SwiReadByte();
        f = b[e];
        if (f == 13 || f == 10) {
            *c = e + 1;
            break;
        }
    }
    return 0;
}

s32 func_020d91f0(s32 a, u8 *b, u32 *c) {
    u32 e;
    u32 d;

    d = *c;
    for (e = 0; e < d; e++) {
        SwiWriteByte(b + e);
    }
    return 0;
}

s32 func_020d91e8() {
    return 0;
}
