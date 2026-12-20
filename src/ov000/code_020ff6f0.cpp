#include "ov000/code_020ff6f0.h"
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

static inline void func_ov000_020ffee4_inline(Unk02101820B *a, u32 b) {
    s32 c;
    s32 d;
    u32 e;
    s32 f;
    e = a->mUnk_0c;
    c = func_ov000_02100fa0(a->mUnk_08 - 1) - 2;
    d = func_ov000_02100fa0(a->mUnk_04 - 1) - 2;
    f = a->mUnk_00;
    reg_G3_TEXIMAGE_PARAM = (c << 23) | ((d << 20) | ((e >> 3) | (f << 26) | 0x40000000)) | b;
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

// non-matching: frame, regs, order: sub sp #20 vs #12; stack arguments loaded after the first division call vs into r1
// and r7 before it; first division result stored at sp+12 vs sp+0
void func_ov000_02100a5c(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    s32 i = _s32_div_f(f - 0x80000, 0x80);
    s32 j = _s32_div_f(-(g - 0x60000), 0x60);
    s32 k = Abs(_s32_div_f((d - b) << 12, 0x100));
    s32 l = Abs(_s32_div_f((e - c) << 12, 0xc0));
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_16 = (u16) (s16) (i - k) | (u16) (s16) (j + l) << 16;
    reg_G3_VTX_16 = (u16) (s16) h;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (i + k) | (u16) (s16) (j + l) << 16;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (i + k) | (u16) (s16) (j - l) << 16;
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (i - k) | (u16) (s16) (j - l) << 16;
}

// non-matching: frame, regs, order: sub sp #28 vs #20; first division results stored at sp+4 and sp+8 vs sp+0 and sp+4;
// the stack arguments: sp+52 into r1 before the first division call and sp+56 into r1 after it vs sp+44 into r1 and
// sp+48 into r6 both before it; the argument in r3 kept in r7 vs stored to sp+16
void func_ov000_02100910(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    s32 j = _s32_div_f(f - 0x80000, 0x80);
    s32 k = _s32_div_f(-(g - 0x60000), 0x60);
    s64 l = i;
    s32 m = Abs((s32) (((s64) _s32_div_f((d - b) << 12, 0x100) * l + 0x800) >> 12));
    s32 n = Abs((s32) (((s64) _s32_div_f((e - c) << 12, 0xc0) * l + 0x800) >> 12));
    u32 o = (u16) (c << 20 >> 16) << 16;
    u32 p = (u16) (b << 20 >> 16);
    reg_G3_TEXCOORD = p | o;
    u32 q = (u16) (s16) (k + n) << 16;
    reg_G3_VTX_16 = (u16) (s16) (j - m) | q;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 r = (u16) (d << 20 >> 16);
    reg_G3_TEXCOORD = r | o;
    u32 t = (u16) (s16) (j + m);
    reg_G3_VTX_XY = t | q;
    u32 u = (u16) (e << 20 >> 16) << 16;
    reg_G3_TEXCOORD = r | u;
    u32 v = (u16) (s16) (k - n) << 16;
    reg_G3_VTX_XY = t | v;
    reg_G3_TEXCOORD = p | u;
    reg_G3_VTX_XY = (u16) (s16) (j - m) | v;
}

// non-matching: frame, pool, regs, order: the locals stored at +0x88, +0xac, +0xae and +0x21e: sp+28, sp+32, sp+36 and
// sp+40 vs sp+40, sp+28, sp+32 and sp+36; the or chain after the shifts at +0x2e to +0x4a and again at +0x23e ends in
// r2 and stores r2 vs ends in r3 and stores r3; at +0xce lsrs r4,r0,#16 then adds r0,r4,#0 vs lsrs r1,r0,#16, movs
// r0,#0, lsls r4,r0,#16 and orrs r4,r1; the stores to sp+56, sp+60 and sp+64 in that order vs sp+60, sp+56 and sp+64;
// the multiply by 5 at +0x12c: ldr r1,[sp,#16] / movs r0,#5 / muls r1,r0 vs ldr r0,[sp,#16] / movs r1,#5 / muls r0,r1;
// the pool words at +0x300 and +0x320: 0 vs data_ov000_0210179c and data_ov000_021017a0
void func_ov000_021005d0(Unk020fdb7cB *a, s32 b) {
    Vec3 c;
    Vec3 d;
    Vec3 e;
    s32 f;
    s32 g;
    s32 h;
    u32 i;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    func_ov000_020ffee4_inline(&a->mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    f = _s32_div_f((b + 0x12c) * ((b + 0x12c) * (b + 0x12c)), 0x493e0);
    g = _s32_div_f(f - 250, 50);
    i = func_ov000_02100500_inline(g, data_ov000_0210179c);
    h = _s32_div_f(f, 50);
    for (; i <= h; i++) {
        Unk020b2bfc m;
        s32 n = i * 130 + 0x10e1;
        m.mUnk_00 = n;
        m.mUnk_04 = n;
        func_020d93b4(&e, 12);
        m.mUnk_04 *= 0x5d588b65;
        u32 o = m.mUnk_04;
        m.mUnk_04 *= 0x5d588b65;
        u32 p = ((o & 0xffff0000) | (m.mUnk_04 >> 16)) >> 16;
        c.x = func_ov000_02100f84(p);
        c.y = func_ov000_02100f6c(p);
        c.z = func_020b2bd4(&m, 0x1000) - 0x800;
        VEC_Normalize(&c, &c);
        d.x = 0;
        d.y = 0;
        d.z = 0x1000;
        VEC_CrossProduct(&c, &d, &d);
        VEC_Normalize(&d, &d);
        u32 q = _u32_div_f((f - i * 50) << 12, 0x12c);
        s32 r = (0x1000 - q) << 8;
        q *= 5;
        VEC_MultAdd((s32) (((s64) func_ov000_02100f84(q) * r + 0x800) >> 12), &c, &e, &e);
        VEC_MultAdd((s32) (((s64) func_ov000_02100f6c(q) * r + 0x800) >> 12), &d, &e, &e);
        s32 s;
        if (r < 100000) {
            s = func_ov000_02100f6c(_s32_div_f(r << 14, 100000));
        } else {
            s = 0x1000;
        }
        func_ov000_02100500(a, func_020b2bd4(&m, 4), e.x, e.y, _s32_div_f(e.z, 32), s);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    s32 t = 0x1000 - _u32_div_f(b << 12, 0x12c);
    s32 u = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(t))));
    s32 v = (s32) (((s64) FX_Sqrt(FX_Sqrt(t)) * u + 0x800) >> 12);
    if (v > 0) {
        v = func_020c1718(v);
    }
    func_ov000_020ffee4_inline(&a->mUnk_08, 0x200f0000);
    v = func_ov000_020ffb78_inline(data_ov000_021017a0, v);
    s32 w = v - 0x1000;
    reg_G3_MTX_SCALE = _s32_div_f(w, 4);
    reg_G3_MTX_SCALE = _s32_div_f(w, 8);
    reg_G3_MTX_SCALE = 0x1000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100b68(&a->mUnk_08, 0x80000, 0x60000, -4, v);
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

// non-matching: size: 4 bytes smaller; in each of the five blocks the or chain after the shifts writes r0/r0/r1/r2/r2
// vs r1/r1/r2/r3/r3; the word at offset 0 loaded after the shifts vs before them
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
        s32 h = _u32_div_f(g, 40) * 0x2328;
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

// non-matching: size, frame: 4 bytes smaller; the or chain after the shifts writes r0/r0/r1/r2/r2 vs r1/r1/r2/r3/r3;
// first load after the shifts vs before them; the calls after the block: adds r6,r4,#0 and muls r6,r0 at +0x1b0 vs adds
// r7 and muls r7; asrs r7,r4,#3 at +0x1b4 and asrs r1,r4,#7 at +0x1ba vs lsrs r6 and lsrs r1; movs r7,#4 vs movs r6,#4
void func_ov000_020fff9c(UnkStruct_021017fc *a, s32 b) {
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
    Unk020b2bfc c;
    s32 d;
    s32 e;
    s32 f;
    u32 g;
    u32 h;
    d = b * 4;
    c.mUnk_00 = 1;
    c.mUnk_04 = 1;
    for (g = 0; g < 12; g++) {
        s32 i = func_020b2bd4(&c, 3);
        s32 j = func_020b2bd4(&c, 0x6000);
        s32 k = func_020b2bd4(&c, 0x8000);
        func_ov000_020ffcfc(a, i, (s16) (j - 0x3000), (s16) ((d + k) & 0xfff));
    }
    e = b * 48;
    h = (b >> 3) & 3;
    if (((b >> 7) & 1) == 0) {
        h = 4;
    }
    s32 l = func_ov000_02100f84(e);
    s32 m = func_ov000_02100f6c(e);
    s32 n = func_ov000_02100f84(e);
    s64 o = (s64) l * 0x1770;
    func_ov000_020ffbf4(a, h, (s32) ((o + 0x800) >> 12), m - 0xfa0, -2, _s32_div_f(0x1000 - n, 2), 0x4000);
}

// non-matching: regs, sched: the word at offset 0 of the argument loaded after the shifts into r3 vs before them into
// r0; shift and orrs results in r2, r1, r0 vs r3, r2, r1
void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e) {
    func_ov000_020ffee4_inline(b, 0x000f0000);
    reg_G3_POLYGON_ATTR = (_s32_div_f(e * 31, 0x1000) << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(b, c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

// non-matching: size: 4 bytes larger; each case loads the word at offset 0 after the shifts vs before them; the or
// chain after the shifts writes r0/r0/r1/r2/r2 vs r1/r1/r2/r3/r3; the 64-bit multiply operands: asrs r3,r4,#31 and adds
// r2,r4,#0 at +0x17c and +0x17e after negs r0,r4 vs before it; str r0,[sp,#8] and ldr r0,[sp,#8] vs no spill to sp+8;
// asrs r6,r0,#31 vs asrs r1,r0,#31 then adds r6,r1,#0
void func_ov000_020ffcfc(UnkStruct_021017fc *a, s32 b, s32 c, s32 d) {
    s32 e;
    s64 f;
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
    s64 g = _s32_div_f(c << 8, 2);
    f = g * e;
    func_ov000_02100b68(&a->mUnk_90, (s32) ((f + 0x800) >> 12) + 0x80000, e * 150 + 0x32000, _s32_div_f(-e, 1000) - 1,
                        e * 2);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: the word at offset 0xf4 loaded after the shifts through r3 vs before them through r0;
// shift and orrs results in r2, r1, r0 vs r3, r2, r1
void func_ov000_020ffbf4(UnkStruct_021017fc *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    func_ov000_020ffee4_inline(&a->mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(g), func_ov000_02100f6c(g));
    func_ov000_02100910(&a->mUnk_f4, 0, (s16) (b * 36), 36, (s16) ((b + 1) * 36), 0x80000, 0x60000, e, f);
    G3X_InitMtxStack();
}

void func_ov000_020ffb78(s32 a, s32 b, s32 c) {
    s32 d = a * 200 + (b + c) * 0x960;
    s32 e = c + 5;
    s32 f = (c << 16) + _s32_div_f((e * func_ov000_02100f6c(d)) << 12, 0x2800);
    s32 g = func_ov000_020ffb78_inline(data_ov000_02101798, f);
    s32 h = (b << 16) + _s32_div_f((e * func_ov000_02100f84(d)) << 12, 0x2800);
    reg_G3_TEXCOORD = (u16) (h << 8 >> 16) | (u16) (g << 8 >> 16) << 16;
}

static inline s32 func_ov000_020ff6f0_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return ((u64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

// non-matching: size, frame: sub sp #196 vs #172; 0x1a bytes larger; the stores of 13 at +0x8 to sp+184 and sp+188 vs
// after the first loop to sp+164 and sp+168; the first loop locals at sp+36, 40, 44, 68, 72, 76, 80, 84, 88 and 96 vs
// sp+44, 48, 52, 68 and 76; the repeated multiplications read and write sp+188 vs sp+168, the second loop locals at
// sp+100, 104, 108, 112, 116, 176 and 180 vs sp+80, 84, 88, 92, 96, 156 and 160; the or chain after the shifts writes
// r0/r0/r1/r2/r2 vs r1/r1/r2/r3/r3
void func_ov000_020ff6f0(UnkStruct_021017fc *a, s32 b) {
    Unk020b2bfc c(13);
    Vec3 d;
    u64 e;
    u64 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    u32 k;
    u32 l;
    func_ov000_020ffee4_inline(&a->mUnk_7c, 0x000f0000);
    reg_G3_POLYGON_ATTR = 0x021f00d0;
    d.x = 0;
    d.y = 0;
    d.z = 0;
    for (i = 0; i < 12; i++) {
        reg_G3_BEGIN_VTXS = 3;
        for (j = d.x; j < 17; j++) {
            u32 p = (u16) (s16) _s32_div_f((0x60 - i * 16) << 12, 0x60) << 16;
            u32 q = (u16) (s16) _s32_div_f((0x60 - (i + 1) * 16) << 12, 0x60) << 16;
            func_ov000_020ffb78(b, (s16) j, (s16) i);
            u32 r = (u16) (s16) _s32_div_f((j * 16 - 128) << 12, 128);
            reg_G3_VTX_16 = r | p;
            reg_G3_VTX_16 = d.y;
            func_ov000_020ffb78(b, (s16) j, (s16) (i + 1));
            r |= q;
            reg_G3_VTX_16 = r;
            reg_G3_VTX_16 = d.z;
        }
        reg_G3_END_VTXS = d.z;
    }
    func_ov000_020ffee4_inline(&a->mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR =
        ((_s32_div_f(func_ov000_02100f84(b * 0xfa0) + 0x1000, 2) * 12 / 0x1000) + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100c84(&a->mUnk_90, 0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    g = b * 16;
    a->func_ov000_020ff448(0, func_ov000_02100f84(g) * 2, _s32_div_f(-func_ov000_02100f6c(g), 2), -2, 0x1000, 0x4000);
    e = 0;
    f = 0;
    for (k = 0; k < 8; k++) {
        s32 p = func_ov000_020ff6f0_inline(&c, 0x9c4);
        s32 q = func_ov000_020ff6f0_inline(&c, 0x9c4);
        s32 r = func_ov000_02100f6c(g);
        s32 s = _s32_div_f(-func_ov000_02100f84(g), 2);
        a->func_ov000_020ff448(1, q + r * 2, s + p, -1, 0x1000, 0xc000);
    }
    h = b * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    for (l = 0; l < 32; l++) {
        u32 p = (h + func_020b2bd4(&c, 0x8000)) & 0xfff;
        s32 q = func_ov000_020ff6f0_inline(&c, 0x1f4000);
        s32 r = p * 500;
        s32 s = q + func_ov000_02100f84(r) * 2;
        s32 t = func_ov000_020ff6f0_inline(&c, 0x1f4000);
        s32 u = t + func_ov000_02100f6c(r) * 2;
        a->func_ov000_020ff5d8(s, u, p, 0x1000 - func_020b2bd4(&c, 0x800));
        s32 v = p * 800;
        u32 w;
        for (w = 0; w < func_020b2bd4(&c, 4); w++) {
            s32 x = func_ov000_020ff6f0_inline(&c, 0x4000000) >> 26;
            s32 y = func_ov000_020ff6f0_inline(&c, 0x4000000) >> 14;
            s32 z = func_ov000_020ff6f0_inline(&c, 0x4000000) >> 14;
            s32 v1 = func_ov000_02100f84(v);
            s32 v2 = func_ov000_02100f6c(v);
            a->func_ov000_020ff5d8(s + z - 0x20000 + v1 * 5, u + y + 0x20000 - v2 * 5, p + x - 32,
                                   (0x1000 - func_020b2bd4(&c, 0x800)) >> 2);
        }
    }
}
