#include "code_020b916c.h"
#include "code_020badb8.h"
#include "code_020ba154.h"

s32 func_020b92ac(Unk020ba6f4 *a, Unk020b9328B *b, s32 c, Unk020ba6f4B *d) {
    Unk020ba6f4 e;
    s32 f = -1;
    func_020bbf38(&e);
    func_020bbc88(&e, 0);
    if (func_020bba08(&e, c) != 0) {
        if (func_020ba154(a, 0, &e, (Unk020ba6f4 *) b, d) != 0) {
            f = c;
        }
    }
    func_020bc018(&e);
    return f;
}

u32 func_020b916c(u32 a, u32 b, u32 c) {
    u32 g;
    u32 h;
    u32 e = 0;
    s32 i = 2;
    u32 d;
    u32 f;
    u32 w;
    u32 q;
    u32 t;
    s32 v;
    u32 x;
    u32 j;
    if (c == 0) {
        return -1;
    }
    d = func_020bc0c8(c);
    if (d != 32) {
        if (a > (1 << d)) {
            return e;
        }
    }
    f = 32 - d;
    if (a >= c) {
        a -= c;
    }
    if (f != 0) {
        a = (a << f) | (b >> (32 - f));
        c <<= f;
        b <<= f;
    }
    g = (c >> 16) & 0xffff;
    h = c & 0xffff;
    while (1) {
        if ((a >> 16) == g) {
            q = 0xffff;
        } else {
            q = a / g;
        }
        t = q * g;
        j = q * h;
        v = (b >> 16) & 0xffff;
        while (1) {
            x = a - t;
            if ((x & 0xffff0000) != 0) {
                break;
            }
            if (j <= v + (x << 16)) {
                break;
            }
            t -= g;
            j -= h;
            q--;
        }
        w = q * g;
        t = q * h;
        j = (t & 0xffff) << 16;
        w += t >> 16;
        t = w;
        if (b < j) {
            t++;
        }
        b -= j;
        if (a < t) {
            a += c;
            q--;
        }
        x = a - t;
        if (--i == 0) {
            break;
        }
        e = (q & 0xffff) << 16;
        a = (x << 16) | (b >> 16);
        b = (b & 0xffff) << 16;
    }
    return e | q;
}
