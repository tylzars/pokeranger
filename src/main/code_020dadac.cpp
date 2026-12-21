#include "main/code_020dadac.h"
#include "main/code_020d580c.h"
#include "main/code_020db178.h"

#pragma thumb off
#pragma optimize_for_size off

static inline s32 func_020dae88_inline(Unk020dadacB *p, Unk020dadacB *q) {
    UnkStruct_020db2ac *t;

    t = q->mUnk_04;
    if (p != 0 && p->mUnk_04 != 0) {
        return func_020d580c(p->mUnk_04->mUnk_04, t->mUnk_04) == 0;
    }
    return 0;
}

// non-matching: regs, order: the second argument held in r5 vs r4; ldr r1, [r5] and the pool ldr at +0xe8 vs ldr r0,
// [r4] and the pool ldr into r1; ldr r1, [r0, #4] before the null test at +0xf4 vs ldr r1, [r1, #4] after it; add r4,
// r5, #16 before the loop test at +0x134 vs add r4, r4, #16 after it; 35 words differ (first +0x14)
void func_020dae88(u8 *a, Unk020dadacC *b, Unk020dadacE *c) {
    Unk020dadacB *p;
    s32 i;
    Unk020dadacF g;

    if (c->mUnk_00 == a && func_020db270(c->mUnk_04, (UnkStruct_020db2ac *) b) != 0) {
        if (c->mUnk_21 != 0) {
            c->mUnk_12 = 1;
        }
        if (c->mUnk_1c == 0) {
            return;
        }
        if (c->mUnk_14 == 0) {
            c->mUnk_14 = c->mUnk_1c;
        } else if (c->mUnk_14 != c->mUnk_1c) {
            c->mUnk_19 = 1;
        }
        if (c->mUnk_20 != 0) {
            c->mUnk_18 = 1;
        }
        return;
    }
    g.mUnk_00 = c->mUnk_1c;
    g.mUnk_04 = c->mUnk_20;
    g.mUnk_08 = c->mUnk_21;
    if (func_020db270(c->mUnk_08, (UnkStruct_020db2ac *) b) != 0) {
        if (c->mUnk_0c == 0) {
            c->mUnk_0c = a;
        } else if (c->mUnk_0c != a) {
            c->mUnk_11 = 1;
        }
        if (c->mUnk_21 != 0) {
            c->mUnk_10 = 1;
        }
        c->mUnk_1c = a;
        c->mUnk_20 = 1;
    }
    p = (Unk020dadacB *) (b->mUnk_00 - 8);
    if (func_020dae88_inline(p, &data_020f1608) != 0) {
    L1:
        s32 n = b->mUnk_0c;
        u8 e = c->mUnk_20;
        u8 f = c->mUnk_21;
        Unk020dadacD *d = b->mUnk_10;
        for (i = 0; i < n; i++, d++) {
            if ((d->mUnk_04 & 2) == 0) {
                c->mUnk_20 = 0;
                c->mUnk_21 = 0;
            }
            func_020dae88((d->mUnk_04 & 1) != 0 ? a + *(s32 *) (*(u8 **) a + (d->mUnk_04 >> 8)) : a + (d->mUnk_04 >> 8),
                          d->mUnk_00, c);
            c->mUnk_20 = e;
            c->mUnk_21 = f;
        }
    } else if (func_020dae88_inline(p, &data_020f1618) != 0) {
    L2:
        func_020dae88(a, b->mUnk_08, c);
    } else if (func_020dae88_inline(p, &data_020f1628) == 0) {
        if (func_020dae88_inline(p, &data_020f1608) != 0) {
            goto L1;
        } else if (func_020dae88_inline(p, &data_020f1618) != 0) {
            goto L2;
        }
    }
    c->mUnk_1c = g.mUnk_00;
    c->mUnk_20 = g.mUnk_04;
    c->mUnk_21 = g.mUnk_08;
}

u8 *func_020dadac(u8 **a, UnkStruct_020db2ac *b, UnkStruct_020db2ac *c) {
    Unk020dadacB *p;
    Unk020dadacE s;

    p = (Unk020dadacB *) (*a - 8);
    if (p->mUnk_04 == 0) {
        return 0;
    }
    s.mUnk_00 = (u8 *) a;
    s.mUnk_04 = b;
    s.mUnk_08 = c;
    s.mUnk_0c = 0;
    s.mUnk_10 = 0;
    s.mUnk_11 = 0;
    s.mUnk_12 = 0;
    s.mUnk_14 = 0;
    s.mUnk_18 = 0;
    s.mUnk_19 = 0;
    s.mUnk_1c = 0;
    s.mUnk_20 = 0;
    s.mUnk_21 = 1;
    func_020dae88((u8 *) a + p->mUnk_00, (Unk020dadacC *) p->mUnk_04, &s);
    if (s.mUnk_14 != 0 && s.mUnk_18 != 0 && s.mUnk_19 == 0) {
        return s.mUnk_14;
    }
    if (s.mUnk_0c != 0 && s.mUnk_10 != 0 && s.mUnk_12 != 0 && s.mUnk_11 == 0) {
        return s.mUnk_0c;
    }
    return 0;
}
