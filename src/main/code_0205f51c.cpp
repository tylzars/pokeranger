#include "main/code_0205f51c.h"

void func_0205f68c(Unk0205f51c *a, Vec3 *b) {
    if (b != 0) {
        a->mUnk_28e = 1;
        a->mUnk_294 = b->x;
        a->mUnk_298 = b->y;
        a->mUnk_29c = b->z;
    } else {
        a->mUnk_28e = 0;
    }
    a->mUnk_27c = 0;
    a->mUnk_28f = 1;
    a->mUnk_290 = 20;
    a->mUnk_244.vfunc_5(120);
}

static inline int func_0205f5f4_inline(Unk0205f51cC *p) {
    if (p != 0) {
        if (p->mUnk_0d != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_0205f5f4(Unk0205f51c *a, Vec3 *b) {
    if (b != 0) {
        a->mUnk_2ee = 1;
        a->mUnk_2f4 = b->x;
        a->mUnk_2f8 = b->y;
        a->mUnk_2fc = b->z;
    } else {
        a->mUnk_2ee = 0;
    }
    Unk0205f51cC *p = a->mUnk_04c->mUnk_1a68;
    if (func_0205f5f4_inline(p)) {
        a->mUnk_2dd = 0;
    }
    a->mUnk_2dc = 0;
    a->mUnk_2ef = 1;
    a->mUnk_2f0 = 20;
    a->mUnk_2a4.vfunc_5(120);
}

void func_0205f588(Unk0205f51c *a, Vec3 *b) {
    if (b != 0) {
        a->mUnk_34e = 1;
        a->mUnk_354 = b->x;
        a->mUnk_358 = b->y;
        a->mUnk_35c = b->z;
    } else {
        a->mUnk_34e = 0;
    }
    a->mUnk_33c = 0;
    a->mUnk_34f = 1;
    a->mUnk_350 = 20;
    a->mUnk_304.vfunc_5(120);
}

void func_0205f51c(Unk0205f51c *a, Vec3 *b) {
    if (b != 0) {
        a->mUnk_3ae = 1;
        a->mUnk_3b4 = b->x;
        a->mUnk_3b8 = b->y;
        a->mUnk_3bc = b->z;
    } else {
        a->mUnk_3ae = 0;
    }
    a->mUnk_39c = 0;
    a->mUnk_3af = 1;
    a->mUnk_3b0 = 20;
    a->mUnk_364.vfunc_5(120);
}
