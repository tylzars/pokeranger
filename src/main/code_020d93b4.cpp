#include "main/code_020d93b4.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: order: the bne at +0x20 jumps back to +0x14 (mov r2, #0 inside the loop), not to +0x18; mov r2, #0 sits
// before the loop
u8 *func_020d93b4(void *a, u32 b) {
    u8 *p;

    p = (u8 *) a;
    if (p == 0) {
        return (u8 *) a;
    }
    if (b == 0) {
        return (u8 *) a;
    }
    do {
        *p++ = 0;
    } while (--b != 0);
    return (u8 *) a;
}
