#include "ov015/code_0210a2f0.h"

u32 func_ov015_0210a2f0(u32 a, u32 b, u32 *c) {
    u32 i = 0;
    u32 n = b >> 2;
    u32 *p = c;
    for (; i < n; i++) {
        u16 x;
        u16 y;
        a = a * 0x5d588b65 + 0x269ec3;
        x = a >> 16;
        a = a * 0x5d588b65 + 0x269ec3;
        y = a >> 16;
        *p ^= (x << 16) | y;
        p++;
    }
    return a;
}
