#include "main/code_02004f14.h"
#include "main/code_02004f54.h"

#pragma thumb on

// non-matching: size, frame: no sub sp, #4 and push {r4, lr} instead of push {lr}; the mask result is built with adds
// r3, r2, #0 and ands; the ldrh at +0x16 is not repeated; 4 bytes smaller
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
