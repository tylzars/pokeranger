#include "main/code_02024a4c.h"
#include "main/code_02026444.h"
#include "main/code_02026570.h"
#include "main/code_02023168.h"
#include "main/code_02023760.h"
#include "main/code_0206b158.h"
#include "main/code_02001af4.h"
#include "main/code_02001000.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02074ad4.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_0206a390.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206eb08.h"
#include "main/code_0206ec18.h"
#include "main/code_0206efd8.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"
#include "fixed_vector_math_4.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "main/code_0207018c.h"
#include "main/code_020147d4.h"
#include "main/code_02065670.h"
#include "main/code_0206efac.h"

#pragma thumb off

static inline void func_020253a4_inline(Unk020655e0C *e, Unk020655e0B *p) {
    e->mUnk_00 = p;
    e->mUnk_04 = p ? p->mUnk_4c : 0;
}

void func_02025a54(Unk02022808 *a) {
    s32 x;
    s32 y;
    a->mUnk_4c81 = (func_02001af4(&data_020f1878->mUnk_54) & 0x4000) ? 1 : 0;
    a->mUnk_4c82 = (func_02001af0(&data_020f1878->mUnk_54) & 0x4000) ? 1 : 0;
    a->mUnk_4c80 = (func_02001af8(&data_020f1878->mUnk_54) & 0x4000) ? 1 : 0;
    y = (s16) data_020f1878->mUnk_54.mUnk_04;
    x = (s16) data_020f1878->mUnk_54.mUnk_02;
    if (data_020f18c8->vfunc_91(x, y) != 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_4c80 = 0;
            a->mUnk_4c81 = a->mUnk_4c80;
        }
    }
    if (data_020f4724->mUnk_204 <= 0) {
        a->mUnk_4c80 = 0;
        a->mUnk_4c81 = a->mUnk_4c80;
    }
    if (a->mUnk_4c80 != 0 && x >= 0 && x <= 255 && y >= 0 && y <= 191) {
        a->mUnk_4c84 = x;
        a->mUnk_4c86 = y;
    }
    if (a->mUnk_4c80 != 0 && a->mUnk_4c81 == 0) {
        a->mUnk_e2bc++;
        return;
    }
    a->mUnk_e2bc = 0;
}

// non-matching: size: 0x1e4 vs 0x1fc; the offset constant 0x4c1c is kept in fp and added to the element base per use vs
// the base added once outside the loop; the 24-byte element copy is separate ldr/str pairs vs strh/strh, a four-word
// ldm/stm and ldr/str; a is held in r9 vs r5; 102 words differ (first +0x8)
void func_02025858(Unk02022808 *a) {
    s32 i;
    Unk02022808B *r;
    Unk02022808B *q;
    Unk02022808C *e;
    for (i = 0; i < 5; i++) {
        e = &a->mUnk_4c14[i];
        if (e->mUnk_00 > 0) {
            switch (e->mUnk_04) {
                case 0:
                    e->mUnk_04 = e->mUnk_04 + 1;
                    break;
                case 1:
                    e->mUnk_08 += 0x2000;
                    if (e->mUnk_08 >= 0xc000) {
                        e->mUnk_04++;
                    }
                    func_020265c8(a, a->mUnk_1014[i], a->mUnk_4c14[i].mUnk_00, e->mUnk_08);
                    r = a->mUnk_1014[i];
                    q = &r[a->mUnk_4c14[i].mUnk_00];
                    q->mUnk_00 = r->mUnk_00;
                    q->mUnk_02 = r->mUnk_02;
                    q->mUnk_04 = r->mUnk_04;
                    q->mUnk_14 = r->mUnk_14;
                    break;
                case 2:
                    e->mUnk_08 -= 0x2000;
                    if (e->mUnk_08 <= 0x4000) {
                        e->mUnk_04++;
                    }
                    func_020265c8(a, a->mUnk_1014[i], a->mUnk_4c14[i].mUnk_00, e->mUnk_08);
                    r = a->mUnk_1014[i];
                    q = &r[a->mUnk_4c14[i].mUnk_00];
                    q->mUnk_00 = r->mUnk_00;
                    q->mUnk_02 = r->mUnk_02;
                    q->mUnk_04 = r->mUnk_04;
                    q->mUnk_14 = r->mUnk_14;
                    break;
                case 3:
                    e->mUnk_0c -= 0x30000;
                    if (e->mUnk_0c <= 0x100000) {
                        e->mUnk_04++;
                    }
                    break;
                default:
                    e->mUnk_00 = -1;
                    break;
            }
        }
    }
}

void func_020257e8(Unk02024a4c *a, Unk020655e0 *b) {
    Vec3 v;
    Vec3 *p;
    if (func_02065670((Unk020655e0 *) a) >= 60) {
        if (func_02065658(b) == 138) {
            p = &a->mUnk_0c;
            func_020b1468(&v, -p->x, -p->y, -p->z);
            a->mUnk_0c.x = v.x;
            a->mUnk_0c.y = v.y;
            a->mUnk_0c.z = v.z;
        }
    }
}

