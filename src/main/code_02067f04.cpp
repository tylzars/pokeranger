#include "main/code_02067f04.h"
#include "main/code_02067a20.h"
#include "main/code_02066ef0.h"
#include "main/code_02066f78.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "registers.h"

#pragma thumb off

// non-matching: size, frame: 0x92c vs 0x8cc bytes, 467 words from +0x10; the pointer loaded from data_020f46b0 in r9
// vs r6; the locals held in r7, r8 and r6 vs r9, r8 and r7; the saved values of the two smull results and the narrowing
// shifts are spilled to other stack slots vs the slots they use; 96 bytes larger
void func_02067f04(Unk02068fa4 *a) {
    Unk02068fa4_B *p = &a->mUnk_3c;
    Unk020b2bfc v;
    u32 v1;
    u32 s50;
    s32 m;
    Unk020f46b0 *g;
    s32 k;
    s32 b;
    s32 c;
    s32 d;
    s32 i;
    s32 e;
    s32 n;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 y;
    s32 v5;
    s32 w;
    s32 v6;
    s32 v7;
    s32 q;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 u;
    s32 h;
    s32 t;
    u32 r;
    s16 v15;
    s16 v16;
    s16 v17;
    s16 v18;
    s16 v19;
    s16 v20;
    s16 x1;
    s16 y1;
    s16 v21;
    s16 v22;

    v.mUnk_00 = v.mUnk_04 = p->mUnk_10;
    g = data_020f46b0;
    c = 1;
    d = 0;
    e = 0;
    b = 1;
    k = 16;

    switch (p->mUnk_c_0) {
        case 0:
            m = c;
            break;
        case 2:
            m = 3;
            break;
        case 1:
            m = 2;
            b = m;
            d = m;
            e = c;
            k = 32;
            break;
        case 3:
            d = c;
            m = 4;
            b = 2;
            break;
        case 4:
            e = c;
            m = 5;
            b = 3;
            d = 2;
            k = 32;
            break;
        case 5:
        case 6:
            e = c;
            m = 6;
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

    d = 0;
    i = p->mUnk_12 >> 4;
    v7 = p->mUnk_16;
    v15 = data_020df688[i * 2];
    v16 = data_020df688[i * 2 + 1];
    v17 = (s16) MUL_FIXED12_ROUNDED(v7, v15);
    v18 = (s16) MUL_FIXED12_ROUNDED(v7, (s16) -v16);
    v19 = (s16) MUL_FIXED12_ROUNDED(v16, 0x1000);
    v20 = (s16) MUL_FIXED12_ROUNDED(v15, 0x1000);
    x1 = v19 + v17;
    y1 = v20 + v18;
    v14 = p->mUnk_08;
    w = ((p->mUnk_0d << 2) & 0x3f) << 12;
    y = (u16) (s16) (((k << 12) + 0x800) << 8 >> 16);
    v2 = 1;
    reg_G3_MTX_PUSH = d;
    reg_G3_BEGIN_VTXS = v2;
    v6 = w - 0x8000;
    q = (u16) (s16) (w << 8 >> 16);
    reg_G3_MTX_TRANS = p->mUnk_00;
    reg_G3_MTX_TRANS = p->mUnk_04;
    v8 = p->mUnk_00 + v19;
    reg_G3_MTX_TRANS = v14;
    v11 = 0;
    v9 = v14 + v20;
    v3 = 0;
    v4 = 0;
    reg_G3_TEXCOORD = 0xfff80000 | q;
    reg_G3_VTX_16 = (u16) x1;
    reg_G3_VTX_16 = (u16) y1;
    reg_G3_TEXCOORD = q | (y << 16);
    reg_G3_VTX_XZ = (u16) (s16) (v19 - v17) | ((u16) (s16) (v20 - v18) << 16);
    v12 = q | (u16) (s16) (v6 << 8 >> 16);
    v13 = (u16) (s16) (v6 << 8 >> 16);
    reg_G3_TEXCOORD = v13 | (y << 16);
    reg_G3_VTX_XZ = 0;
    reg_G3_TEXCOORD = v12;
    reg_G3_VTX_XZ = 0;
    reg_G3_END_VTXS = 0;
    reg_G3_MTX_POP = v2;
    n = 16;
    v10 = 0x1000;
    v21 = v17;
    v22 = v18;
    d = v21;
    e = v22;
    while (v10 < p->mUnk_1c - 0x2000) {
        r = func_020b2bd4(&v, n);
        u = (r << 11 >> 4) + 0x1000;
        i = p->mUnk_12 >> 4;
        v6 -= u << 3;
        h = MUL_FIXED12_ROUNDED(data_020df688[i * 2 + 1], u);
        t = MUL_FIXED12_ROUNDED(data_020df688[i * 2], u);
        reg_G3_MTX_PUSH = v3;
        reg_G3_BEGIN_VTXS = v2;
        reg_G3_MTX_TRANS = v8;
        reg_G3_MTX_TRANS = p->mUnk_04;
        reg_G3_MTX_TRANS = v9;
        reg_G3_TEXCOORD = v12;
        reg_G3_VTX_16 = (u16) (s16) (d + e);
        reg_G3_VTX_16 = (u16) (s16) (v22 + v11);
        reg_G3_TEXCOORD = v13 | (y << 16);
        reg_G3_VTX_XZ = (u16) (s16) (e - d) | ((u16) (s16) (v11 - v22) << 16);
        r = func_020b2bb8(&v, n);
        v10 += u;
        i = p->mUnk_12 >> 4;
        c = (data_020de478[p->mUnk_c_0] * r << 12) >> 16;
        d = (s16) MUL_FIXED12_ROUNDED(c, data_020df688[i * 2]);
        e = (s16) MUL_FIXED12_ROUNDED(c, -data_020df688[i * 2 + 1]);
        v11 = e;
        v13 = (u16) (s16) (v6 << 8 >> 16);
        reg_G3_TEXCOORD = v13 | (y << 16);
        reg_G3_VTX_XZ = (u16) (s16) (h + (d - v21)) | ((u16) (s16) (t + (v11 - v22)) << 16);
        v8 += h;
        v9 += t;
        v12 = 0xfff80000 | v13;
        reg_G3_TEXCOORD = v12;
        reg_G3_VTX_XZ = (u16) (s16) (h + v21 + d) | ((u16) (s16) (t + (v22 + v11)) << 16);
        reg_G3_END_VTXS = v4;
        reg_G3_MTX_POP = v2;
    }
    m = p->mUnk_1c - v10;
    if (m > 0) {
        reg_G3_MTX_PUSH = 0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_MTX_TRANS = v8;
        reg_G3_MTX_TRANS = p->mUnk_04;
        reg_G3_MTX_TRANS = v9;
        i = p->mUnk_12 >> 4;
        reg_G3_TEXCOORD = v12;
        reg_G3_VTX_16 = (u16) (s16) (v21 + d);
        reg_G3_VTX_16 = (u16) (s16) (v22 + v11);
        reg_G3_TEXCOORD = v13 | (y << 16);
        reg_G3_VTX_XZ = (u16) (s16) (d - v21) | ((u16) (s16) (v11 - v22) << 16);
        reg_G3_TEXCOORD = (u16) (s16) ((v6 - (m << 3)) << 8 >> 16) | (y << 16);
        reg_G3_VTX_XZ = (u16) (s16) MUL_FIXED12_ROUNDED(data_020df688[i * 2 + 1], m) |
                        ((u16) (s16) MUL_FIXED12_ROUNDED(data_020df688[i * 2], m) << 16);
        reg_G3_TEXCOORD = 0xfff80000 | (u16) (s16) ((v6 - (m << 3)) << 8 >> 16);
        reg_G3_VTX_XZ = (u16) (s16) MUL_FIXED12_ROUNDED(data_020df688[i * 2 + 1], m) |
                        ((u16) (s16) MUL_FIXED12_ROUNDED(data_020df688[i * 2], m) << 16);
        reg_G3_END_VTXS = 0;
        reg_G3_MTX_POP = 1;
    }
}
