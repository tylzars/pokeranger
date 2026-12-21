#include "main/code_0204fe18.h"

#pragma thumb off

// non-matching: regs, sched: the loads of c->z and c->y (lr, r4) before those of b->x and c->x (ip, r3) vs b->x and
// c->x before c->z and c->y (r4, r2); the second difference in r5 and the sums in r4 / lr vs the second difference in
// lr and the sums in r5 / r4; 19 words differ (first +0x8)
int func_0204fe18(Unk0204fe90 *a, Vec3 *b, Vec3 *c) {
    Vec3 v;
    s32 h = b->x;
    s32 i = c->x;
    s32 k = c->z - c->y;
    s32 f = (h - i) >> 1;
    if (f < 0) {
        f = -f;
    }
    s32 j = b->z - b->y;
    s32 g = (j - k) >> 1;
    if (g < 0) {
        g = -g;
    }
    v.x = (h + i) >> 1;
    v.y = (j + k) >> 1;
    v.z = 0;
    return func_0204fe90(a, &v, f >> 9, g >> 9);
}
