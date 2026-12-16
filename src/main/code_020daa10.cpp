#include "main/code_020daa10.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: size, frame: push list has fp (r11), sub sp, #24, mov fp, sp and str sp, [fp, #20] are missing; 8 bytes
// larger
void func_020daa10(u8 *a, u32 b, u32 c, void (*d)(void *)) {
    u8 *p;

    if (d == 0) {
        return;
    }
    p = a + b * c;
    if (b == 0) {
        return;
    }
    do {
        p -= c;
        d(p);
        b--;
    } while (b != 0);
}