// non-matching: size: 28 bytes smaller; the two stores of 0 to mUnk_ddd0 are plain str/str, not movs r1, #0 / str /
// movne r1, #76 / ldrne r1, [r1] / strne / streq
void func_020254e8(Unk02022808 *a) {
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    Unk020655e0C t;
    Vec3 w;
    Vec3 d;
    Vec3 v;
    s32 m;
    v = func_02027570(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    if (a->mUnk_e1f8 == 10) {
        if (a->mUnk_1000 >= 1) {
            func_020b1468(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                          (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
            m = VEC_Mag(&d);
            if (m > 0) {
                if (m < 0x800) {
                    m = 0x800;
                }
                func_020b12fc(&d, m);
            }
            func_020b144c(&a->mUnk_e1d4, &d);
        }
        if (a->mUnk_4c81 != 0) {
            w.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x156);
            func_0206f048((Unk0206a318C *) &t,
                          func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x156, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
            a->mUnk_ddd0.mUnk_00 = t.mUnk_00;
            a->mUnk_ddd0.mUnk_04 = t.mUnk_04;
            if (func_0206efd8(&a->mUnk_ddd0)) {
                func_0206b41c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &a->mUnk_ddd0, func_020257e8);
                func_0206eb08(&a->mUnk_ddd0, 0x4cc);
            }
        } else if (a->mUnk_4c80 != 0) {
            if (func_0206efd8(&a->mUnk_ddd0)) {
                if (func_0206efac(&a->mUnk_ddd0)) {
                    func_020253a4_inline(&a->mUnk_ddd0, 0);
                } else if (a->mUnk_1000 >= 0) {
                    func_0206ec18(&a->mUnk_ddd0, &w);
                    m = func_0206ea58(&a->mUnk_ddd0) + 0x5b;
                    if (m > 0x2000) {
                        m = 0x2000;
                    }
                    func_0206eb08(&a->mUnk_ddd0, m);
                } else {
                    func_0206e888(&a->mUnk_ddd0);
                    func_020253a4_inline(&a->mUnk_ddd0, 0);
                }
            }
        } else {
            func_020253a4(a, &w, &a->mUnk_e1d4);
        }
        func_02026444(a);
        func_02023590(a);
    } else {
        func_020253a4(a, &w, &a->mUnk_e1d4);
    }
    func_020248b8(a, a->mUnk_e0f0, 6);
}

// non-matching: size, frame: 28 bytes smaller; the two stores of 0 to mUnk_ddd0 are plain str/str, not movs r1, #0 /
// str / movne r1, #76 / ldrne r1, [r1] / strne / streq
void func_020253a4(Unk02022808 *a, Vec3 *b, Vec3 *c) {
    s32 r;
    Unk020655e0C t;
    if (func_0206efd8(&a->mUnk_ddd0)) {
        if (func_0206efac(&a->mUnk_ddd0)) {
            func_020253a4_inline(&a->mUnk_ddd0, 0);
        } else {
            r = func_0206ea58(&a->mUnk_ddd0);
            func_0206b4ac((Unk0206b4ac *) &data_020f44bc->mUnk_6f2c->mUnk_19b0, (Unk0206b4acB *) &a->mUnk_ddd0);
            func_020253a4_inline(&a->mUnk_ddd0, 0);
            b->y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x157);
            func_020248fc((Unk0206a318C *) &t, a, 0x157, b, a->mUnk_e0f0, 6, c, 0x44);
            if (func_0206efd8(&t)) {
                func_0206eb08(&t, r);
            }
        }
    }
}

void func_02025140(Unk02022808 *a) {
    s32 i;
    s32 m;
    Unk020655e0C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 6) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                func_020b1468(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                              (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mUnk_e1cc += m;
                    if (a->mUnk_e1cc > 0x5000) {
                        a->mUnk_e1cc = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    func_020b12fc(&d, m);
                    func_020b144c(&a->mUnk_e1e0, &d);
                }
            } else {
                a->mUnk_e1cc -= 0x1000;
                if (a->mUnk_e1cc < 0) {
                    a->mUnk_e1cc = 0;
                }
            }
        } else {
            if (a->mUnk_4c82 != 0 && a->mUnk_e1cc >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (func_0206efd8(&a->mUnk_e168[i]) == 0) {
                        v = func_02027570(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x86);
                        func_0206f048((Unk0206a318C *) &t, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x86, 0,
                                                                         &w, &a->mUnk_e1e0, 0, 0xffff, 4, 0, 6));
                        a->mUnk_e168[i].mUnk_00 = t.mUnk_00;
                        a->mUnk_e168[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mUnk_e1cc = 0;
        }
        func_02026444(a);
        func_02023590(a);
    } else {
        a->mUnk_e1cc = 0;
    }
}

void func_02024edc(Unk02022808 *a) {
    s32 i;
    s32 m;
    Unk020655e0C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 5) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                func_020b1468(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                              (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mUnk_e1d0 += m;
                    if (a->mUnk_e1d0 > 0x5000) {
                        a->mUnk_e1d0 = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    func_020b12fc(&d, m);
                    func_020b144c(&a->mUnk_e1ec, &d);
                }
            } else {
                a->mUnk_e1d0 -= 0x1000;
                if (a->mUnk_e1d0 < 0) {
                    a->mUnk_e1d0 = 0;
                }
            }
        } else {
            if (a->mUnk_4c82 != 0 && a->mUnk_e1d0 >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (func_0206efd8(&a->mUnk_e198[i]) == 0) {
                        v = func_02027570(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x85);
                        func_0206f048((Unk0206a318C *) &t, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x85, 0,
                                                                         &w, &a->mUnk_e1ec, 0, 0xffff, 4, 0, 6));
                        a->mUnk_e198[i].mUnk_00 = t.mUnk_00;
                        a->mUnk_e198[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mUnk_e1d0 = 0;
        }
        func_02026444(a);
        func_02023590(a);
    } else {
        a->mUnk_e1d0 = 0;
    }
}

void func_02024d84(Unk02022808 *a, Vec3 *b) {
    s32 i;
    Vec3 v;
    Unk020655e0C t;
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    for (i = 0; i < 4; i++) {
        if (func_0206efd8(&a->mUnk_dd60[i].mUnk_14) == 0) {
            v.y += func_0206b98c(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x87);
            func_0206f048((Unk0206a318C *) &t,
                          func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x87, 0, &v, 0, 0, 0xffff, 4, 0, 6));
            a->mUnk_dd60[i].mUnk_14.mUnk_00 = t.mUnk_00;
            a->mUnk_dd60[i].mUnk_14.mUnk_04 = t.mUnk_04;
            if (func_0206efd8(&a->mUnk_dd60[i].mUnk_14)) {
                func_020b144c(&a->mUnk_dd60[i].mUnk_08, &v);
                a->mUnk_dd60[i].mUnk_04 = 600;
                a->mUnk_dd60[i].mUnk_00 = 0;
                break;
            }
        }
    }
}

