#include "main/code_0204fe18.h"

#pragma thumb off

// non-matching: frame, regs, sched: push {r4, r5, r6, lr} vs push {r4, r5, lr} at +0x0 and sub sp #16 vs #12, 26 words
// differ; the loads of the three members of b come before those of c vs after them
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
