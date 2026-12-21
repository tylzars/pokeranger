#include "code_020b916c.h"
#include "code_020badb8.h"
#include "main/code_020ba154.h"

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

// non-matching: regs, sched: the mul at +0xd8: r3 vs r2; the mul at +0xdc: r1 vs r3; the sub at +0x100: r3 vs r9; 16
// words differ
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
    u32 u;
    u32 v;
    u32 x;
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
        u = q * h;
        v = (b >> 16) & 0xffff;
        while (1) {
            x = a - t;
            if ((x & 0xffff0000) != 0) {
                break;
            }
            if (u <= v + (x << 16)) {
                break;
            }
            t -= g;
            u -= h;
            q--;
        }
        t = q * h;
        u = (t & 0xffff) << 16;
        w = q * g;
        t = w + (t >> 16);
        if (b < u) {
            t++;
        }
        if (a < t) {
            a += c;
            q--;
        }
        b -= u;
        x = a - t;
        if (--i == 0) {
            break;
        }
        a = (x << 16) | (b >> 16);
        e = (q & 0xffff) << 16;
        b = (b & 0xffff) << 16;
    }
    return e | q;
}
