#include "main/code_020d5758.h"

#pragma thumb off

char *func_020d5758(char *t, s32 b) {
    u8 *a = (u8 *) t;
    u8 *p;
    u32 c;
    u8 *r;
    u8 d;

    c = *a;
    d = b;
    r = 0;
    p = a + 1;
    if (c != 0) {
        do {
            if (c == d) {
                r = p - 1;
            }
            c = *p++;
        } while (c != 0);
    }
    if (r != 0) {
        return (char *) (r);
    }
    if (d != 0) {
        return 0;
    }
    return (char *) (p - 1);
}
