#include "main/code_0206b158.h"

#pragma thumb off

void func_0206b41c(Unk020698d4 *a, Unk0206a318C *b, void (*c)(Unk02024a4c *, Unk020655e0 *)) {
    Unk020655e0B *n;
    u32 i;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (b->mUnk_04 == n->mUnk_354) {
            func_0206e274(n, c);
        }
    }
    for (i = 0; i < a->mUnk_1a; i++) {
        Unk0206e77c *q = &a->mUnk_04[i];
        if (q->mUnk_00 != 0) {
            if (b->mUnk_04 == q->mUnk_4c) {
                q->mUnk_5c = c;
            }
        }
    }
}

void func_0206b34c(Unk020698d4 *a, Unk0206a318C *b, s32 c) {
    Unk020655e0B *n;
    u32 i;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (b->mUnk_04 == n->mUnk_354) {
            n->mUnk_33b_6 = (u8) (c == 0 ? 1 : 0);
        }
    }
    for (i = 0; i < a->mUnk_1a; i++) {
        Unk0206e77c *q = &a->mUnk_04[i];
        if (q->mUnk_00 != 0) {
            if (b->mUnk_04 == q->mUnk_4c) {
                q->mUnk_3e_7 = (u8) (c == 0 ? 1 : 0);
            }
        }
    }
}

Unk020655e0B *func_0206b314(Unk020698d4 *a, Unk0206a318C *b) {
    Unk020655e0B *n;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (b->mUnk_04 == n->mUnk_354) {
            a->mUnk_14 = 1;
            return n;
        }
    }
    return 0;
}

void func_0206b158(Unk0206a944 *a, Unk0206a318B *b, Unk020655e0B *c) {
    Unk0206549c *o;
    c->mUnk_302 = b->mUnk_2e;
    if (b->mUnk_2e != 0 && a->mUnk_00 != 0) {
        Unk02003260A *x = func_02007818(&b->mUnk_50) != 0 ? b->mUnk_50.mUnk_00 : 0;
        s32 p;
        s32 q;
        s32 t;
        c->mUnk_304 = func_02065328(a->mUnk_00, x, &b->mUnk_04, 0, 0x1000, 0x1000, b->mUnk_3a);
        o = func_0206549c(a->mUnk_00, c->mUnk_304);
        if (o != 0) {
            o->mUnk_48 = c->mUnk_2f8;
            o->mUnk_45 = b->mUnk_2e;
            o->mUnk_00 = b->mUnk_04.x;
            o->mUnk_04 = b->mUnk_04.y;
            o->mUnk_08 = b->mUnk_04.z;
            if (c->mUnk_33b_3 != 0) {
                o->mUnk_44 &= ~1;
            }
            t = c->mUnk_314 >> 4;
            p = MUL_FIXED12_ROUNDED(c->mUnk_30c, t);
            q = MUL_FIXED12_ROUNDED(c->mUnk_310, t);
            if (c->mUnk_2e8 != 0x1000) {
                p = MUL_FIXED12_ROUNDED(p, c->mUnk_2e8);
                q = MUL_FIXED12_ROUNDED(q, c->mUnk_2e8);
            }
            o->mUnk_18 = p;
            o->mUnk_1c = q;
            o->mUnk_24 = MUL_FIXED12_ROUNDED(o->mUnk_20, o->mUnk_18);
            o->mUnk_28 = MUL_FIXED12_ROUNDED(o->mUnk_20, o->mUnk_1c);
            o->mUnk_0c = b->mUnk_1c.x;
            o->mUnk_10 = b->mUnk_1c.y;
            o->mUnk_14 = b->mUnk_1c.z;
            o->mUnk_34 = c;
            if (b->mUnk_5c != 0) {
                o->mUnk_40 = b->mUnk_5c;
            }
        }
    }
}
