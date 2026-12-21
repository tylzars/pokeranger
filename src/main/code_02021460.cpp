#include "main/code_02021460.h"
#include "main/code_02023760.h"
#include "main/code_02020ea8.h"
#include "main/code_02040018.h"
#include "registers.h"
#include "main/code_02074ad4.h"

#pragma thumb off

void func_02021cac() {
    reg_G3_MTX_POP = 1;
}

void func_02021c70(Unk02022808 *a) {
    if (a->mUnk_0004.func_v0() == 0) {
        return;
    }
    func_0202173c(a);
    a->mUnk_0004.func_v1();
}

void func_02021c6c() {}

void func_02021b80(Unk02022808 *a) {
    Unk020b63a0 *p;
    s32 i;
    s32 t = a->mUnk_e3c0 != 0;
    if (t != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 0x10;
    } else {
        reg_G3X_DISP3DCNT = reg_G3X_DISP3DCNT & 0xcfef;
    }
    reg_G3_LIGHT_VECTOR = 0x7fc00;
    reg_G3_COLOR = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    i = a->mUnk_e1f8;
    if (a->mUnk_004c[i] == 0) {
        i = 0;
    }
    p = &a->mUnk_0094[i];
    reg_G3_TEXIMAGE_PARAM = 0x4c920000 | (func_020b63b8(p) >> 3);
    reg_G3_TEXPLTT_BASE = func_020b63a0(p) >> 4;
}

void func_02021b64(Unk02022808 *a, Unk02022808B *b, s32 c, s16 d, u8 e) {
    func_020218ac(a, b, c, d, e);
}

void func_02021b40(Unk02022808 *a, Unk02022808B *b, s32 c, s16 d, u8 e) {
    if (b != 0) {
        func_020218ac(a, b, c, d, e);
    }
}

