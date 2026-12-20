#include "ov001/code_020fd240.h"
#include "ov001/code_020fe6b8.h"
#include "ov001/code_020feaf0.h"
#include "ov001/code_020fce5c.h"
#include "main/code_020b46fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b46fc.h"
#include "main/code_020d93b4.h"
#include "code_020d2d1c.h"
#include "code_020c39b8.h"
#include "code_020c1718.h"
#include "fixed_vector_math_4.h"
#include "code_020c1750.h"
#include "code_020c1504.h"
#include "registers.h"

extern s32 data_ov001_020feef8;
extern s32 data_ov001_020fef04;
extern s32 data_ov001_020feefc;
extern s32 data_ov001_020fef00;
extern s32 data_ov001_020fef0c;

#pragma thumb on

static inline const s32 &func_ov001_020fd6c8_inline(const s32 &x, const s32 &y) {
    return x < y ? x : y;
}

static inline const s32 &func_ov001_020fe050_inline(const s32 &x, const s32 &y) {
    return x < y ? y : x;
}

static inline u32 func_ov001_020fd744_inline2(s32 f, s32 y, s32 x, u32 p, u32 k) {
    return ((x << 23) | ((y << 20) | ((p >> 3) | (f << 26) | 0x40000000))) | k;
}

static inline void func_ov001_020fd744_inline(Unk020fb59cC *s, u32 k) {
    reg_G3_TEXIMAGE_PARAM = func_ov001_020fd744_inline2(s->mUnk_00, func_ov001_020feaf0(s->mUnk_04 - 1) - 2,
                                                        func_ov001_020feaf0(s->mUnk_08 - 1) - 2, s->mUnk_0c, k);
    if (s->mUnk_10 != -1) {
        s32 t = 0;
        if (s->mUnk_00 == 2) {
            t = 1;
        }
        reg_G3_TEXPLTT_BASE = (u32) s->mUnk_10 >> (4 - t);
    }
}

// non-matching: frame, regs, order: the frame is 20 bytes where 12 are used; the 16-bit stack argument is stored to a
// slot where it is reloaded from the argument slot at each use; the stack arguments are loaded after the first call
// where they are loaded before it; 56 words differ
void func_ov001_020fe5ac(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    s32 t1 = (f - 0x80000) / 128;
    s32 t2 = -(g - 0x60000) / 96;
    s32 q = Abs((d - b << 12) / 256);
    s32 r0 = Abs(((e - c) << 12) / 192);
    u32 v1 = (u16) (s16) (c << 4) << 16;
    u32 v2 = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = v2 | v1;
    u32 y1 = (u16) (s16) (t2 + r0) << 16;
    u32 x1 = (u16) (s16) (t1 - q);
    reg_G3_VTX_16 = x1 | y1;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 v3 = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = v3 | v1;
    u32 x2 = (u16) (s16) (t1 + q);
    reg_G3_VTX_XY = x2 | y1;
    u32 v4 = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = v3 | v4;
    u32 y2 = (u16) (s16) (t2 - r0) << 16;
    reg_G3_VTX_XY = x2 | y2;
    reg_G3_TEXCOORD = v2 | v4;
    reg_G3_VTX_XY = x1 | y2;
}

// non-matching: size, frame: the frame is 28 bytes where 20 are used; the stack arguments are loaded after the first
// call where they are loaded before it, and the r3 argument is kept in r7 where it is stored to a slot; the 16-bit
// stack argument is kept in a slot where it is reloaded; 4 bytes smaller
void func_ov001_020fe460(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    s32 t1 = (f - 0x80000) / 128;
    s32 t2 = -(g - 0x60000) / 96;
    s32 q = Abs((s32) ((func_020d8bb4((d - b << 12) / 256, i) + 0x800) >> 12));
    s32 r1 = Abs((s32) ((func_020d8bb4(((e - c) << 12) / 192, i) + 0x800) >> 12));
    u32 v1 = (u16) (s16) (c << 4) << 16;
    u32 v2 = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = v2 | v1;
    u32 y1 = (u16) (s16) (t2 + r1) << 16;
    u32 x1 = (u16) (s16) (t1 - q);
    reg_G3_VTX_16 = x1 | y1;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 v3 = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = v3 | v1;
    u32 x2 = (u16) (s16) (t1 + q);
    reg_G3_VTX_XY = x2 | y1;
    u32 v4 = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = v3 | v4;
    u32 y2 = (u16) (s16) (t2 - r1) << 16;
    reg_G3_VTX_XY = x2 | y2;
    reg_G3_TEXCOORD = v2 | v4;
    reg_G3_VTX_XY = x1 | y2;
}