// non-matching: size, frame: sub sp, #52 vs #84; the values stored to sp+4, sp+12 and sp+28 and loaded back are kept in
// registers vs loaded from the stack; the Vec3 copies are single loads and stores vs ldm/stm; the element address comes
// from mla vs mul and add; size 0x2d0 vs 0x338; 137 words differ (first +0x4)
void func_02024a4c(Unk02022808 *a) {
    s32 i;
    s32 k[8];
    Unk020655e0B *p;
    s32 m;
    s32 v1;
    Vec3 t;
    Vec3 o;
    Vec3 g;
    Vec3 z;
    Unk02022808L *e;
    Vec3 *q;
    i = 0;
    k[3] = 0;
    k[7] = 0;
    k[1] = 0;
    p = 0;
    k[4] = 256;
    k[6] = 192;
    k[2] = 1;
    for (; i < 4; i++) {
        e = &a->mUnk_dd60[i];
        if (func_0206efd8(&e->mUnk_14)) {
            k[0] = k[1];
            q = func_0206ebb0(&e->mUnk_14);
            if (q) {
                t = *q;
                e->mUnk_04--;
                if (e->mUnk_04 <= 0) {
                    k[0] = k[2];
                } else {
                    if (FX_Sqrt(MUL_FIXED12_NO_ROUND(e->mUnk_08.x - t.x, e->mUnk_08.x - t.x) +
                                MUL_FIXED12_NO_ROUND(e->mUnk_08.z - t.z, e->mUnk_08.z - t.z)) < 0x800) {
                        if (data_020f44bc->mUnk_6f2c) {
                            g = data_020f44bc->mUnk_6f2c->mUnk_19ec;
                        } else {
                            z.z = k[3];
                            z.y = k[3];
                            z.x = k[3];
                            g = z;
                        }
                        k[5] = func_020b2bd4(&data_020f44bc->mUnk_04, k[4]);
                        m = func_020b2bd4(&data_020f44bc->mUnk_04, k[6]);
                        func_020b1468(&o, g.x + ((k[5] + 8) << 9), k[7], g.z + ((m + 3) << 9));
                        func_020b144c(&e->mUnk_08, &o);
                    }
                    v1 = func_020c1b28(t.x - e->mUnk_08.x, t.z - e->mUnk_08.z);
                    if (v1 >= 0) {
                        m = data_020df688[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        m = -data_020df688[(((-v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    t.x += -(m << 8) >> 12;
                    if (v1 < 0) {
                        v1 = -v1;
                    }
                    t.z += -(data_020df688[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 8) >> 12;
                    func_0206ec18(&e->mUnk_14, &t);
                }
            }
            if (k[0] != 0) {
                if (func_0206efd8(&e->mUnk_14)) {
                    func_0206b4ac((Unk0206b4ac *) &data_020f44bc->mUnk_6f2c->mUnk_19b0, (Unk0206b4acB *) &e->mUnk_14);
                }
                func_020253a4_inline(&e->mUnk_14, p);
            }
        }
    }
    if (a->mUnk_e1f8 == 7) {
        func_02026444(a);
        func_02023590(a);
    }
}
