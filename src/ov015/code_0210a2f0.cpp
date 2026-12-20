#include "ov015/code_0210a2f0.h"

// non-matching: size: r3, r2, r1, r4 hold the state, pointer, counter, constant where r4, r3, r2, r1 are used; 4 bytes
// smaller, no nop before the pool
u32 func_ov015_0210a2f0(u32 a, u32 b, u32 *c) {
    u32 i;
    u32 n = b >> 2;
    for (i = 0; i < n; i++) {
        u16 x;
        u16 y;
        a = a * 0x5d588b65 + 0x269ec3;
        x = a >> 16;
        a = a * 0x5d588b65 + 0x269ec3;
        y = a >> 16;
        *c ^= (x << 16) | y;
        c++;
    }
    return a;
}
