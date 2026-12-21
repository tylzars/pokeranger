#include "main/code_02053dd0.h"
#include "main/code_020b132c.h"
#include "main/code_02053e88.h"

#pragma thumb on

static inline void func_02053dd0_inline(Vec3 *d, Vec3 p) {
    d->x = p.x;
    d->y = p.y;
    d->z = p.z;
}

Unk02053e88A func_02053dd0(u8 *a, Unk02003260C *b) {
    Vec3 v = func_02053e88(a);
    Vec3 q;
    Vec3 t;
    if (b) {
        func_02053dd0_inline(&q, b->mUnk_19ec);
        func_02053dd0_inline(&t, b->mUnk_19f8);
        func_020b1434(&t, &q);
        q.x += 0x10000;
        q.z += 0xc000;
        t.x -= 0x10000;
        t.z -= 0xc000;
        if (v.x < q.x) {
            v.x = q.x;
        } else if (v.x > t.x) {
            v.x = t.x;
        }
        if (v.z < q.z) {
            v.z = q.z;
        } else if (v.z > t.z) {
            v.z = t.z;
        }
    }
    return (Unk02053e88A &) v;
}
