#include "main/code_02067f04.h"
#include "main/code_02067a20.h"
#include "main/code_02066ef0.h"
#include "main/code_02066f78.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "registers.h"

#pragma thumb off

static inline void func_02067f04_inline(s32 a, s32 b) {
    reg_G3_TEXCOORD = (u16) (s16) (a >> 8) | ((u16) (s16) (b >> 8) << 16);
}

static inline void func_02067f04_inline2(s16 a, s16 b, s16 c) {
    reg_G3_VTX_16 = (u16) a | ((u16) b << 16);
    reg_G3_VTX_16 = (u16) c;
}

static inline void func_02067f04_inline3(s16 a, s16 b) {
    reg_G3_VTX_XZ = (u16) a | ((u16) b << 16);
}

static inline void func_02067f04_inline4(s32 a, s32 b, s32 c) {
    reg_G3_MTX_TRANS = a;
    reg_G3_MTX_TRANS = b;
    reg_G3_MTX_TRANS = c;
}

static inline s32 func_02067f04_inline5(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s16 func_02067f04_inline6(s32 a) {
    return data_020df688[(a >> 4) * 2];
}

static inline s16 func_02067f04_inline7(s32 a) {
    return data_020df688[(a >> 4) * 2 + 1];
}

static inline void func_02067f04_inline8() {
    reg_G3_MTX_PUSH = 0;
}

static inline void func_02067f04_inline9(s32 a) {
    reg_G3_BEGIN_VTXS = a;
}

static inline void func_02067f04_inline10() {
    reg_G3_END_VTXS = 0;
}

static inline void func_02067f04_inline11(s32 a) {
    reg_G3_MTX_POP = a;
}

// non-matching: frame, regs, order: the block before the loop (+0x1bc to +0x370) has the same instructions in another
// order: asr of the negated value ahead of the first smull vs after it, the lsl of the byte at +0x0d at +0x1f8 vs
// +0x260; in the loop the table index in r3 and the asr #16 result in r2 vs r2 and r3; ldr of the member at +0x1c in r2
// and sub in r1 vs r1, r2; 115 words differ (first +0x1bc)
void func_02067f04(Unk02068fa4 *a) {
    Unk02068fa4_B *p = &a->mUnk_3c;
    Unk020b2bfc v(p->mUnk_10);
    u32 v1;
    s32 t;
    s32 b;
    u32 s50;
    s32 x3;
    s32 m;
    s32 c;
    s32 k;
    s32 i;
    s32 y;
    s32 z;
    s32 d;
    s32 h;
    s16 y1;
    s32 e;
    Unk020f46b0 *g;

    b = 1;
    k = 16;
    d = 0;
    e = 0;
    g = data_020f46b0;
    c = 1;

    switch (p->mUnk_c_0) {
        case 0:
            m = c;
            break;
        case 2:
            m = 3;
            break;
        case 1:
            m = 2;
            k = 32;
            b = m;
            d = m;
            e = c;
            break;
        case 3:
            m = 4;
            b = 2;
            d = c;
            break;
        case 4:
            m = 5;
            b = 3;
            d = 2;
            k = 32;
            e = c;
            break;
        case 5:
        case 6:
            m = 6;
            e = c;
            b = 3;
            d = 2;
            k = 32;
            break;
        case 7:
            m = 8;
            break;
    }
    func_02066f78(g, m, &v1, &s50);

    reg_G3_TEXIMAGE_PARAM = (v1 >> 3) | 0xc000000 | (b << 20) | (d << 23) | 0xb0000 | (e << 29);
    if (p->mUnk_c_4 == 0) {
        reg_G3_TEXPLTT_BASE = s50 >> 4;
    } else if (p->mUnk_c_0 == 1) {
        reg_G3_TEXPLTT_BASE = func_02066ef0(g, 1) >> 4;
    } else {
        reg_G3_TEXPLTT_BASE = func_02066ef0(g, 0) >> 4;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x140000c0 | (p->mUnk_1a << 16);

    s32 w;
    s16 s;
    s16 o;
    s16 x;
    s32 l;
    s32 f;
    s32 y3;
    s32 x2;
    s16 x1;
    s32 q;
    s32 y2;
    u32 r;
    s32 u;
    s16 y4;
    s32 f2;
    s16 x4;
    x3 = p->mUnk_00;
    s = func_02067f04_inline6(p->mUnk_12);
    o = func_02067f04_inline7(p->mUnk_12);
    x4 = 0;
    z = p->mUnk_08;
    x = p->mUnk_16;
    x1 = func_02067f04_inline5(x, s);
    w = (p->mUnk_0d << 2) & 0x3f;
    y1 = func_02067f04_inline5(x, (s16) -o);
    y4 = 0;
    func_02067f04_inline8();
    l = 0x1000;
    x2 = func_02067f04_inline5(o, l);
    y2 = func_02067f04_inline5(s, l);
    y = (k << 12) + 0x800;
    w <<= 12;
    func_02067f04_inline9(1);
    func_02067f04_inline4(x3, p->mUnk_04, z);
    func_02067f04_inline(w, -0x800);
    func_02067f04_inline2(x2 + x1, 0, y2 + y1);
    func_02067f04_inline(w, y);
    y3 = z + y2;
    x3 += x2;
    w -= 0x8000;
    func_02067f04_inline3(x2 + (u32) -x1, y2 + (u32) -y1);
    func_02067f04_inline(w, y);
    func_02067f04_inline3(0, 0);
    func_02067f04_inline(w, -0x800);
    func_02067f04_inline3(0, 0);
    func_02067f04_inline10();
    func_02067f04_inline11(1);
    while (l < p->mUnk_1c - 0x2000) {
        r = func_020b2bd4(&v, 16);
        u = (r << 11 >> 4) + 0x1000;
        h = func_02067f04_inline5(func_02067f04_inline7(p->mUnk_12), u);
        t = func_02067f04_inline5(func_02067f04_inline6(p->mUnk_12), u);
        func_02067f04_inline8();
        func_02067f04_inline9(1);
        func_02067f04_inline4(x3, p->mUnk_04, y3);
        func_02067f04_inline(w, -0x800);
        func_02067f04_inline2(x1 + x4, 0, y1 + y4);
        func_02067f04_inline(w, y);
        func_02067f04_inline3(x4 - x1, y4 - y1);
        w -= u << 3;
        f = func_020b2bb8(&v, 16);
        l += u;
        s32 k1 = data_020de478[p->mUnk_c_0];
        k1 = k1 * f;
        f2 = (k1 << 12) >> 16;
        x4 = func_02067f04_inline5(f2, func_02067f04_inline6(p->mUnk_12));
        y4 = func_02067f04_inline5(f2, -func_02067f04_inline7(p->mUnk_12));
        func_02067f04_inline(w, y);
        func_02067f04_inline3(h + (x4 - x1), t + (y4 - y1));
        func_02067f04_inline(w, -0x800);
        x3 += h;
        func_02067f04_inline3(h + (x1 + x4), t + (y1 + y4));
        y3 += t;
        func_02067f04_inline10();
        func_02067f04_inline11(1);
    }
    q = p->mUnk_1c - l;
    if (q > 0) {
        i = p->mUnk_12;
        t = func_02067f04_inline5(func_02067f04_inline6(i), q);
        func_02067f04_inline8();
        func_02067f04_inline9(1);
        func_02067f04_inline4(x3, p->mUnk_04, y3);
        func_02067f04_inline(w, -0x800);
        func_02067f04_inline2(x1 + x4, 0, y1 + y4);
        func_02067f04_inline(w, y);
        w -= q << 3;
        func_02067f04_inline3(x4 - x1, y4 - y1);
        h = func_02067f04_inline5(func_02067f04_inline7(i), q);
        func_02067f04_inline(w, y);
        func_02067f04_inline3(h, t);
        func_02067f04_inline(w, -0x800);
        func_02067f04_inline3(h, t);
        func_02067f04_inline10();
        func_02067f04_inline11(1);
    }
}
