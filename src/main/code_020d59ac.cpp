#include "main/code_020d59ac.h"

#pragma thumb off

char *func_020d59ac(char *h, const char *s) {
    u8 *a = (u8 *) h;
    const u8 *b = (const u8 *) s;
    u8 *d;
    u32 f;
    u32 g;
    u32 w;
    u32 y;
    u32 z;
    u32 t;

    d = a;
    f = (u32) b & 3;
    g = (u32) a & 3;
    if (g != f) {
        goto L_bytes;
    }
    if (f != 0) {
        *d = *b;
        if (*d == 0) {
            return (char *) a;
        }
        f = 3 - f;
        if (f != 0) {
            do {
                *++d = *++b;
                if (*d == 0) {
                    return (char *) a;
                }
                f--;
            } while (f != 0);
        }
        d++;
        b++;
    }
    w = *(u32 *) b;
    y = 0xfefefeff;
    z = 0x80808080;
    t = (w + y) & z;
    if (t != 0) {
        goto L_bytes;
    }
    d -= 4;
    do {
        *(u32 *) (d += 4) = w;
        w = *(u32 *) (b += 4);
        t = (w + y) & z;
    } while (t == 0);
    d += 4;
L_bytes:
    *d = *b;
    if (*d == 0) {
        return (char *) a;
    }
    do {
        *++d = *++b;
    } while (*d != 0);
    return (char *) a;
}
