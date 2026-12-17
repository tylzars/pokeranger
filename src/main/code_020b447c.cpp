#include "main/code_020b447c.h"

#pragma thumb on

// non-matching: frame, regs, order: push list is {lr}, not {r4, lr}, and sub sp, #4 and add sp, #4 are added; the call
// result is not copied to r4 and the cmp at +0x10 reads r0
BOOL func_020b447c(FSFile *a, ...) {
    u32 c;
    if ((c = func_020cb8fc(*(FSFile **) &a, *(s32 *) (&a + 1), 0)) != 0) {
        return 1;
    }
    return 0;
}
