#include "main/code_020b46d8.h"
#include "code_020cbe2c.h"

#pragma thumb on

// non-matching: frame, regs, order: push {r4, r5, lr}, sub sp, #4 and add sp, #4 vs push {r4, lr}; adds r4, r1, #0 at
// +0x8 and adds r1, r4, #0 at +0x10 vs ldr r1, [sp, #12] at +0xe; no adds r0, r4, #0 before the first bl vs adds r0,
// r4, #0 at +0x6; no cmp r0, #0 and bne.n vs cmp at +0x14 and bne.n at +0x16; 7 words differ (first +0x0)
FSFile *func_020b46d8(FSFile *a, const u8 *b, ...) {
    func_020cbe2c(a);
    if (func_020b45b8(a, b) == 0) {
    }
    return a;
}
