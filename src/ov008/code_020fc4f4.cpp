#include "ov008/code_020fc4f4.h"
#include "main/code_020aef18.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_020b46fc.h"
#include "main/code_0209b7a8.h"
#include "main/code_020d93b4.h"
#include "code_020c54f0.h"
#include "code_020c39b8.h"
#include "cpu_copy_fill.h"
#include "vram_load_3d_graphics.h"
#include "registers.h"
#include "ov008/code_020fb0c0_ov008.h"
#include "main/code_02096248.h"
#include "code_020d2b04.h"
#include "code_020d3544.h"

#pragma thumb on

void func_ov008_020fca90(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 f;
    s32 g;
    u32 h;
    u32 i;
    u32 j;
    u32 k;
    u32 l;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_TEXCOORD = 0;
    f = e / 2;
    j = (u16) (s16) (((b + f) << 12) / 96) << 16;
    g = d / 2;
    h = (u16) (s16) (((a - g) << 12) / 128);
    reg_G3_VTX_16 = h | j;
    reg_G3_VTX_16 = (u16) (s16) c;
    i = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = i;
    k = (u16) (s16) (((a + g) << 12) / 128);
    reg_G3_VTX_XY = k | j;
    j = (u16) (s16) (e << 4) << 16;
    i |= j;
    reg_G3_TEXCOORD = i;
    l = (u16) (s16) (((b - f) << 12) / 96) << 16;
    k |= l;
    reg_G3_VTX_XY = k;
    reg_G3_TEXCOORD = j;
    h |= l;
    reg_G3_VTX_XY = h;
    reg_G3_END_VTXS = 0;
}

void func_ov008_020fca00(u32 a) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_TEXIMAGE_PARAM = 0x01d00000;
    func_ov008_020fca90(0, 0, -1, 0x100, 0xc0);
    reg_G3_COLOR = 0x7fff;
    reg_G3_TEXIMAGE_PARAM = 0x51d02000;
    reg_G3_TEXPLTT_BASE = 0x100;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    func_ov008_020fca90(0, 0, -1, 0xa0, 0x38);
}

void func_ov008_020fc994(s32 a, s32 b, s32 c, u32 d) {
    u32 r4;
    if (c != 0) {
        r4 = (((d >> 2) & 3) << 9) + 0x14000;
        reg_G3_TEXIMAGE_PARAM = (r4 >> 3) | 0x6d200000;
        reg_G3_TEXPLTT_BASE = 0x120;
        reg_G3_POLYGON_ATTR = (c << 16) | 0x010000c0;
        reg_G3_COLOR = 0x7fff;
        func_ov008_020fca90(a - 80, b + 20, -2, 32, 32);
    }
}

void func_ov008_020fc8d8(void *a, u32 b) {
    Unk020fc4f4C t = data_ov008_020fcd68;
    Unk020fc4f4D *p = t.mUnk_00;
    if (b >= 60 && b < 254) {
        u32 c = b - 60;
        func_ov008_020fca00(c);
        func_ov008_020fc994(p[c].mUnk_00 + 80, -8 - p[c].mUnk_01, 31, c);
    } else if (b < 60) {
        func_ov008_020fca00(0);
        func_ov008_020fc994(p[0].mUnk_00 + 80, -8 - p[0].mUnk_01, (s32) (b * 31) / 60, b);
    } else {
        b -= 254;
        if ((s32) b > 60) {
            b = 60;
        }
        func_ov008_020fca00(194);
        func_ov008_020fc994(p[0xc3].mUnk_00 + 80, -8 - p[0xc3].mUnk_01, (s32) ((60 - b) * 31) / 60, b);
    }
}

void func_ov008_020fc868(void *a, s32 b) {
    u16 *p;
    u32 i;
    u16 v;
    p = (u16 *) func_020b20e8(0x200);
    vu32 m = 0;
    MIi_CpuClearFast(m, p, 0x200);
    i = 1;
    s32 c = b - 60;
    for (; i < 0x100; i++) {
        if (c < (s32) i) {
            v = 0;
        } else {
            v = 0x7fff;
        }
        p[i] = v;
    }
    DC_FlushRange(p, 0x200);
    GX_BeginLoadTexPltt();
    func_020c5548(p, 0x1000, 0x200);
    func_020c54f0();
    func_020b20b0(p);
}

void func_ov008_020fc83c(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c) {
    u8 *d = (u8 *) func_020b2118(b);
    if (d == 0) {
        func_020d35ac(data_020ef56c, data_ov008_020fd288);
        func_020d2c84();
    }
    a->mUnk_00 = d;
    a->mUnk_08 = b;
}

Unk020fc4f4A *func_ov008_020fc814(Unk020fc4f4A *a) {
    u32 b;
    u8 e;
    b = a->mUnk_04;
    func_020d93b4(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        func_020b20cc(a->mUnk_00);
    }
    return a;
}

Unk020fc4f4A *func_ov008_020fc804(Unk020fc4f4A *a) {
    a->mUnk_04 = 0;
    func_ov008_020fc814(a);
    return a;
}

