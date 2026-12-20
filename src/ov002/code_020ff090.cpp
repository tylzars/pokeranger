#include "ov002/code_020ff090.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "registers.h"
#include "main/code_0201a3d8.h"
#include "main/code_02007818.h"
#include "main/code_02058918.h"
#include "main/code_02016f20.h"
#include "main/code_0204f568.h"
#include "main/code_02044264.h"
#include "main/code_0201a104.h"
#include "main/code_02047210.h"
#include "main/code_020a5cac.h"
#include "main/code_020a5df4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020701e4.h"
#include "main/code_02017b34.h"
#include "main/code_02013eb4.h"
#include "main/code_02047c6c.h"
#include "main/code_02017b9c.h"
#include "main/code_02019218.h"
#include "main/code_020346f0.h"
#include "main/code_020a2fb4.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02059db8.h"
#include "main/code_0206450c.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_0207018c.h"
#include "main/code_0201f8d4.h"

// non-matching: pool, regs, order: the add of 0x24 into the argument is folded into the pool constant 0x6100 vs a
// separate add of #36 after the 0x1340 multiply; 72 words differ (first +0x458)
void func_ov002_020ff090(Unk020fb90c *a) {
    s32 v1;
    s32 n;
    s32 i;
    s32 v2;
    UnkStruct_020346f0 *p;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 k;
    s32 v6;
    s32 j;
    s32 m;
    Unk02003260A *r4;
    u16 r6;
    u8 b;
    Unk02003260J *v7;
    Unk02017450A s;
    Unk02003260G g[24];
    Unk02003260A *v8[24];
    Unk02003260G *v9;
    Unk02003260C *c;
    Unk02017a30 *u;
    Unk0201a5c8 *t;

    v1 = 0;
    v9 = g;
    do {
        v9->mUnk_00 = (Unk02003260A *) v1;
        v9++;
    } while (v9 != &g[24]);
    a->mUnk_2c4 = a->mUnk_1d8->vfunc_70();
    a->mUnk_2c6 = a->mUnk_1d8->vfunc_78();
    a->mUnk_2c0 = data_020f18ac->mUnk_56e4;
    a->mUnk_2c2 = a->mUnk_1f2;
    a->mUnk_2c8 = a->mUnk_1d8->vfunc_e8();
    n = a->mUnk_1d8->vfunc_140(&v7);
    for (i = 0; i < a->mUnk_1f2; i++) {
        v2 = 0;
        for (j = 0; j < n; j++) {
            if (i == v7[j].mUnk_04) {
                v2 = 1;
                break;
            }
        }
        p = a->mUnk_1d8->vfunc_11c(i);
        m = a->mUnk_21c[i].mUnk_00;
        if (m != 0) {
            v3 = data_020f398c->mUnk_00[m].mUnk_00->mUnk_22;
            r4 = 0;
            v4 = 0;
            if (v2 != 0) {
                if (v3 == p->vfunc_7()) {
                    p->vfunc_36();
                    func_0201a3d8(data_020f18b0, 0x11000002, 1);
                    if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
                        r4 = a->mUnk_21c[i].mUnk_0c.mUnk_00;
                    } else {
                        r4 = 0;
                    }
                    a->mUnk_2cc[i].mUnk_00 = m;
                    a->mUnk_2cc[i].mUnk_04 = 1;
                    func_02007830(&a->mUnk_2cc[i].mUnk_08B, 0);
                    if (a->mUnk_1c->mUnk_1a2b != 0) {
                        func_ov002_020fbaa8(a, m);
                        v4 = 1;
                    } else {
                        v5 = 0;
                        for (k = 0; k < a->mUnk_34c; k++) {
                            if (a->mUnk_370[k].mUnk_00 == -1 && a->mUnk_370[k].mUnk_02 != 0) {
                                v6 = data_020f398c->mUnk_00[a->mUnk_370[k].mUnk_02].mUnk_00->mUnk_22;
                                if (v6 == p->vfunc_7()) {
                                    a->mUnk_370[k].mUnk_02 = 0;
                                    v5 = 1;
                                    break;
                                }
                            }
                        }
                        if (v5 != 0) {
                            v4 = 1;
                        } else if (a->mUnk_214 == 0) {
                            b = a->mUnk_21c[i].mUnk_08;
                            s.mUnk_00 = m;
                            s.mUnk_04 = 1;
                            s.mUnk_08 = 0;
                            s.mUnk_24 = a->mUnk_1c->mUnk_08;
                            if (r4 != 0) {
                                s.mUnk_0c.mUnk_00 = *r4->vfunc_130();
                                s.mUnk_18 = (s32) r4->mUnk_6b8.mUnk_04;
                                s.mUnk_26 = a->mUnk_1c->mUnk_19e4 != 0 ? func_02058cf0(a->mUnk_1c->mUnk_19e4, r4) : -1;
                                r6 = r4->mUnk_478;
                            } else {
                                s.mUnk_0c.mUnk_00.x = a->mUnk_1f4.x;
                                s.mUnk_0c.mUnk_00.y = a->mUnk_1f4.y;
                                s.mUnk_0c.mUnk_00.z = a->mUnk_1f4.z;
                                s.mUnk_18 = 0x3244;
                                s.mUnk_26 = -1;
                                r6 = 0;
                            }
                            s.mUnk_28 = a->mUnk_0c;
                            s.mUnk_2c = 0;
                            s.mUnk_2a = 0;
                            func_ov002_020ff76c(a->mUnk_1ec.mUnk_00);
                            k = func_02017450(&data_020f18ac->mUnk_60dc[a->mUnk_1ec.mUnk_00], &s, r6, -1);
                            if (b != 0) {
                                func_0201772c(&data_020f18ac->mUnk_60dc[a->mUnk_1ec.mUnk_00], k, 0);
                            }
                            v4 = 1;
                        }
                    }
                }
                if (r4 != 0) {
                    func_0204f818(a->mUnk_1cB, r4);
                }
            } else {
                if (v3 == p->vfunc_7()) {
                    func_0201a3d8(data_020f18b0, 0x11000003, 1);
                    if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
                        r4 = a->mUnk_21c[i].mUnk_0c.mUnk_00;
                    } else {
                        r4 = 0;
                    }
                    a->mUnk_2cc[i].mUnk_00 = a->mUnk_21c[i].mUnk_00;
                    a->mUnk_2cc[i].mUnk_04 = 0;
                    a->mUnk_2cc[i].mUnk_08B.mUnk_00 = a->mUnk_21c[i].mUnk_0c.mUnk_00;
                    a->mUnk_2cc[i].mUnk_08B.mUnk_04 = a->mUnk_21c[i].mUnk_0c.mUnk_04;
                    if (r4 != 0) {
                        func_02044504((UnkStruct_020346f0 *) r4, p->mUnk_4a8);
                    }
                }
                func_02007830(&a->mUnk_21c[i].mUnk_0c, 0);
                a->mUnk_21c[i].mUnk_00 = 0;
            }
            if (r4 != 0) {
                if (v4 != 0 || a->mUnk_218 != 0) {
                    func_02007830(&g[v1++], r4);
                }
            }
        }
    }
    t = data_020f18b0;
    func_0201a104(t, 0x14000003, a->mUnk_1d8->vfunc_114());
    func_020476d4(data_020f44bc, a->mUnk_1d8);
    a->mUnk_1d8 = 0;
    func_020a5cac(data_020f4fb8, 0);
    func_020a5f58(data_020f4fb4, 0);
    func_020644a0(func_02064494(), 0);
    func_ov002_02106d04(a, 0);
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    a->mUnk_00->func_v43(a->mUnk_0c, 0);
    a->mUnk_00->func_v44(a->mUnk_0c, 0);
    func_02070788(data_020f4724);
    if (a->mUnk_1c->mUnk_1a2b == 0) {
        i = func_02013f6c(func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
        for (k = 0; u = &data_020f18ac->mUnk_60dc[a->mUnk_0c], k < u->mUnk_20; k++) {
            if (func_02017b74(u, k) == 0) {
                func_02047ce8(data_020f44bc, a->mUnk_0c, k, (Unk02040018E *) a->mUnk_1c);
                if (i != 0) {
                    func_02017ce8(&data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_24[k]);
                }
            }
        }
    }
    j = 0;
    for (k = 0; k < a->mUnk_34c; k++) {
        if (a->mUnk_370[k].mUnk_00 != -1) {
            Unk02003260A *q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], a->mUnk_370[k].mUnk_00);
            if (q != 0) {
                v8[j++] = q;
            }
        }
    }
    for (k = 0; k < j; k++) {
        r4 = v8[k];
        func_02017244(&data_020f18ac->mUnk_60dc[a->mUnk_0c], r4);
        if (r4 != 0) {
            r4->vfunc_04();
        }
    }
    for (k = 0; k < v1; k++) {
        Unk02003260G *q = &g[k];
        if (func_02007818(q) != 0) {
            Unk02003260A *o;
            if (func_02007818(q) != 0) {
                o = q->mUnk_00;
            } else {
                o = 0;
            }
            if (o != 0) {
                o->vfunc_04();
            }
        }
    }
    c = a->mUnk_1c;
    c->mUnk_1a1c = 1;
    c->mUnk_1a20 = 30;
}
