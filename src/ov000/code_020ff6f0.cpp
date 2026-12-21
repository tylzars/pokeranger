#include "ov000/code_020ff6f0.h"
#include "main/code_020b46fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_020d93b4.h"
#include "main/code_02068fa4.h"
#include "code_020c1718.h"
#include "code_020c1750.h"
#include "code_020c39b8.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "code_020d2d1c.h"
#include "registers.h"
#include "ov000/code_020fcc28.h"
#include "ov000/code_020fda54.h"
#include "ov000/code_02100b68.h"
#include "ov000/code_02100a5c.h"

#pragma thumb on

static inline void func_ov000_020ffee4_inline2(Unk020ffee4 a, s32 b, s32 c, u32 d, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((c << 23) | ((b << 20) | ((d >> 3) | (a << 26) | 0x40000000))) | e;
}

static inline void func_ov000_020ffee4_inline(Unk02101820B *a, u32 b) {
    func_ov000_020ffee4_inline2((Unk020ffee4) a->mUnk_00, func_ov000_02100fa0(a->mUnk_04 - 1) - 2,
                                func_ov000_02100fa0(a->mUnk_08 - 1) - 2, a->mUnk_0c, b);
    if (a->mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_10 >> (4 - (a->mUnk_00 == 2));
    }
}

static inline const s32 &func_ov000_020ffb78_inline(const s32 &a, const s32 &b) {
    return a < b ? a : b;
}

static inline const s32 &func_ov000_02100500_inline(const s32 &a, const s32 &b) {
    return a < b ? b : a;
}

void func_ov000_02100a5c(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 k = Abs(((d - b) << 12) / 0x100);
    s32 l = Abs((((s32) e - c) << 12) / 0xc0);
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_16 = (u16) (s16) (f - k) | (u16) (s16) (g + l) << 16;
    reg_G3_VTX_16 = (u16) (s16) h;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g + l) << 16;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g - l) << 16;
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f - k) | (u16) (s16) (g - l) << 16;
}

void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 m = Abs((s32) ((func_020d8bb4(((d - b) << 12) / 0x100, i) + 0x800) >> 12));
    s32 n = Abs((s32) ((func_020d8bb4((((s32) e - c) << 12) / 0xc0, i) + 0x800) >> 12));
    u32 o = (u16) (s16) (c << 4) << 16;
    u32 p = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = p | o;
    u32 q = (u16) (s16) (g + n) << 16;
    u32 w = (u16) (s16) (f - m);
    reg_G3_VTX_16 = w | q;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 r = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = r | o;
    u32 t = (u16) (s16) (f + m);
    reg_G3_VTX_XY = t | q;
    u32 u = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = r | u;
    u32 v = (u16) (s16) (g - n) << 16;
    reg_G3_VTX_XY = t | v;
    reg_G3_TEXCOORD = p | u;
    reg_G3_VTX_XY = w | v;
}

