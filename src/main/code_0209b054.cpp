#include "main/code_0209b054.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "main/code_0209af3c.h"
#include "main/code_02047acc.h"

#pragma thumb on

// non-matching: regs, sched: the loop counter is in r1 and the loaded halfword at +0x30 in r0, not r0 and r1 (cmp at
// +0x42 and the add at +0x46 follow); same size
Vec3 func_0209b054(Unk020f475c *a, s32 b) {
    Vec3 v;
    Unk02003260C *c;
    Unk02003260F *g;
    Unk0209b054B *e;
    s32 i;
    u16 k;
    s32 j;
    if (b < 0x1000) {
        return func_02047acc((int) data_020f44bc, b);
    }
    j = b - 0x1000;
    func_020b1468(&v, 0, 0, 0);
    g = data_020f44bc;
    e = &a->mUnk_030[j];
    k = e->mUnk_00;
    for (i = 0; i < 4; i++) {
        c = g->mUnk_6f1c[i];
        if (c && k == c->mUnk_08) {
            goto found;
        }
    }
    c = 0;
found:
    if (c) {
        Vec3 u;
        Vec3 w = c->mUnk_19ec;
        u.x = w.x;
        u.y = w.y;
        u.z = w.z;
        func_020b144c(&v, &u);
        v.x += a->mUnk_030[j].mUnk_02 << 9;
        v.z += a->mUnk_030[j].mUnk_04 << 9;
    }
    return v;
}
