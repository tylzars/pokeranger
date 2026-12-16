#include "main/code_020d93b4.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: size: mov r3, r0 first and the strb post-increments r3, not r0; 4 bytes larger
void func_020d93b4(void *a, u32 b) {
    u8 *p;

    p = (u8 *) a;
    if (p == 0) {
        return;
    }
    if (b == 0) {
        return;
    }
    do {
        *p++ = 0;
    } while (--b != 0);
}
