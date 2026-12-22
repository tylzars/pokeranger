#include "main/code_020687d0.h"
#include "main/code_02067a20.h"
#include "main/code_02068fa4.h"
#include "main/code_02066f78.h"
#include "registers.h"
#include "matrix_3x3_basic_3.h"
#include "main/code_02066ef0.h"

#pragma thumb off

static inline void func_020687d0_inline(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | ((u16) y << 16);
    reg_G3_VTX_16 = (u16) z;
}

static inline void func_020687d0_inline2(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | ((u16) y << 16);
}

static inline void func_020687d0_inline3(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void func_020687d0_inline4(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

void func_020687d0(PolygonEffect *a) {
    Unk020687d0B *q;
    s32 i;
    s16 t0;
    s16 t1;
    s16 t2;
    s16 t3;
    s16 e;
    s16 f;
    s16 g;
    s16 p1;
    s16 p2;
    Unk02003260A *o;
    Unk020687d0D *c;
    s16 h;
    u16 x;
    u32 r;
    u32 g2;
    u32 b;

    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    q = OFFSET_PTR(Unk020687d0B, a, 0x3c);
    t2 = data_020df688[(q->mUnk_12 >> 4) * 2 + 1];
    t3 = data_020df688[(q->mUnk_0e >> 4) * 2];
    t1 = data_020df688[(q->mUnk_0c >> 4) * 2 + 1];
    t0 = data_020df688[(q->mUnk_0c >> 4) * 2];
    e = t1 >> 1;
    f = t0 >> 1;
    g = t0 >> 2;
    p2 = (t1 >> 7) * (t3 >> 7) + 0x400;
    p1 = (t1 >> 7) * (t2 >> 6);
    for (i = 0; i < 16; i++) {
        reg_G3_MTX_PUSH = 0;
        o = func_02007818(&a->mUnk_138) ? a->mUnk_138.mUnk_00 : 0;
        Vec3 v = *o->vfunc_130();
        c = (Unk020687d0D *) ((u8 *) q + i * 14);
        func_020687d0_inline3(v.x + (c->mUnk_14.mUnk_00 << 4), v.y + (c->mUnk_14.mUnk_02 << 4), v.z + 1);
        func_020687d0_inline4(c->mUnk_14.mUnk_0a, c->mUnk_14.mUnk_0a, c->mUnk_14.mUnk_0a);
        h = (data_020df688[(q->mUnk_0c >> 4) * 2 + 1] * 8) >> 12;
        if (h > 0) {
            g2 = (c->mUnk_14.mUnk_08 & 0x3e0) ? 31 : h;
            r = (c->mUnk_14.mUnk_08 & 0x1f) ? 31 : h;
            b = (c->mUnk_14.mUnk_08 & 0x7c00) ? 31 : h;
            x = r | (g2 << 5) | (b << 10);
        } else {
            g2 = (c->mUnk_14.mUnk_08 & 0x3e0) ? h + 31 : 0;
            r = (c->mUnk_14.mUnk_08 & 0x1f) ? h + 31 : 0;
            b = (c->mUnk_14.mUnk_08 & 0x7c00) ? h + 31 : 0;
            x = r | (g2 << 5) | (b << 10);
        }
        reg_G3_DIF_AMB = x | (x << 16) | 0x8000;
        reg_G3_SPE_EMI = x | (x << 16);
        reg_G3_BEGIN_VTXS = 1;
        switch (c->mUnk_14.mUnk_0c) {
            case 0:
                func_020687d0_inline(f, p2, 0);
                func_020687d0_inline2(e, -g);
                func_020687d0_inline2(-f, -p2);
                func_020687d0_inline2(-e, g);
                break;
            case 1:
                func_020687d0_inline(p1, f, 0);
                func_020687d0_inline2(g, -e);
                func_020687d0_inline2(-p1, -f);
                func_020687d0_inline2(-g, e);
                break;
        }
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}

void func_02068b94(PolygonEffect *a) {
    Unk02068b94B *q;
    u32 s0;
    u32 s1;
    s32 m[9];
    Vec3 v;
    Vec3 w0;
    Vec3 w1;
    Vec3 u;
    u32 j;
    s32 z = 0;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 t0;
    s32 t1;

    func_02066f78(data_020f46b0, 0, &s0, &s1);
    reg_G3_TEXIMAGE_PARAM = 0x0c0f0000 | (s0 >> 3);
    reg_G3_TEXPLTT_BASE = s1 >> 4;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    q = OFFSET_PTR(Unk02068b94B, a, 0x3c);
    d0 = q->mUnk_30;
    d1 = q->mUnk_34 - q->mUnk_1c;
    d0 -= q->mUnk_18;
    d0 = -d0;
    d2 = q->mUnk_2c - q->mUnk_14;
    v.y = d0;
    v.x = d2;
    v.z = d1;
    m[6] = d2;
    m[8] = v.y + v.z;
    v.y = z;
    VEC_Normalize(&v, &v);
    m[0] = -v.z;
    m[5] = 0x1000;
    m[7] = z;
    m[4] = z;
    m[3] = z;
    m[2] = z;
    m[1] = z;
    reg_G3_MTX_PUSH = z;
    d1 = q->mUnk_1c - q->mUnk_18;
    reg_G3_MTX_TRANS = q->mUnk_14;
    reg_G3_MTX_TRANS = z;
    reg_G3_MTX_TRANS = d1;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    func_020695b0(_u32_div_f(q->mUnk_00 << 12, 69), z, &w0);
    MTX_MultVec33(&w0, (const MtxFx33 *) m, &w0);
    reg_G3_BEGIN_VTXS = 3;
    for (j = 1; j <= 16; j++) {
        func_020695b0(_u32_div_f(q->mUnk_00 << 12, 69), j << 12 >> 4, &w1);
        MTX_MultVec33(&w1, (const MtxFx33 *) m, &w1);
        u.x = w0.z - w1.z;
        u.z = w1.x - w0.x;
        u.y = z;
        VEC_Normalize(&u, &u);
        u.x >>= 2;
        u.z >>= 2;
        reg_G3_TEXCOORD = z;
        t1 = w0.z - u.z << 14 >> 16;
        t0 = (u16) (w0.x - u.x << 14 >> 16);
        reg_G3_VTX_16 = t0;
        reg_G3_VTX_16 = (u16) t1;
        reg_G3_TEXCOORD = 0x00800100;
        t1 = w0.z + u.z << 14 >> 16;
        t0 = w0.x + u.x << 14 >> 16;
        reg_G3_VTX_16 = (u16) t0;
        reg_G3_VTX_16 = (u16) t1;
        w0.x = w1.x;
        w0.y = w1.y;
        w0.z = w1.z;
    }

    reg_G3_END_VTXS = z;
    reg_G3_MTX_POP = 1;
}

void func_02068e78(void) {
    reg_G3_TEXIMAGE_PARAM = 0;
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff7fff;
    reg_G3_POLYGON_ATTR = 0x141e00c0;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_XY = 0x7d000000;
    reg_G3_VTX_XY = 0x7d007d00;
    reg_G3_VTX_XY = 0x7d00;
    reg_G3_END_VTXS = 0;
}

void func_02068f28(PolygonEffect *a) {
    if (a->mUnk_34 == 0) {
        return;
    }
    switch (a->mUnk_35) {
        case 0:
        case 1:
            break;
        case 2:
            func_020693b8((Unk02068fa4_H *) a);
            func_0206957c((Unk02068fa4 *) a);
            break;
        case 3:
            func_02069260((Unk02068fa4_F *) a);
            func_0206957c((Unk02068fa4 *) a);
            break;
        case 4:
            func_020691fc((Unk020691fc *) a);
            func_0206957c((Unk02068fa4 *) a);
            break;
        case 5:
            func_02068fa4((Unk02068fa4 *) a);
            func_0206957c((Unk02068fa4 *) a);
            break;
    }
}
