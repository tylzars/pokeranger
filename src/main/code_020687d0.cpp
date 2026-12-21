#include "main/code_020687d0.h"
#include "main/code_02067a20.h"
#include "main/code_02068fa4.h"
#include "main/code_02066f78.h"
#include "registers.h"
#include "matrix_3x3_basic_3.h"
#include "main/code_02066ef0.h"

#pragma thumb off

// non-matching: size, frame: sub sp, sp, #60 vs #68; mov r8, r0 at +0x10 vs mov sl, r0; ldrh r0, r2, r1 at +0x30 to
// +0x38 vs ldrh r1, r0, r2; ldr r4, [pc] at +0x58 vs ldr r6, [pc] at +0x44; 4 bytes smaller (0x3c0 vs 0x3c4); 139
// words differ (first +0x4)
void func_020687d0(Unk02066ea4 *a) {
    Unk020687d0B *q = OFFSET_PTR(Unk020687d0B, a, 0x3c);
    s32 i = 0;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 z5 = 0;
    s32 z6 = 0;
    s32 z7 = 0;
    s32 n = 31;
    s32 k = 1;
    s32 t0;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 m1;
    s32 m2;
    s16 e;
    s16 f;
    s16 g;
    s16 p1;
    s16 p2;
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
    u32 w5;
    u32 w6;
    u32 w7;
    Unk02003260A *o;
    Vec3 v;
    Unk020687d0C *c;
    s32 h;
    u32 x;
    u32 r;
    u32 g2;
    u32 b;

    reg_G3_TEXIMAGE_PARAM = i;
    reg_G3_POLYGON_ATTR = 0x141e00d0;
    t2 = data_020df688[(q->mUnk_12 >> 4) * 2 + 1];
    t3 = data_020df688[(q->mUnk_0e >> 4) * 2];
    t1 = data_020df688[(q->mUnk_0c >> 4) * 2 + 1];
    t0 = data_020df688[(q->mUnk_0c >> 4) * 2];
    m1 = (t1 >> 7) * (t2 >> 6);
    m2 = (t1 >> 7) * (t3 >> 7) + 0x400;
    e = t1 << 15 >> 16;
    f = t0 << 15 >> 16;
    g = t0 << 14 >> 16;
    p1 = m1;
    p2 = m2;
    w0 = (u16) -p1 | ((u16) -f << 16);
    w1 = (u16) -e | ((u16) g << 16);
    w2 = (u16) g | ((u16) -e << 16);
    w3 = (u16) -g | ((u16) e << 16);
    w4 = (u16) p1 | ((u16) f << 16);
    w5 = (u16) f | ((u16) p2 << 16);
    w6 = (u16) e | ((u16) -g << 16);
    w7 = (u16) -f | ((u16) -p2 << 16);
    do {
        reg_G3_MTX_PUSH = z0;
        o = func_02007818(&a->mUnk_138) ? a->mUnk_138.mUnk_00 : (Unk02003260A *) z1;
        v = *o->vfunc_130();
        c = &q->mUnk_14[i];
        reg_G3_MTX_TRANS = v.x + (c->mUnk_00 << 4);
        reg_G3_MTX_TRANS = v.y + (c->mUnk_02 << 4);
        reg_G3_MTX_TRANS = v.z + 1;
        reg_G3_MTX_SCALE = c->mUnk_0a;
        reg_G3_MTX_SCALE = c->mUnk_0a;
        reg_G3_MTX_SCALE = c->mUnk_0a;
        h = (s16) (data_020df688[(q->mUnk_0c >> 4) * 2 + 1] << 7 >> 16);
        if (h > 0) {
            g2 = (c->mUnk_08 & 0x3e0) ? n : h;
            r = (c->mUnk_08 & 0x1f) ? n : h;
            b = (c->mUnk_08 & 0x7c00) ? n : h;
            x = (u16) (r | (g2 << 5) | (b << 10));
        } else {
            g2 = (c->mUnk_08 & 0x3e0) ? h + 31 : z2;
            r = (c->mUnk_08 & 0x1f) ? h + 31 : z3;
            b = (c->mUnk_08 & 0x7c00) ? h + 31 : z4;
            x = (u16) (r | (g2 << 5) | (b << 10));
        }
        x = x | (x << 16);
        reg_G3_DIF_AMB = x | 0x8000;
        reg_G3_SPE_EMI = x;
        reg_G3_BEGIN_VTXS = k;
        switch (c->mUnk_0c) {
            case 0:
                reg_G3_VTX_16 = w5;
                reg_G3_VTX_16 = z5;
                reg_G3_VTX_XY = w6;
                reg_G3_VTX_XY = w7;
                reg_G3_VTX_XY = w1;
                break;
            case 1:
                reg_G3_VTX_16 = w4;
                reg_G3_VTX_16 = z6;
                reg_G3_VTX_XY = w2;
                reg_G3_VTX_XY = w0;
                reg_G3_VTX_XY = w3;
                break;
        }
        reg_G3_END_VTXS = z7;
        reg_G3_MTX_POP = k;
        i++;
    } while (i < 16);
}

// non-matching: frame, regs, order: ldr r7, [sl, #52] at +0x60 vs ldr r6, [sl, #52]; ldr r6, [sl, #28] at +0x64 vs
// ldr r5, [sl, #28] after a sub; mov r2, #0 at +0xac vs mov r5, #0; ldr r1, [sp, #80] at +0x1f4 vs ldr r0, [sp, #80]
// after the lsr; zero held in r2 vs r5; str r3, [sp, #8] at +0xc0 vs str r2, [sp, #8]; str r1, [sp, #28] at +0xc4 vs at
// +0xb8; 64 words differ (first +0x60)
void func_02068b94(Unk02066ea4 *a) {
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
    d0 = q->mUnk_30 - q->mUnk_18;
    d1 = q->mUnk_34 - q->mUnk_1c;
    d2 = q->mUnk_2c - q->mUnk_14;
    v.y = -d0;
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
    reg_G3_MTX_TRANS = q->mUnk_14;
    reg_G3_MTX_TRANS = z;
    reg_G3_MTX_TRANS = q->mUnk_1c - q->mUnk_18;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    reg_G3_MTX_SCALE = 0x4000;
    func_020695b0(_u32_div_f(q->mUnk_00 << 12, 69), z, &w0);
    MTX_MultVec33(&w0, (const MtxFx33 *) m, &w0);
    reg_G3_BEGIN_VTXS = 3;
    for (j = 1; j <= 16; j++) {
        func_020695b0(_u32_div_f(q->mUnk_00 << 12, 69), (j << 12) >> 4, &w1);
        MTX_MultVec33(&w1, (const MtxFx33 *) m, &w1);
        u.x = w0.z - w1.z;
        u.z = w1.x - w0.x;
        u.y = z;
        VEC_Normalize(&u, &u);
        u.x >>= 2;
        u.z >>= 2;
        reg_G3_TEXCOORD = z;
        t1 = (u16) ((w0.z - u.z) << 14 >> 16);
        t0 = (u16) ((w0.x - u.x) << 14 >> 16);
        reg_G3_VTX_16 = t0;
        reg_G3_VTX_16 = t1;
        reg_G3_TEXCOORD = 0x00800100;
        t1 = (u16) ((w0.z + u.z) << 14 >> 16);
        t0 = (u16) ((w0.x + u.x) << 14 >> 16);
        reg_G3_VTX_16 = t0;
        reg_G3_VTX_16 = t1;
        w0.y = w1.y;
        w0.x = w1.x;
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

void func_02068f28(Unk02066ea4 *a) {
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
