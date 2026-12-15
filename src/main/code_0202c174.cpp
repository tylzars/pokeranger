#include "main/code_0202c174.h"

#pragma thumb off

u32 func_0202c174(u32 a, u32 b, u32 c, u32 d) {
    u32 r = (d << 6) + (c << 1);
    if (d >= 32) {
        r += 0x800;
    }
    if (c >= 32) {
        r += 0x7c0;
    }
    return r;
}
