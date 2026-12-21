#include "main/code_020b5148.h"
#include "code_020c80ec.h"

#pragma thumb on

// non-matching: regs, order: ldr r5, [sp, #16] at +0x4 vs adds r4, r0, #0; the counter r4 vs r5; the push list
// without r6 vs with r6; the byte copy loop counts in r6 with cmp, bgt vs r3 with cmp, bne; 4 bytes smaller; 34 words
// differ
void func_020b5148(Unk020b4f84 *a, ...) {
    Unk020b4f84 *f = a;
    u32 d = 0;
    Unk020b4f84C *e;
    s32 i;
    f->mUnk_20 = *(Unk020b4f84C **) (&a + 1);
    e = f->mUnk_20;
    f->mUnk_00 = e->mUnk_00;
    f->mUnk_04 = e->mUnk_04;
    f->mUnk_08 = e->mUnk_08;
    f->mUnk_0c = e->mUnk_0c;
    f->mUnk_10 = e->mUnk_10;
    u8 *s = e->mUnk_14;
    u8 *t = f->mUnk_14;
    for (i = 4; i > 0; i--) {
        *t++ = *s++;
    }
    f->mUnk_18 = e->mUnk_18;
    f->mUnk_1c = e->mUnk_1c;
    if (f->mUnk_00 != *(u32 *) (&a + 2)) {
        func_020c80ec();
    }
    d += 32;
    if (f->mUnk_04 != 0) {
        f->mUnk_24 = *(u8 **) (&a + 1) + d;
        d += f->mUnk_04;
    }
    if (f->mUnk_08 != 0) {
        f->mUnk_30 = (u32 *) (*(u8 **) (&a + 1) + d);
        d += f->mUnk_08 << 2;
    }
    if (f->mUnk_0c != 0) {
        f->mUnk_34 = (Unk020b4f84B *) (*(u8 **) (&a + 1) + d);
        d += f->mUnk_0c << 3;
    }
    if (f->mUnk_10 != 0) {
        f->mUnk_38 = (Unk020b4f84B *) (*(u8 **) (&a + 1) + d);
        d += f->mUnk_10 << 3;
    }
    if (d < f->mUnk_00) {
        f->mUnk_28 = *(u8 **) (&a + 1) + d;
    }
    func_020b4ffc(f);
}
