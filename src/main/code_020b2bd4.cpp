#include "main/code_020b2bd4.h"

#pragma thumb on

// non-matching: frame, order: push {lr} and sub sp, #4 vs push {r4, lr}; ldr r2, [sp, #8] at +0x6 and ldr r0, [sp,
// #8] at +0x10 vs adds r4, r0, #0 at +0x4 and adds r0, r4, #0; ldr r1, [r2, #4] and str r1, [r2, #4] vs ldr r1, [r2,
// #0] and str r1, [r2, #0] with adds r2, r4, #4; 6 words differ (first +0x0)
u32 func_020b2bd4(Unk020b2bfc *a, ...) {
    a->mUnk_04 *= 0x5d588b65;
    return (func_020b2bfc(a) * *(u32 *) (&a + 1)) >> 16;
}
