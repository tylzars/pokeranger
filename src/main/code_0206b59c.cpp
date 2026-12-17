#include "main/code_0206b59c.h"

#pragma thumb off

void func_0206b6f0(Unk020698d4 *a, Unk020655e0C *b, Vec3 *c) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354) {
            n->mUnk_2e8 = c->x;
            n->mUnk_2ea = c->y;
            n->mUnk_2ec = c->z;
            func_0206d444(n);
        }
        n = n->mUnk_360;
    }
}

s32 func_0206b6ac(Unk020698d4 *a, Unk020655e0C *b) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354) {
            if (n->mUnk_339_0 != 0) {
                return n->mUnk_2e8;
            }
        }
        n = n->mUnk_360;
    }
    return 0x1000;
}

s32 func_0206b690(Unk020698d4 *a, Unk020655e0C *b, s32 c) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        n = n->mUnk_360;
    }
    return 0x1000;
}

s32 func_0206b680(Unk020698d4 *a, Unk020655e0C *b) {
    return func_0206b690(a, b, 1);
}

s32 func_0206b670(Unk020698d4 *a, Unk020655e0C *b) {
    return func_0206b690(a, b, 2);
}

void func_0206b630(Unk020698d4 *a, Unk020655e0C *b, s32 c) {
    u8 d = c;
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354) {
            n->mUnk_2f4_0 = d;
        }
        n = n->mUnk_360;
    }
}

void func_0206b59c(Unk020698d4 *a, Unk020655e0C *b, s32 c) {
    Unk020655e0B *n;
    u32 i;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (b->mUnk_04 == n->mUnk_354) {
            if (c != 0) {
                n->mUnk_84 |= 1;
            } else {
                n->mUnk_84 &= ~1;
            }
        }
    }
    for (i = 0; i < a->mUnk_1a; i++) {
        Unk0206e77c *q = &a->mUnk_04[i];
        if (q->mUnk_00 != 0) {
            if (b->mUnk_04 == q->mUnk_4c) {
                q->mUnk_3e_5 = 1;
            }
        }
    }
}
