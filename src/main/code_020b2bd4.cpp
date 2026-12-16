#include "main/code_020b2bd4.h"

#pragma thumb on

// non-matching: frame, order: the pointer argument is read from the stack at +0x6 and +0x10 instead of staying in r4;
// push list has no r4 and sub sp, #4 is added; ldr r1, [r2, #4] and str r1, [r2, #4] use offset 4 from r2; r2 would be
// r4 + 4 with offset 0
u32 func_020b2bd4(Unk020b2bfc *a, ...) {
    a->mUnk_04 *= 0x5d588b65;
    return (func_020b2bfc(a) * *(u32 *) (&a + 1)) >> 16;
}
