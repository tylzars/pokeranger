#include "main/code_020b2690.h"

#pragma thumb off

UnkStruct_020b2690 *func_020b26b0(void *a, u32 b, u32 c, UnkStruct_020b2690 *d) {
    if (d->vfunc_24() <= b) {
        u32 e = d->vfunc_24();
        u32 f = d->vfunc_28();
        if (b + c <= e + f) {
            UnkStruct_020b2690 *g = d->mUnk_18;
            if (g != 0) {
                do {
                    UnkStruct_020b2690 *h = func_020b26b0(a, b, c, g);
                    if (h != 0) {
                        return h;
                    }
                    g = g->vfunc_10();
                } while (g != 0);
            }
            return d;
        }
    }
    return 0;
}

// non-matching: regs: the vtable word and the slot load at +0xc..+0x10 use r1 instead of r2; same size
void func_020b2690(Unk020b2690B *a) {
    UnkStruct_020b2690 *p = a->mUnk_00;
    p->vfunc_34();
}
