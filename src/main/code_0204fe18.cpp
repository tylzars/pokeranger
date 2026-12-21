#include "main/code_0204fe18.h"

#pragma thumb off

struct Unk0204fe18A {
    s32 x;
    s32 y;
    Unk0204fe18A() {}
};

static inline Unk0204fe18A func_0204fe18_inline(Vec3 *p) {
    Unk0204fe18A r;
    r.x = p->x;
    r.y = p->z - p->y;
    return r;
}

int func_0204fe18(Unk0204fe90 *a, Vec3 *b, Vec3 *c) {
    Unk0204fe18A p = func_0204fe18_inline(b);
    Unk0204fe18A q = func_0204fe18_inline(c);
    Vec3 v;
    s32 f = (p.x - q.x) >> 1;
    if (f < 0) {
        f = -f;
    }
    s32 g = (p.y - q.y) >> 1;
    if (g < 0) {
        g = -g;
    }
    v.x = (p.x + q.x) >> 1;
    v.y = (p.y + q.y) >> 1;
    v.z = 0;
    return func_0204fe90(a, &v, f >> 9, g >> 9);
}
