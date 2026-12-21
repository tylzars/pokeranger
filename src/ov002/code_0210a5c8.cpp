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
#include "ov002/code_020ff9c8.h"

s32 func_ov002_0210a5c8(ModeField *a, s32 b, s32 c) {
    func_02045ae8((UnkStruct_02045bc0 *) ((u8 *) a + 0x34), b, c);
    return 1;
}

s32 func_ov002_0210a5d8(ModeField *a, s32 b, u8 c) {
    func_02045af8((UnkStruct_02045bc0 *) ((u8 *) a + 0x34), b, c);
    return 1;
}

// non-matching: size, frame: the q words spilled to sp+4 and sp+8 at +0xf0 and +0xf6 vs sp+4, sp+8 and sp+12 at
// +0xec, +0x130 and +0x134; the first frame slot of the stack struct at sp+20 vs sp+24; the first q word read at +0x132
// from the frame vs from sp+4; 4 bytes smaller (0x1e8 vs 0x1ec); 81 words differ
s32 func_ov002_0210a5e8(s32 a, Unk02108820C *b, Unk02003260A *c) {
    MapMgr *d = data_020f44bc;
    Unk02003260C *o;
    Vec3 v;
    Unk020ffd24A q;
    Vec3 e;
    Vec3 s;
    s32 i;
    s32 n;
    s32 f;
    s32 h;
    s32 k;
    if (d->mUnk_6f18 != 0) {
        Unk02053e88A w = func_02053e88(d->mUnk_6f18);
        Unk020ffd24A v1;
        Vec3 u;
        Vec3 g;
        Vec3 g1;
        Vec3 g2;
        Vec3 t;
        for (i = 0; i < 4; i++) {
            if (d->mUnk_6f1c[i] != 0 && d->mUnk_6f1c[i]->vfunc_34((Vec3 *) &w) != 0) {
                o = d->mUnk_6f1c[i];
                goto found;
            }
        }
        o = 0;
    found:
        if (o != 0) {
            if (c != 0) {
                v = *c->vfunc_130();
            } else {
                t.x = o->mUnk_19ec.x + (o->mUnk_1a10 + ((b->mUnk_00 - 0x80) << 9));
                t.y = 0;
                t.z = o->mUnk_19ec.y + (o->mUnk_1a18 + ((b->mUnk_04 - 0x60) << 9));
                v1 = *(Unk020ffd24A *) &t;
                v.x = v1.mUnk_00[0];
                v.y = v1.mUnk_00[1];
                v.z = v1.mUnk_00[2];
            }
            q = *(Unk020ffd24A *) func_02017b34(&data_020f18ac->mUnk_60dc[a])->vfunc_130();
            e = v;
            u.x = q.mUnk_00[0];
            u.y = q.mUnk_00[1];
            u.z = q.mUnk_00[2];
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
                s.x = q.mUnk_00[0];
                s.y = q.mUnk_00[1];
                s.z = q.mUnk_00[2];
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
                    break;
                }
                k += 0x800;
            }
        }
    }
    return 0;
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

void func_ov002_0210a858(ModeField *a) {
    s32 e = data_020f18ac->mUnk_56e4;
    Unk020fb90c **p;
    func_020710ec((MenuMgr *) a->mUnk_bfa8);
    p = &a->mUnk_bfa4[e];
    if (*p != 0) {
        func_ov002_021000f0(*p);
    }
    ((MapMgr *) ((u8 *) a + 0x910))->func_02047f58();
    if (*p != 0) {
        func_ov002_021000ac(*p);
    }
    func_02045b4c((UnkStruct_02045bc0 *) ((u8 *) a + 0x34));
    ((UnkStruct_02063c04 *) ((u8 *) a + 0xb38c))->func_02063f3c();
}
