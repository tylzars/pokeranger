#include "ov002/code_0210a5c8.h"
#include "main/code_02045a9c.h"
#include "main/code_02045bc0.h"
#include "main/code_02053e88.h"
#include "main/code_02057214.h"
#include "main/code_02048acc.h"
#include "main/code_02017b34.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_0207107c.h"
#include "main/code_02063c04.h"
#include "main/code_020b132c.h"
#include "main/code_020b126c.h"
#include "ov002/code_02108820.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_020346f0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_02049e1c.h"
#include "main/code_02001afc.h"

s32 func_ov002_0210a5c8(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    func_02045ae8((UnkStruct_02045bc0 *) ((u8 *) a + 0x34), b, c);
    return 1;
}

s32 func_ov002_0210a5d8(UnkStruct_0210b9d8 *a, s32 b, u8 c) {
    func_02045af8((UnkStruct_02045bc0 *) ((u8 *) a + 0x34), b, c);
    return 1;
}

// non-matching: size, frame: sub sp #148 vs #156; the stack struct t at sp+144 vs sp+108 and the call result w at sp+72
// vs sp+120; ldmia/stmia pair at +0xd6 (q = the vfunc_130 result) vs three ldr/str pairs; 4 bytes smaller
s32 func_ov002_0210a5e8(s32 a, Unk02108820C *b, Unk02003260A *c) {
    Unk02003260F *d = data_020f44bc;
    Unk02003260C *o;
    Vec3 v;
    Vec3 q;
    Vec3 e;
    Vec3 s;
    Vec3 u;
    Vec3 g;
    Vec3 g1;
    Vec3 g2;
    Vec3 t;
    s32 i;
    s32 n;
    s32 f;
    s32 h;
    s32 k;
    if (d->mUnk_6f18 == 0) {
        return 0;
    }
    const Vec3 &w = func_02053e88(d->mUnk_6f18);
    for (i = 0; i < 4; i++) {
        if (d->mUnk_6f1c[i] != 0 && d->mUnk_6f1c[i]->vfunc_34((Vec3 *) &w) != 0) {
            o = d->mUnk_6f1c[i];
            goto found;
        }
    }
    o = 0;
found:
    if (o == 0) {
        return 0;
    }
    if (c != 0) {
        v = *c->vfunc_130();
    } else {
        t.x = o->mUnk_19ec.x + (o->mUnk_1a10 + ((b->mUnk_00 - 0x80) << 9));
        t.y = 0;
        t.z = o->mUnk_19ec.y + (o->mUnk_1a18 + ((b->mUnk_04 - 0x60) << 9));
        Vec3 v1 = t;
        v.x = v1.x;
        v.y = v1.y;
        v.z = v1.z;
    }
    q = *func_02017b34(&data_020f18ac->mUnk_60dc[a])->vfunc_130();
    e = v;
    u = q;
    func_020b141c(&e, &u);
    e.y = 0;
    n = func_020b126c(&e);
    if (n <= 0x800) {
        return 0;
    }
    f = func_02057d9c(&v, 2) != 0 ? 1 : 0;
    h = 0;
    func_020b132c(&e);
    k = 0x800;
    for (;;) {
        s = q;
        if (k < n) {
            g1 = e;
            g = *func_020b13b4(&g1, k);
            func_020b1434(&s, &g);
        } else {
            g2 = v;
            func_020b144c(&s, &g2);
        }
        if (func_02057d9c(&s, 2) != 0) {
            if (f == 0) {
                return 1;
            }
            h = 1;
        } else if (h != 0 && f != 0) {
            return 1;
        }
        if (k > n) {
            return 0;
        }
        k += 0x800;
    }
}

s32 func_ov002_0210a7d4(UnkStruct_02007bc4 *a) {
    Unk020f398c *p;
    if (a != 0 && (a->mUnk_418 & 0x1000000) == 0) {
        if (a->vfunc_08() == 3) {
            p = data_020f398c;
            if (func_0202c43c(p, a->vfunc_10()) != 0) {
                return 1;
            }
        } else if (a->vfunc_08() == 4) {
            return func_02017794(&data_020f18ac->mUnk_60dc[a->vfunc_34()], a);
        }
    }
    return 0;
}

void func_ov002_0210a858(UnkStruct_0210b9d8 *a) {
    s32 e = data_020f18ac->mUnk_56e4;
    Unk020fb90c **p;
    func_020710ec((Unk020f4724 *) a->mUnk_bfa8);
    p = &a->mUnk_bfa4[e];
    if (*p != 0) {
        func_ov002_021000f0(*p);
    }
    ((Unk02003260F *) ((u8 *) a + 0x910))->func_02047f58();
    if (*p != 0) {
        func_ov002_021000ac(*p);
    }
    func_02045b4c((UnkStruct_02045bc0 *) ((u8 *) a + 0x34));
    ((UnkStruct_02063c04 *) ((u8 *) a + 0xb38c))->func_02063f3c();
}
