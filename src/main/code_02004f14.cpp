#include "main/code_02004f14.h"
#include "main/code_02004f54.h"

#pragma thumb on

// non-matching: size, frame: push {r4, lr} vs push {lr} and sub sp, #4; adds r4, r3, #0 and ands r4, r1 at +0xe vs
// ands r3, r1; no ldrh r3, [r2, #0] vs ldrh r3, [r2, #0] at +0x16; pop {r4, pc} at +0x22 vs b.n at +0x2a to the
// shared add sp, #4 and pop {pc}; 4 bytes smaller
void func_02004f14(Unk02003260A *a, int b) {
    if (b) {
        if ((a->mUnk_41c & 0x300) <= 0) {
            a->mUnk_41c |= 0x100;
            a->mUnk_449 = 0;
        }
    } else {
        func_02004f54(a, 0);
    }
}