u32 func_ov008_020fc790(Unk020fc4f4A *a, u32 b) {
    u32 c = a->mUnk_08;
    u32 d;
    u32 f;
    u32 *e;
    if (b > 0xffffffff - c) {
        func_020af4c8();
    }
    if (c < 0x55555555) {
        d = (c + 1) * 3 / 5;
        e = d < b ? &b : &d;
        return c + *e;
    }
    if (c < 0xaaaaaaaa) {
        f = (c + 1) >> 1;
        e = f < b ? &b : &f;
        return c + *e;
    }
    return 0xffffffff;
}

void func_ov008_020fc6bc(Unk020fc4f4A *a, u32 b) {
    Unk020fc4f4G m[5];
    Unk020fc4f4E e;
    u32 h;
    u32 j;
    u8 *k;
    u8 *l;
    e.mUnk_00 = 0;
    e.mUnk_04 = 0;
    e.mUnk_08 = 0;
    e.mUnk_0c = &a->mUnk_08;
    e.mUnk_10 = 0;
    h = func_ov008_020fc790(a, a->mUnk_04 + b - a->mUnk_08);
    m[4] = *(Unk020fc4f4G *) func_020d93b4(&m[0], 1);
    func_ov008_020fc83c(&e, h, m[4]);
    e.mUnk_10 = a->mUnk_04;
    func_020d93b4(&m[1], 1);
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    func_020d93b4(&m[2], 1);
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j);
    e.mUnk_04 += j;
    func_020d93b4(&m[3], 1);
    a->mUnk_04 = 0;
    {
        u32 *p = &e.mUnk_08;
        u32 n = a->mUnk_08;
        a->mUnk_08 = *p;
        *p = n;
    }
    {
        u8 *n = a->mUnk_00;
        a->mUnk_00 = e.mUnk_00;
        e.mUnk_00 = n;
    }
    {
        u32 n = a->mUnk_04;
        a->mUnk_04 = e.mUnk_04;
        e.mUnk_04 = n;
    }
    func_ov008_020fc804(&e);
}

void func_ov008_020fc5d8(Unk020a9b4cA *a, u32 b) {
    Unk020a9b4cG m[5];
    Unk020fc4f4F e;
    u32 h;
    u32 j;
    Unk020a9b4cB **k;
    Unk020a9b4cB **l;
    e.mUnk_00 = 0;
    e.mUnk_04 = 0;
    e.mUnk_08 = 0;
    e.mUnk_0c = &a->mUnk_08;
    e.mUnk_10 = 0;
    h = func_020af418(a, a->mUnk_04 + b - a->mUnk_08);
    m[4] = *(Unk020a9b4cG *) func_020d93b4(&m[0], 1);
    func_020af51c(&e, h, m[4]);
    e.mUnk_10 = a->mUnk_04;
    func_020d93b4(&m[1], 1);
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b * 4);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    func_020d93b4(&m[2], 1);
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j * 4);
    e.mUnk_04 += j;
    func_020d93b4(&m[3], 1);
    a->mUnk_04 = 0;
    {
        u32 *p = &e.mUnk_08;
        u32 n = a->mUnk_08;
        a->mUnk_08 = *p;
        *p = n;
    }
    {
        Unk020a9b4cB **n = a->mUnk_00;
        a->mUnk_00 = e.mUnk_00;
        e.mUnk_00 = n;
    }
    {
        u32 n = a->mUnk_04;
        a->mUnk_04 = e.mUnk_04;
        e.mUnk_04 = n;
    }
    func_020af4e4(&e);
}

void func_ov008_020fc588(Unk020fc4f4A *a, u32 b, Unk020fc4f4G c) {
    u8 e[4];
    u32 f;
    if (b > a->mUnk_08 || a->mUnk_04 > a->mUnk_08 - b) {
        f = a->mUnk_04 + b - a->mUnk_08;
        func_020d93b4(&e[0], 1);
        func_ov008_020fc790(a, f);
    } else {
        func_020d342c(a->mUnk_00 + a->mUnk_04, 0, b);
        a->mUnk_04 += b;
        return;
    }
    func_ov008_020fc6bc(a, b);
}

Unk020fc4f4A *func_ov008_020fc560(Unk020fc4f4A *a) {
    u32 b;
    u8 e;
    b = a->mUnk_04;
    func_020d93b4(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        func_020b20cc(a->mUnk_00);
    }
    return a;
}

void func_ov008_020fc510(Unk020a9b4cA *a, u32 b, Unk020fc4f4G c) {
    u8 e[4];
    u32 f;
    if (b > a->mUnk_08 || a->mUnk_04 > a->mUnk_08 - b) {
        f = a->mUnk_04 + b - a->mUnk_08;
        func_020d93b4(&e[0], 1);
        func_020af418(a, f);
    } else {
        func_020d342c(a->mUnk_00 + a->mUnk_04, 0, b * 4);
        a->mUnk_04 += b;
        return;
    }
    func_ov008_020fc5d8(a, b);
}

u32 func_ov008_020fc508(u32 a) {
    return a & ~3;
}

u32 func_ov008_020fc4fc(u32 a) {
    return func_ov008_020fc508(a + 3);
}

s32 func_ov008_020fc4f4(s32 a) {
    if (a <= 0) {
        a = -a;
    }
    return a;
}
