#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off

// non-matching: size, frame: push list has fp (r11), sub sp, #24, mov fp, sp and str sp, [fp, #20] are missing; 8 bytes
// larger
void func_020dad4c(u8 *a, u8 *b, u32 c, void (*d)(void *)) {
    if (b <= a) {
        return;
    }
    do {
        b -= c;
        d(b);
    } while (b > a);
}