// non-matching: frame, regs, order: sub r7, r7, #524288 at +0x60 vs sub r9, r7, #524288 at +0x58; lsl r3, r3, #16 at
// +0x78 vs the same before the ldr r4, [r1, #16]; str sl, [sp, #24] at +0xb0 vs str r9, [sp, #24] at +0x8c; ldr r4,
// [pc] at +0xd0 vs ldr r3, [pc]; mla of the element address before the store to reg_G3_POLYGON_ATTR vs after it; 53
// words differ (first +0x58)
void func_020218ac(Unk02022808 *a, Unk02022808B *b, s32 c, s16 d, u8 e) {
    s32 f = 0xf800;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    if (e != 0) {
        if (a->mUnk_e1f8 != 3 && a->mUnk_e1f8 != 6) {
            f = (((a->mUnk_e2b4 >> 12) & 15) << 12) - 0x800;
        }
        a->mUnk_e2b4 = a->mUnk_e2b4 - 0x1000;
    }
    h = ((b->mUnk_04.mUnk_00 - 0x80000) << 9) >> 16;
    i = ((b->mUnk_04.mUnk_04 - 0x60000) << 9) >> 16;
    j = ((b->mUnk_04.mUnk_08 - 0x80000) << 9) >> 16;
    k = ((b->mUnk_04.mUnk_0c - 0x60000) << 9) >> 16;
    g = 4;
    for (l = 1; l <= c; l++) {
        Unk02022808B *p = &b[l];
        s32 m;
        s32 n;
        s32 o;
        s32 q;
        s32 r;
        s32 t;
        reg_G3_POLYGON_ATTR = 0x1f00c0 | (g << 24);
        if (f > 0x20000) {
            f -= 0x20000;
        }
        m = ((p->mUnk_04.mUnk_00 - 0x80000) << 9) >> 16;
        n = ((p->mUnk_04.mUnk_04 - 0x60000) << 9) >> 16;
        o = ((p->mUnk_04.mUnk_08 - 0x80000) << 9) >> 16;
        q = ((p->mUnk_04.mUnk_0c - 0x60000) << 9) >> 16;
        r = f;
        f += p->mUnk_14;
        t = (u16) ((r << 8) >> 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0xfff8 | (t << 16);
        reg_G3_VTX_16 = (u16) h | ((u16) i << 16);
        reg_G3_VTX_16 = (u16) d;
        r = (u16) ((f << 8) >> 16);
        reg_G3_TEXCOORD = 0xfff8 | (r << 16);
        reg_G3_VTX_XY = (u16) m | ((u16) n << 16);
        reg_G3_TEXCOORD = (r << 16) | 0xf8;
        reg_G3_VTX_XY = (u16) o | ((u16) q << 16);
        reg_G3_TEXCOORD = (t << 16) | 0xf8;
        reg_G3_VTX_XY = (u16) j | ((u16) k << 16);
        h = m;
        i = n;
        j = o;
        k = q;
        reg_G3_END_VTXS = 0;
        if (a->mUnk_e3c4 != 0) {
            g++;
            if (g > 15) {
                g = 4;
            }
        }
    }
}

void func_02021830(Unk02022808 *a) {
    func_02021e14(a);
    func_02021b80(a);
    if (a->mUnk_1000 >= 1) {
        if (data_020f1878->mUnk_b0 == 0) {
            func_02021b64(a, a->mUnk_0400, a->mUnk_1000, 0, 1);
        } else {
            func_02021b40(a, a->mUnk_0400, a->mUnk_1000, 0, 1);
        }
    }
}

void func_0202173c(Unk02022808 *a) {
    s32 i;
    s32 n;
    s32 z = 0;
    s32 y = 0;
    func_02021b80(a);
    reg_G3_TEXPLTT_BASE = func_020b63a0(&a->mUnk_0094[18]) >> 4;
    for (i = 0; i < a->mUnk_4c7c; i++) {
        u8 *r = (u8 *) a + i * 20;
        n = *(s32 *) (r + 0x4c14);
        if (n >= 1) {
            s32 x = *(s32 *) (r + 0x4c20) >> 16;
            reg_G3_COLOR = (u16) (x | (x << 5) | (x << 10));
            if (data_020f1878->mUnk_b0 == 0) {
                func_02021b64(a, a->mUnk_1014[i], n, *(s16 *) (r + 0x4c24), y);
            } else {
                func_02021b40(a, a->mUnk_1014[i], n, *(s16 *) (r + 0x4c24), z);
            }
        }
    }
}

static inline Vec3 func_02021460_inline() {
    Vec3 u;
    if (data_020f44bc->mUnk_6f2c != 0) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    u.z = 0;
    u.y = 0;
    u.x = 0;
    return u;
}

s32 func_02021460(Unk02022808 *a, Unk02022808B *b, s32 c) {
    Vec3 v;
    UnkStruct_020346f0 *l[10];
    UnkStruct_020346f0 *p;
    s32 n;
    s32 m;
    s32 i;
    s32 k;
    Unk02022808B *f;
    v = func_02021460_inline();
    n = 0;
    for (p = ((const Unk02003260F *) data_020f44bc)->mUnk_6f2c->vfunc_10()->mUnk_00; p != 0; p = p->mUnk_490) {
        if ((p->mUnk_418 & 16) != 0 && (p->mUnk_2bf & 1) != 0 && p->mUnk_636 == 0 && p->mUnk_639 == 0 &&
            func_020444cc(p) != 0) {
            Vec3 *q = p->vfunc_80();
            s32 x = q->x - v.x - 0x1000 >> 9;
            s32 z = q->z - q->y - v.z - 0x600 >> 9;
            s32 h = 0;
            s32 e;
            s32 d;
            for (d = 0; d < c - 1; d++) {
                f = (Unk02022808B *) (&b[d]);
                if (func_01ffa668(x, z, -100, z, (s16) f->mUnk_00, (s16) f->mUnk_02, (s16) b[d + 1].mUnk_00,
                                  (s16) b[d + 1].mUnk_02)) {
                    h++;
                }
            }

            if ((h & 1) == 0) {
                e = 0;
            } else {
                h = 0;
                for (d = 0; d < c - 1; d++) {
                    f = (Unk02022808B *) (&b[d]);
                    if (func_01ffa668(x, z, x, -100, (s16) f->mUnk_00, (s16) f->mUnk_02, (s16) b[d + 1].mUnk_00,
                                      (s16) b[d + 1].mUnk_02)) {
                        h++;
                    }
                }

                if ((h & 1) != 0) {
                    e = 1;
                } else {
                    e = 0;
                }
            }
            if (e != 0) {
                l[n] = p;
                n++;
            }
        }
    }

    m = -1;
    for (i = 0; i < n; i++) {
        UnkStruct_020346f0 *r = l[i];
        func_02021130(a, 1, r, &m, n);
        if (a->mUnk_e1f8 == 1) {
            func_02020ea8(a, r, n);
        }
    }

    if (n <= 0) {
        return 0;
    }
    a->mUnk_0178[1].func_v2(m);
    return 1;
}
