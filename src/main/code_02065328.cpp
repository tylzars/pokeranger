#include "main/code_02065328.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/unk_types.h"
#include "main/code_02007818.h"

#pragma thumb off

s32 func_02065328(Unk0206549cB *a, void *b, Vec3 *c, Vec3 *d, s32 e, s32 f, s32 g) {
    Unk0206549c *n = a[1].mUnk_00;
    if (n != 0) {
        func_020656c8(n, &a[1]);
        func_02065700(n, a);
        func_02007830(&n->mUnk_2c, (Unk02003260A *) b);
        n->mUnk_34 = 0;
        n->mUnk_40 = 0;
        if (c != 0) {
            n->mUnk_00 = c->x;
            n->mUnk_04 = c->y;
            n->mUnk_08 = c->z;
        } else {
            Vec3 v;
            func_020d93b4(&v, 12);
            n->mUnk_00 = v.x;
            n->mUnk_04 = v.y;
            n->mUnk_08 = v.z;
        }
        if (d != 0) {
            n->mUnk_0c = d->x;
            n->mUnk_10 = d->y;
            n->mUnk_14 = d->z;
        } else {
            Vec3 v;
            func_020d93b4(&v, 12);
            n->mUnk_0c = v.x;
            n->mUnk_10 = v.y;
            n->mUnk_14 = v.z;
        }
        n->mUnk_46 = g;
        n->mUnk_18 = e;
        n->mUnk_20 = f;
        n->mUnk_24 = MUL_FIXED12_ROUNDED(n->mUnk_20, n->mUnk_18);
        n->mUnk_28 = MUL_FIXED12_ROUNDED(n->mUnk_20, n->mUnk_1c);
        n->mUnk_44 = 0x11;
        data_020f4588 = data_020f4588 + 1;
        n->mUnk_4c = data_020f4588;
        return n->mUnk_4c;
    }
    return 0;
}
