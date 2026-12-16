#include "main/code_020b46d8.h"
#include "code_020cbe2c.h"

#pragma thumb on

// non-matching: frame, regs, order: the push list is {r4, r5, lr} with sub sp, #4 and add sp, #4 added; the second
// argument is copied to r4 and passed with adds r1, r4, #0 where it is loaded from [sp, #12]
FSFile *func_020b46d8(FSFile *a, const u8 *b, ...) {
    func_020cbe2c(a);
    if (func_020b45b8(a, b) == 0) {
    }
    return a;
}