static inline s32 func_ov000_021005d0_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return ((u64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

void func_ov000_021005d0(Unk020fdb7cB *a, s32 b) {
    Unk020b2bfc r;
    s32 q;
    s32 n;
    s32 k;
    u32 i;
    s32 x;
    s32 w;
    s32 y;
    s32 z;
    s32 c;
    Vec3 u;
    Vec3 v;
    Vec3 p;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    func_ov000_020ffee4_inline(&a->mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    x = (b + 300) * (b + 300) * (b + 300) / 0x493e0;
    y = (x - 250) / 50;
    i = func_ov000_02100500_inline(y, data_ov000_0210179c);
    z = x / 50;
    for (; i <= z; i++) {
        r.mUnk_00 = i * 130 + 0x10e1;
        r.mUnk_04 = i * 130 + 0x10e1;
        func_020d93b4(&p, 12);
        n = func_ov000_021005d0_inline(&r, 0x10000);
        u.x = func_ov000_02100f84(n);
        u.y = func_ov000_02100f6c(n);
        u.z = func_020b2bd4(&r, 0x1000) - 0x800;
        VEC_Normalize(&u, &u);
        v.y = 0;
        v.x = 0;
        v.z = 0x1000;
        VEC_CrossProduct(&u, &v, &v);
        VEC_Normalize(&v, &v);
        q = (u32) (x - i * 50 << 12) / 300;
        n = 0x1000 - q << 8;
        VEC_MultAdd(func_020d8bb4(func_ov000_02100f84(q = q * 5), n) + 0x800 >> 12, &u, &p, &p);
        VEC_MultAdd(func_020d8bb4(func_ov000_02100f6c(q), n) + 0x800 >> 12, &v, &p, &p);
        if (n < 100000) {
            n = func_ov000_02100f6c((n << 14) / 100000);
        } else {
            n = 0x1000;
        }
        k = func_020b2bd4(&r, 4);
        func_ov000_02100500(a, k, p.x, p.y, p.z / 32, n);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    w = (u32) (b << 12) / 300;
    w = 0x1000 - w;
    z = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(w))));
    w = func_020d8bb4(FX_Sqrt(FX_Sqrt(w)), z) + 0x800 >> 12;
    if (w > 0) {
        w = func_020c1718(w);
    }
    func_ov000_020ffee4_inline(&a->mUnk_08, 0x200f0000);
    w = func_ov000_020ffb78_inline(data_ov000_021017a0, w);
    c = w - 0x1000;
    reg_G3_MTX_SCALE = c / 4;
    reg_G3_MTX_SCALE = c / 8;
    reg_G3_MTX_SCALE = 0x1000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100b68(&a->mUnk_08, 0x80000, 0x60000, -4, w);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void func_ov000_02100500(Unk020fdb7cB *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    u32 g;
    e = func_ov000_02100500_inline(e, data_ov000_02101794);
    e = func_ov000_020ffb78_inline(data_ov000_02101790, e);
    switch (b) {
        case 0:
            g = 0x7fff;
            break;
        case 1:
            g = 0x3dff;
            break;
        case 2:
            g = 0x3fef;
            break;
        case 3:
            g = 0x7def;
            break;
    }
    s32 h = func_020c1718(e * 4 + 0x1000);
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = g;
    func_ov000_02100b68(&a->mUnk_1c, c + 0x80000, d + 0x60000, -1, (s32) (((s64) h * f + 0x800) >> 12));
    reg_G3_END_VTXS = 0;
}

void func_ov000_0210021c(UnkStruct_021017fc *a, s32 b) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0x7fff;
    a->func_v0(b);
    { func_ov000_020ffee4_inline(OFFSET_PTR(Unk02101820B, a, 0x68), 0x200f0000); }
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(OFFSET_PTR(Unk02101820B, a, 0x68), 0x80000, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    { func_ov000_020ffee4_inline(OFFSET_PTR(Unk02101820B, a, 0x18), 0x200f0000); }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(OFFSET_PTR(Unk02101820B, a, 0x18), 0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    { func_ov000_020ffee4_inline(OFFSET_PTR(Unk02101820B, a, 0x04), 0x200f0000); }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(OFFSET_PTR(Unk02101820B, a, 0x04), 0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    { func_ov000_020ffee4_inline(OFFSET_PTR(Unk02101820B, a, 0x54), 0x00050000); }
    reg_G3_POLYGON_ATTR = 0x211f40c0;
    s32 g = b - 0x1c2;
    if ((_u32_div_f(g, 40) & 15) == 0) {
        reg_G3_BEGIN_VTXS = 1;
        s32 h = (u32) g % 40 * 0x2328;
        s32 i = _u32_div_f(h, 40) - 0x1194;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = (u16) (s16) (i - 0x52c);
        reg_G3_VTX_16 = 0xfff6;
        reg_G3_TEXCOORD = 0x200;
        reg_G3_VTX_XY = (u16) (s16) (i + 0x2d4);
        reg_G3_TEXCOORD = 0x800200;
        reg_G3_VTX_XY = (u16) (s16) (i + 0x52c) | 0x3e800000;
        reg_G3_TEXCOORD = 0x800000;
        reg_G3_VTX_XY = (u16) (s16) (i - 0x2d4) | 0x3e800000;
        reg_G3_END_VTXS = 0;
    }
}

void func_ov000_020fff9c(UnkStruct_021017fc *a, u32 b) {
    Unk020b2bfc c;
    s32 q;
    s32 n;
    s32 k;
    u32 i;
    s32 s;
    s32 e;
    s32 d;
    s32 g;
    s32 h;
    s32 j;
    func_ov000_020ffee4_inline(&a->mUnk_7c, 0x000f0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&a->mUnk_7c, 0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    func_ov000_020ffee4(a, &a->mUnk_cc, 87, 18, (s16) (0x1000 - (func_ov000_02100f84(b * 8000) + 0x1000) / 4));
    func_ov000_020ffee4(a, &a->mUnk_cc, 216, 34, (s16) (0x1000 - (func_ov000_02100f84(b * 7000) + 0x1000) / 4));
    func_ov000_020ffee4(a, &a->mUnk_e0, 40, 20, (s16) (0x1000 - (func_ov000_02100f84(b * 6000) + 0x1000) / 4));
    func_ov000_020ffee4(a, &a->mUnk_e0, 15, 10, (s16) (0x1000 - (func_ov000_02100f84(b * 5000) + 0x1000) / 4));
    func_ov000_020ffee4(a, &a->mUnk_e0, 240, 15, (s16) (0x1000 - (func_ov000_02100f84(b * 4000) + 0x1000) / 4));
    s = b * 4;
    c.mUnk_00 = 1;
    c.mUnk_04 = 1;
    for (i = 0; i < 12; i++) {
        s32 x = func_020b2bd4(&c, 3);
        s32 y = func_020b2bd4(&c, 0x6000);
        s32 z = func_020b2bd4(&c, 0x8000);
        func_ov000_020ffcfc(a, x, y - 0x3000, (s + z) & 0xfff);
    }
    d = b * 48;
    e = (b >> 3) & 3;
    if (((b >> 7) & 1) == 0) {
        e = 4;
    }
    g = func_ov000_02100f84(d);
    h = func_ov000_02100f6c(d);
    j = func_ov000_02100f84(d);
    func_ov000_020ffbf4(a, e, (func_020d8bb4(g, 0x1770) + 0x800) >> 12, h - 0xfa0, -2, (0x1000 - j) / 2, 0x4000);
}

void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e) {
    func_ov000_020ffee4_inline(b, 0x000f0000);
    reg_G3_POLYGON_ATTR = (_s32_div_f(e * 31, 0x1000) << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(b, c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

void func_ov000_020ffcfc(UnkStruct_021017fc *a, s32 b, s16 c, s16 d) {
    s32 e;
    switch (b) {
        case 0: {
            func_ov000_020ffee4_inline(&a->mUnk_90, 0x200f0000);
            break;
        }
        case 1: {
            func_ov000_020ffee4_inline(&a->mUnk_a4, 0x200f0000);
            break;
        }
        case 2: {
            func_ov000_020ffee4_inline(&a->mUnk_b8, 0x200f0000);
            break;
        }
    }
    e = func_020c1718(d * 8 + 0x1000);
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    reg_G3_BEGIN_VTXS = 1;
    s32 g = (c << 8) / 2;
    s64 f = (s64) g * e;
    func_ov000_02100b68(&a->mUnk_90, (s32) ((f + 0x800) >> 12) + 0x80000, e * 150 + 0x32000, -e / 1000 - 1, e * 2);
    reg_G3_END_VTXS = 0;
}

void func_ov000_020ffbf4(UnkStruct_021017fc *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    func_ov000_020ffee4_inline(&a->mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(g), func_ov000_02100f6c(g));
    func_ov000_02100910(&a->mUnk_f4, 0, b * 36, 36, (b + 1) * 36, 0x80000, 0x60000, e, f);
    G3X_InitMtxStack();
}

void func_ov000_020ffb78(s32 a, s16 b, s16 c) {
    s32 d = a * 200 + (b + c) * 0x960;
    s32 e = c + 5;
    s32 f = (c << 16) + _s32_div_f((e * func_ov000_02100f6c(d)) << 12, 0x2800);
    s32 g = func_ov000_020ffb78_inline(data_ov000_02101798, f);
    s32 h = (b << 16) + _s32_div_f((e * func_ov000_02100f84(d)) << 12, 0x2800);
    reg_G3_TEXCOORD = (u16) (h << 8 >> 16) | (u16) (g << 8 >> 16) << 16;
}

// non-matching: frame: the slot of the word stored from b*8 is sp+64 vs sp+28, the slot of the loop counter sp+28 vs
// sp+64; 5 words differ (first +0x288)
void func_ov000_020ff6f0(UnkStruct_021017fc *a, s32 b) {
    u32 k;
    s32 t5;
    s32 t6;
    s32 s40;
    u32 v1;
    u32 v2;
    u32 v3;
    s32 s56;
    s32 s60;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 t3;
    s32 t1;
    s32 t2;
    s32 c1;
    s32 c2;
    u32 n;
    s32 t4;
    s32 s28;
    s32 i;
    s32 j;
    u32 m;
    u32 b6;
    func_ov000_020ffee4_inline(&a->mUnk_7c, 0xf0000);
    reg_G3_POLYGON_ATTR = 0x021f00d0;
    z1 = 0;
    z2 = 0;
    z0 = 0;
    for (i = 0; i < 12; i++) {
        reg_G3_BEGIN_VTXS = 3;
        j = z0;
        v1 = (u16) (s16) (((96 - i * 16) << 12) / 96) << 16;
        v2 = (u16) (s16) (((96 - (i + 1) * 16) << 12) / 96) << 16;
        do {
            func_ov000_020ffb78(b, j, i);
            v3 = (u16) (s16) (((j * 16 - 128) << 12) / 128);
            reg_G3_VTX_16 = v3 | v1;
            reg_G3_VTX_16 = z1;
            func_ov000_020ffb78(b, j, i + 1);
            v3 = v3 | v2;
            reg_G3_VTX_16 = v3;
            reg_G3_VTX_16 = z2;
            j++;
        } while (j < 17);
        reg_G3_END_VTXS = z2;
    }
    func_ov000_020ffee4_inline(&a->mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR = ((func_ov000_02100f84(b * 0xfa0) + 0x1000) / 2 * 12 / 0x1000 + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&a->mUnk_90, 0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    Unk020b2bfc r(13);
    s56 = b * 16;
    c1 = func_ov000_02100f84(s56);
    a->func_ov000_020ff448(0, c1 * 2, -func_ov000_02100f6c(s56) / 2, -2, 0x1000, 0x4000);
    for (m = 0; m < 8; m++) {
        t1 = func_ov000_021005d0_inline(&r, 0x9c4);
        t2 = func_ov000_021005d0_inline(&r, 0x9c4);
        t3 = func_ov000_02100f6c(s56);
        t4 = -func_ov000_02100f84(s56) / 2;
        a->func_ov000_020ff448(1, t2 + t3 * 2, t4 + t1, -1, 0x1000, 0xc000);
    }
    s28 = b * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    for (k = 0; k < 32; k++) {
        b6 = (s28 + func_020b2bd4(&r, 0x8000)) & 0xfff;
        t1 = func_ov000_021005d0_inline(&r, 0x1f4000);
        s60 = b6 * 500;
        t5 = t1 + func_ov000_02100f84(s60) * 2;
        t2 = func_ov000_021005d0_inline(&r, 0x1f4000);
        t6 = t2 + func_ov000_02100f6c(s60) * 2;
        a->func_ov000_020ff5d8(t5, t6, b6, 0x1000 - func_020b2bd4(&r, 0x800));
        n = 0;
        s40 = b6 * 800;
        for (; n < func_020b2bd4(&r, 4); n++) {
            t1 = func_ov000_021005d0_inline(&r, 0x40);
            t2 = func_ov000_021005d0_inline(&r, 0x40000);
            t3 = func_ov000_021005d0_inline(&r, 0x40000);
            c1 = func_ov000_02100f84(s40);
            c2 = func_ov000_02100f6c(s40);
            a->func_ov000_020ff5d8(t5 + t3 - 0x20000 + c1 * 5, t6 + t2 - 0x20000 + c2 * 5, b6 + t1 - 32,
                                   (0x1000 - func_020b2bd4(&r, 0x800)) >> 2);
        }
    }
}
