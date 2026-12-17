#include "main/code_02065244.h"
#include "main/code_020654c4.h"
#include "main/code_02065688.h"

#pragma thumb off

// non-matching: regs: r4 and r6 swapped between the add #4 result and the next-pointer local
void func_02065244(Unk020519ccD *a) {
    Unk0206549c *p;
    for (p = a->mUnk_0000.mUnk_00; p != 0; p = p->mUnk_3c) {
        func_02065538(p, a);
    }
    Unk0206549cB *m = &a->mUnk_0004;
    Unk0206549c *q = a->mUnk_0000.mUnk_00;
    Unk0206549c *n;
    while (q != 0) {
        n = q->mUnk_3c;
        if ((q->mUnk_44 & 4) != 0) {
            func_02065688((Unk020655e0 *) q);
            func_020656c8(q, &a->mUnk_0000);
            func_02065700(q, m);
        }
        q = n;
    }
}

void func_020652c0(Unk0206549cB *a, s32 b, s32 c) {
    Unk0206549c *p = func_0206549c(a, b);
    if (p == 0) {
        return;
    }
    if (c != 0) {
        p->mUnk_44 |= 1;
    } else {
        p->mUnk_44 &= ~1;
    }
}

void func_020652f4(Unk0206549cB *a, Unk0206549c *b) {
    b->mUnk_44 = 4;
}
