#include "main/code_0206b798.h"

#pragma thumb off

Vec3 *func_0206b874(Unk020698d4 *a, Unk020655e0C *b) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354 && n->mUnk_339_0 != 0) {
            return n->mUnk_00_v->mUnk_08(n);
        }
        n = n->mUnk_360;
    }
    return 0;
}

void func_0206b7d8(Unk020698d4 *a, Unk020655e0C *b, Vec3 *c) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354 && n->mUnk_337_4 == 9) {
            Vec3 v = n->mUnk_2d8;
            v.x += c->x;
            v.y += c->y;
            v.z += c->z;
            func_0200702c(n, &v);
        }
        n = n->mUnk_360;
    }
}

void func_0206b798(Unk020698d4 *a, Unk020655e0C *b, Vec3 *c) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (b->mUnk_04 == n->mUnk_354) {
            n->mUnk_2d8.x = c->x;
            n->mUnk_2d8.y = c->y;
            n->mUnk_2d8.z = c->z;
        }
        n = n->mUnk_360;
    }
}
