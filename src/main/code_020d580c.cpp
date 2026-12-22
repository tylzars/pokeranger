#include "main/code_020d580c.h"

#pragma thumb off

char *func_020d5918(char *t, const char *s) {
    u8 *a = (u8 *) t;
    const u8 *b = (const u8 *) s;
    u8 *p;
    u8 *q;
    u32 c;

    p = a;
    do {
        c = *p++;
    } while (c != 0);
    p--;
    do {
        c = *b++;
        q = p;
        *p++ = c;
    } while (*q != 0);
    return (char *) a;
}

s32 func_020d580c(const char *h, const char *i) {
    const u8 *a = (const u8 *) h;
    const u8 *b = (const u8 *) i;
    u32 c;
    u32 d;
    s32 e;
    u32 f;
    u32 g;
    u32 w;
    u32 x;
    u32 y;
    u32 z;

    c = *a;
    d = *b;
    e = c - d;
    if (e != 0) {
        return e;
    }
    f = (u32) a & 3;
    g = (u32) b & 3;
    if (g != f) {
        goto L_bytes;
    }
    if (f != 0) {
        if (c == 0) {
            return 0;
        }
        f = 3 - f;
        if (f != 0) {
            do {
                d = *++a;
                c = *++b;
                e = d - c;
                if (e != 0) {
                    return e;
                }
                if (d == 0) {
                    return 0;
                }
                f--;
            } while (f != 0);
        }
        a++;
        b++;
    }
    c = *(u32 *) a;
    y = 0xfefefeff;
    z = 0x80808080;
    w = (c + y) & z;
    x = *(u32 *) b;
    if (w != 0) {
        goto L_tail;
    }
    if (c != x) {
        goto L_back;
    }
    do {
        c = *(u32 *) (a += 4);
        x = *(u32 *) (b += 4);
        w = (c + y) & z;
        if (w != 0) {
            goto L_tail;
        }
    } while (c == x);
L_back:
    a--;
    b--;
    goto L_bytes;
L_tail:
    c = *a;
    d = *b;
    e = c - d;
    if (e != 0) {
        return e;
    }
L_bytes:
    if (c == 0) {
        return 0;
    }
    do {
        d = *++a;
        c = *++b;
        e = d - c;
        if (e != 0) {
            return e;
        }
    } while (d != 0);
    return 0;
}
