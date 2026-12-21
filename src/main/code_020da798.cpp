#include "main/code_020da798.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: size: 0x1e0 vs 0x1ec bytes, 24 words from +0x78; the first compares of the byte at the first pointer
// use lr vs ip; no ldrb of that byte at +0x8c vs ldrb lr, [r0]; the loop that accumulates digits loads the next byte
// into ip vs r3 and mla writes r3 vs ip; 12 bytes smaller
s32 func_020da798(const u8 *a, const u8 *b, u32 *c) {
    const u8 *p;
    u8 d;
    u8 e;
    u32 n;

    p = b;
    *c = 0;
    if (b == 0) {
        return 1;
    }
    if (*p == 'P') {
        p++;
        if (*p == 'V') {
            p++;
        }
        if (*p == 'K') {
            p++;
        }
        if (*p == 'v') {
            if (*a == 'P' || *a == '*') {
                return 1;
            }
        }
        p = b;
    }
    if (*a == '!' || *a == '*') {
        e = *a;
        d = *p++;
        a++;
        if (e != d) {
            return 0;
        }
    L840:
        do {
            e = *a;
            d = *p++;
            if (e != d) {
                goto L898;
            }
            a++;
        } while (e != '!');
        n = 0;
        while (*a != '!') {
            n = n * 10 + *a - 48;
            a++;
        }
        *c = n;
        return 1;
    L898:
        while (*a++ != '!') {
        }
        while (*a++ != '!') {
        }
        if (*a == 0) {
            return 0;
        }
        p = b + 1;
        goto L840;
    }
    while ((d = *a) == 'P' || d == 'R') {
        if (d != *p) {
            break;
        }
        p++;
        a++;
        if (*p == 'K') {
            p++;
            if (*a == 'K') {
                a++;
            }
        }
        d = *a;
        if (d == 'K') {
            return 0;
        }
        if (*p == 'V') {
            if (d == 'V') {
                a++;
            }
            p++;
        }
        if (*a == 'V') {
            return 0;
        }
    }
    if (d == *p) {
        for (;;) {
            if (d == 0) {
                return 1;
            }
            d = *++a;
            if (d != *++p) {
                break;
            }
        }
    }
    return 0;
}
