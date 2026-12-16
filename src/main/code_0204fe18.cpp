#include "main/code_0204fe18.h"

#pragma thumb off

// non-matching: frame, regs, sched: push list has r6 and sub sp is #16, not #12; loads of the three members of b and c
// come in another order
int func_0204fe18(Unk0204fe90 *a, Vec3 *b, Vec3 *c) {
    Vec3 v;
    s32 h = b->x;
    s32 i = c->x;
    s32 k = c->z - c->y;
    s32 j = b->z - b->y;
    s32 f = (h - i) >> 1;
    if (f < 0) {
        f = -f;
    }
    s32 g = (j - k) >> 1;
    if (g < 0) {
        g = -g;
    }
    v.x = (h + i) >> 1;
    v.y = (j + k) >> 1;
    v.z = 0;
    return func_0204fe90(a, &v, f >> 9, g >> 9);
}