static inline s32 func_ov001_020fe120_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return ((u64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

// non-matching: regs, order: the first ldr of the +0 member and the shifts follow the note on func_ov001_020fd744; the
// loop counter is in r4 where r6 and the word shifted by 8 is in r6 where r4; the asrs 31 of that word is stored to a
// slot before the multiply by 5 instead of after it; 66 words differ
void func_ov001_020fe120(Unk020fb6ccB *a, s32 b) {
    Unk020b2bfc r;
    s32 q;
    s32 n;
    s32 k;
    u32 i;
    s32 x;
    s32 w;
    s32 y;
    u32 z;
    Vec3 u;
    Vec3 v;
    Vec3 p;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    func_ov001_020fd744_inline(&a->mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    x = (b + 300) * (b + 300) * (b + 300) / 0x493e0;
    y = (x - 250) / 50;
    i = func_ov001_020fe050_inline(y, data_ov001_020fef00);
    z = x / 50;
    for (; i <= z; i++) {
        r.mUnk_00 = i * 130 + 0x10e1;
        r.mUnk_04 = i * 130 + 0x10e1;
        func_020d93b4(&p, 12);
        n = func_ov001_020fe120_inline(&r, 0x10000);
        u.x = func_ov001_020fead4(n);
        u.y = func_ov001_020feabc(n);
        u.z = func_020b2bd4(&r, 0x1000) - 0x800;
        VEC_Normalize(&u, &u);
        v.y = 0;
        v.x = 0;
        v.z = 0x1000;
        VEC_CrossProduct(&u, &v, &v);
        VEC_Normalize(&v, &v);
        q = (u32) ((x - i * 50) << 12) / 300;
        n = (0x1000 - q) << 8;
        q = q * 5;
        VEC_MultAdd((func_020d8bb4(func_ov001_020fead4(q), n) + 0x800) >> 12, &u, &p, &p);
        VEC_MultAdd((func_020d8bb4(func_ov001_020feabc(q), n) + 0x800) >> 12, &v, &p, &p);
        if (n < 100000) {
            n = func_ov001_020feabc((n << 14) / 100000);
        } else {
            n = 0x1000;
        }
        k = func_020b2bd4(&r, 4);
        func_ov001_020fe050(a, k, p.x, p.y, p.z / 32, n);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    w = 0x1000 - (u32) (b << 12) / 300;
    z = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(w))));
    w = (func_020d8bb4(FX_Sqrt(FX_Sqrt(w)), z) + 0x800) >> 12;
    if (w > 0) {
        w = func_020c1718(w);
    }
    func_ov001_020fd744_inline(&a->mUnk_08, 0x200f0000);
    w = func_ov001_020fd6c8_inline(data_ov001_020fef0c, w);
    reg_G3_MTX_SCALE = (w - 0x1000) / 4;
    reg_G3_MTX_SCALE = (w - 0x1000) / 8;
    reg_G3_MTX_SCALE = 0x1000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe6b8(&a->mUnk_08, 0x80000, 0x60000, -4, w);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void func_ov001_020fe050(Unk020fb6ccB *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    u32 v1;
    e = func_ov001_020fe050_inline(e, data_ov001_020fef04);
    e = func_ov001_020fd6c8_inline(data_ov001_020feefc, e);
    switch (b) {
        case 0:
            v1 = 0x7fff;
            break;
        case 1:
            v1 = 0x3dff;
            break;
        case 2:
            v1 = 0x3fef;
            break;
        case 3:
            v1 = 0x7def;
            break;
    }
    s32 r = func_020c1718(e * 4 + 0x1000);
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = v1;
    func_ov001_020fe6b8(&a->mUnk_1c, c + 0x80000, d + 0x60000, -1, (func_020d8bb4(r, f) + 0x800) >> 12);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: four copies of the following: the ldr of the +0 member comes after the shifts of the call
// results instead of before them; 32 words differ
void func_ov001_020fdd6c(UnkStruct_020fb59c *a, s32 b) {
    u32 r;
    u32 s;
    s32 t;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0x7fff;
    a->func_v0(b);
    func_ov001_020fd744_inline(&a->mUnk_68, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_68, 0x80000, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov001_020fd744_inline(&a->mUnk_18, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_18, 0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov001_020fd744_inline(&a->mUnk_04, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_04, 0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    func_ov001_020fd744_inline(&a->mUnk_54, 0x50000);
    reg_G3_POLYGON_ATTR = 0x211f40c0;
    r = b - 0x1c2;
    if (((r / 40) & 15) == 0) {
        reg_G3_BEGIN_VTXS = 1;
        s = r % 40 * 0x2328 / 40 - 0x1194;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = (u16) (s16) (s - 0x52c);
        reg_G3_VTX_16 = 0xfff6;
        reg_G3_TEXCOORD = 0x200;
        reg_G3_VTX_XY = (u16) (s16) (s + 0x2d4);
        reg_G3_TEXCOORD = 0x00800200;
        reg_G3_VTX_XY = (u16) (s16) (s + 0x52c) | 0x3e800000;
        reg_G3_TEXCOORD = 0x800000;
        reg_G3_VTX_XY = (u16) (s16) (s - 0x2d4) | 0x3e800000;
        reg_G3_END_VTXS = 0;
    }
}

// non-matching: regs, sched: the ldr of the +0 member comes after the shifts of the call results instead of before
// them; 8 words differ
void func_ov001_020fdaec(UnkStruct_020fb6ccC *a, u32 b) {
    Unk020b2bfc r;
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
    func_ov001_020fd744_inline(&a->mUnk_7c, 0xf0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_7c, 0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    func_ov001_020fda34(a, &a->mUnk_cc, 0x57, 0x12, 0x1000 - (func_ov001_020fead4(b * 0x1f40) + 0x1000) / 4);
    func_ov001_020fda34(a, &a->mUnk_cc, 0xd8, 0x22, 0x1000 - (func_ov001_020fead4(b * 0x1b58) + 0x1000) / 4);
    func_ov001_020fda34(a, &a->mUnk_e0, 0x28, 0x14, 0x1000 - (func_ov001_020fead4(b * 0x1770) + 0x1000) / 4);
    func_ov001_020fda34(a, &a->mUnk_e0, 0xf, 0xa, 0x1000 - (func_ov001_020fead4(b * 0x1388) + 0x1000) / 4);
    func_ov001_020fda34(a, &a->mUnk_e0, 0xf0, 0xf, 0x1000 - (func_ov001_020fead4(b * 0xfa0) + 0x1000) / 4);
    s = b * 4;
    r.mUnk_00 = 1;
    r.mUnk_04 = 1;
    for (i = 0; i < 12; i++) {
        s32 x = func_020b2bd4(&r, 3);
        s32 y = func_020b2bd4(&r, 0x6000);
        s32 z = func_020b2bd4(&r, 0x8000);
        func_ov001_020fd84c(a, x, y - 0x3000, (s + z) & 0xfff);
    }
    d = b * 0x30;
    e = (b >> 3) & 3;
    if (((b >> 7) & 1) == 0) {
        e = 4;
    }
    g = func_ov001_020fead4(d);
    h = func_ov001_020feabc(d);
    j = func_ov001_020fead4(d);
    func_ov001_020fd744(a, e, (func_020d8bb4(g, 0x1770) + 0x800) >> 12, h - 0xfa0, -2, (0x1000 - j) / 2, 0x4000);
}

// non-matching: regs, sched: the ldr of the +0 member comes after the shifts of the call results instead of before
// them; 8 words differ
void func_ov001_020fda34(UnkStruct_020fb6ccC *a, Unk020fb59cC *b, s32 c, s32 d, s16 e) {
    func_ov001_020fd744_inline(b, 0xf0000);
    reg_G3_POLYGON_ATTR = (e * 31 / 0x1000 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(b, c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: three copies of the following: the ldr of the +0 member comes after the shifts of the call
// results instead of before them; 27 words differ
void func_ov001_020fd84c(UnkStruct_020fb6ccC *a, s32 b, s16 c, s16 d) {
    Unk020fb59cC *s;
    s32 r;
    switch (b) {
        case 0:
            func_ov001_020fd744_inline(&a->mUnk_90, 0x200f0000);
            break;
        case 1:
            func_ov001_020fd744_inline(&a->mUnk_a4, 0x200f0000);
            break;
        case 2:
            func_ov001_020fd744_inline(&a->mUnk_b8, 0x200f0000);
            break;
    }
    r = func_020c1718(d * 8 + 0x1000);
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe6b8(&a->mUnk_90, ((func_020d8bb4((c << 8) / 2, r) + 0x800) >> 12) + 0x80000, r * 150 + 0x32000,
                        -r / 1000 - 1, r * 2);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: the ldr of the +0 member comes after the shifts of the call results instead of before
// them; 9 words differ
void func_ov001_020fd744(UnkStruct_020fb6ccC *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    func_ov001_020fd744_inline(&a->mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020fead4(g), func_ov001_020feabc(g));
    func_ov001_020fe460(&a->mUnk_f4, 0, b * 36, 36, (b + 1) * 36, 0x80000, 0x60000, e, f);
    G3X_InitMtxStack();
}

void func_ov001_020fd6c8(s32 a, s16 b, s16 c) {
    s32 r7 = a * 200 + (b + c) * 0x960;
    s32 r4 = c + 5;
    s32 v = (c << 16) + (r4 * func_ov001_020feabc(r7) << 12) / 0x2800;
    s32 r5 = func_ov001_020fd6c8_inline(data_ov001_020feef8, v);
    u32 v1 = (u16) (s16) (((b << 16) + (r4 * func_ov001_020fead4(r7) << 12) / 0x2800) >> 8);
    u32 v2 = (u16) (s16) (r5 >> 8) << 16;
    reg_G3_TEXCOORD = v1 | v2;
}

// non-matching: frame, regs, order: two copies of the following: the ldr of the +0 member comes after the shifts of the
// call results instead of before them; the slot of the word stored from b*8 is sp+64 where sp+28 and the slots of the
// other local words are 4 bytes lower; 47 words differ
void func_ov001_020fd240(UnkStruct_020fb6ccC *a, s32 b) {
    s32 t5;
    s32 t6;
    s32 s40;
    u32 v1;
    u32 v2;
    u32 v3;
    s32 s56;
    s32 s60;
    u32 k;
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
    Unk020b2bfc r;
    func_ov001_020fd744_inline(&a->mUnk_7c, 0xf0000);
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
            func_ov001_020fd6c8(b, j, i);
            v3 = (u16) (s16) (((j * 16 - 128) << 12) / 128);
            reg_G3_VTX_16 = v3 | v1;
            reg_G3_VTX_16 = z1;
            func_ov001_020fd6c8(b, j, i + 1);
            v3 = v3 | v2;
            reg_G3_VTX_16 = v3;
            reg_G3_VTX_16 = z2;
            j++;
        } while (j < 17);
        reg_G3_END_VTXS = z2;
    }
    func_ov001_020fd744_inline(&a->mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR = ((func_ov001_020fead4(b * 0xfa0) + 0x1000) / 2 * 12 / 0x1000 + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe7d4(&a->mUnk_90, 0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    r.mUnk_00 = 13;
    r.mUnk_04 = 13;
    s56 = b * 16;
    c1 = func_ov001_020fead4(s56);
    func_ov001_020fcf98(a, 0, c1 * 2, -func_ov001_020feabc(s56) / 2, -2, 0x1000, 0x4000);
    for (m = 0; m < 8; m++) {
        t1 = func_ov001_020fe120_inline(&r, 0x9c4);
        t2 = func_ov001_020fe120_inline(&r, 0x9c4);
        t3 = func_ov001_020feabc(s56);
        t4 = -func_ov001_020fead4(s56) / 2;
        func_ov001_020fcf98(a, 1, t2 + t3 * 2, t4 + t1, -1, 0x1000, 0xc000);
    }
    s28 = b * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    for (k = 0; k < 32; k++) {
        b6 = (s28 + func_020b2bd4(&r, 0x8000)) & 0xfff;
        t1 = func_ov001_020fe120_inline(&r, 0x1f4000);
        s60 = b6 * 500;
        t5 = t1 + func_ov001_020fead4(s60) * 2;
        t2 = func_ov001_020fe120_inline(&r, 0x1f4000);
        t6 = t2 + func_ov001_020feabc(s60) * 2;
        func_ov001_020fd128(a, t5, t6, b6, 0x1000 - func_020b2bd4(&r, 0x800));
        s40 = b6 * 800;
        for (n = 0; n < func_020b2bd4(&r, 4); n++) {
            t1 = func_ov001_020fe120_inline(&r, 0x40);
            t2 = func_ov001_020fe120_inline(&r, 0x40000);
            t3 = func_ov001_020fe120_inline(&r, 0x40000);
            c1 = func_ov001_020fead4(s40);
            c2 = func_ov001_020feabc(s40);
            func_ov001_020fd128(a, t5 + t3 - 0x20000 + c1 * 5, t6 + t2 - 0x20000 + c2 * 5, b6 + t1 - 32,
                                (0x1000 - func_020b2bd4(&r, 0x800)) >> 2);
        }
    }
}
