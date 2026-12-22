#include "ov001/code_020fac00_ov001.h"
#include "ov001/code_020feaf0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02001184.h"
#include "main/code_020b46fc.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bfc.h"
#include "main/code_020d93b4.h"
#include "code_020d2d1c.h"
#include "code_020c39b8.h"
#include "code_020c1718.h"
#include "fixed_vector_math_4.h"
#include "code_020c1750.h"
#include "code_020c1504.h"
#include "main/code_02006e80.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_020a604c.h"
#include "main/code_020a410c.h"
#include "main/code_020a5c54.h"
#include "main/code_020346f0.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "code_020c5094.h"
#include "code_020c1f28.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_02007bc4.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "code_020c4954.h"
#include "main/code_02003260.h"
#include "main/code_0201e754.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_020b27dc.h"
#include "main/code_020aef18.h"
#include "main/code_02001418.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"
#include "main/code_020a5584.h"

#pragma thumb on

#pragma explicit_zero_data on

static s32 data_ov001_020fef08 = 0;
static s32 data_ov001_020fef10 = 0xfff;

#pragma explicit_zero_data reset

static const u8 data_ov001_020feb40[128] = {
    0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10,
    0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40,
    0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81,
    0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9,
    0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9,
    0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08,
    0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1,
};

static Unk020fb6ccB *data_ov001_020ff620;

static inline s32 func_ov001_020fe8b8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s16 func_ov001_020fead4(s32 a) {
    return data_020df688[(((a & 0xffff) >> 4) << 1) + 1];
}

s16 func_ov001_020feabc(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) << 1];
}

Unk020fb59cC *Unk020fb59cC::func_ov001_020fea0c(s32 b, const void *c, s32 d, s32 e, const void *f, s32 g) {
    u32 n;
    mUnk_00 = b;
    mUnk_04 = d;
    mUnk_08 = e;
    mUnk_0c = data_ov001_020ff620->mUnk_00;
    mUnk_10 = f != 0 ? data_ov001_020ff620->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (u32) (t[b] * (e * (2 << func_ov001_020feaf0(d - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(c, data_ov001_020ff620->mUnk_00, n);
    GX_EndLoadTex();
    if (f != 0) {
        GX_BeginLoadTexPltt();
        func_020c5548(f, data_ov001_020ff620->mUnk_04, g);
        func_020c54f0();
        data_ov001_020ff620->mUnk_04 += g;
    }
    data_ov001_020ff620->mUnk_00 += n;
    return this;
}

Unk020fb59cC *Unk020fb59cC::func_ov001_020fe8b8(s32 b, const char *c, s32 d, s32 e, const char *f, s32 g) {
    FSFile f1;
    FSFile f2;
    u32 n;
    u32 m;
    void *p;
    void *q;
    mUnk_00 = b;
    mUnk_04 = d;
    mUnk_08 = e;
    mUnk_0c = data_ov001_020ff620->mUnk_00;
    mUnk_10 = f != 0 ? data_ov001_020ff620->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (u32) (t[b] * (e * (2 << func_ov001_020feaf0(d - 1)))) >> 2;
    func_020b46d8(&f1, c);
    p = func_020b20e8(((func_020b4554(&f1) >> 2) + 1) << 2);
    func_020b44a0(&f1, p, 0);
    DC_FlushRange(p, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(p, data_ov001_020ff620->mUnk_00, n);
    GX_EndLoadTex();
    if (f != 0) {
        func_020b46d8(&f2, f);
        q = func_020b20e8(((func_020b4554(&f2) >> 2) + 1) << 2);
        func_020b44a0(&f2, q, 0);
        DC_FlushRange(q, func_020b4554(&f2));
        GX_BeginLoadTexPltt();
        func_020c5548(q, data_ov001_020ff620->mUnk_04, g);
        func_020c54f0();
        data_ov001_020ff620->mUnk_04 += g;
        func_020b20b0(q);
        if (func_ov001_020fe8b8_inline(&f2) != 0) {
            FS_CloseFile(&f2);
        }
    }
    data_ov001_020ff620->mUnk_00 += n;
    func_020b20b0(p);
    if (func_ov001_020fe8b8_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    return this;
}

static s32 data_ov001_020fef04 = -0x200;

static const u16 data_ov001_020feafc[2] = {0x7fff, 0x7fff};

#pragma explicit_zero_data on

static s32 data_ov001_020fef0c = 0x8ca0;
static s32 data_ov001_020feefc = 0x1000;
static s32 data_ov001_020fef00 = 0;
static s32 data_ov001_020feef4 = 0x1f;
static s32 data_ov001_020feef8 = 0xc0000;

#pragma explicit_zero_data reset

void Unk020fb59cC::func_ov001_020fe7d4(s32 b, s32 c, s32 d) {
    s32 t1 = (b - 0x80000) / 128;
    s32 t2 = -(c - 0x60000) / 96;
    s32 r4 = (u32) (mUnk_04 << 12) >> 8;
    s32 r2 = (u32) (mUnk_08 << 12) / 192;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | ((u16) (s16) (mUnk_08 << 4) << 16);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 - r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 - r2) << 16);
}

void Unk020fb59cC::func_ov001_020fe6b8(s32 b, s32 c, s32 d, s32 e) {
    s32 t1 = (b - 0x80000) / 128;
    s32 t2 = -(c - 0x60000) / 96;
    s32 r4 = (_ll_mul((s32) ((u32) (mUnk_04 << 12) >> 8), e) + 0x800) >> 12;
    s32 r2 = (_ll_mul((s32) ((u32) (mUnk_08 << 12) / 192), e) + 0x800) >> 12;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | ((u16) (s16) (mUnk_08 << 4) << 16);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 - r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 - r2) << 16);
}

static inline const s32 &func_ov001_020fd6c8_inline(const s32 &x, const s32 &y) {
    return x < y ? x : y;
}

static inline const s32 &func_ov001_020fe050_inline(const s32 &x, const s32 &y) {
    return x < y ? y : x;
}

static inline void func_ov001_020fd744_inline(Unk020fb59cC *s, u32 k) {
    reg_G3_TEXIMAGE_PARAM =
        func_ov001_020fd744_inline2((Unk020fd744) s->mUnk_00, func_ov001_020feaf0(s->mUnk_04 - 1) - 2,
                                    func_ov001_020feaf0(s->mUnk_08 - 1) - 2, s->mUnk_0c, k);
    if (s->mUnk_10 != -1) {
        s32 t = 0;
        if (s->mUnk_00 == 2) {
            t = 1;
        }
        reg_G3_TEXPLTT_BASE = (u32) s->mUnk_10 >> (4 - t);
    }
}

void func_ov001_020fe5ac(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    f = (f - 0x80000) / 128;
    g = -(g - 0x60000) / 96;
    s32 q = Abs((d - b << 12) / 256);
    s32 r0 = Abs((((s32) e - c) << 12) / 192);
    u32 v1 = (u16) (s16) (c << 4) << 16;
    u32 v2 = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = v2 | v1;
    u32 y1 = (u16) (s16) (g + r0) << 16;
    u32 x1 = (u16) (s16) (f - q);
    reg_G3_VTX_16 = x1 | y1;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 v3 = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = v3 | v1;
    u32 x2 = (u16) (s16) (f + q);
    reg_G3_VTX_XY = x2 | y1;
    u32 v4 = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = v3 | v4;
    u32 y2 = (u16) (s16) (g - r0) << 16;
    reg_G3_VTX_XY = x2 | y2;
    reg_G3_TEXCOORD = v2 | v4;
    reg_G3_VTX_XY = x1 | y2;
}

void func_ov001_020fe460(Unk020fb59cC *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    f = (f - 0x80000) / 128;
    g = -(g - 0x60000) / 96;
    s32 q = Abs((s32) ((_ll_mul((d - b << 12) / 256, i) + 0x800) >> 12));
    s32 r1 = Abs((s32) ((_ll_mul((((s32) e - c) << 12) / 192, i) + 0x800) >> 12));
    u32 v1 = (u16) (s16) (c << 4) << 16;
    u32 v2 = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = v2 | v1;
    u32 y1 = (u16) (s16) (g + r1) << 16;
    u32 x1 = (u16) (s16) (f - q);
    reg_G3_VTX_16 = x1 | y1;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 v3 = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = v3 | v1;
    u32 x2 = (u16) (s16) (f + q);
    reg_G3_VTX_XY = x2 | y1;
    u32 v4 = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = v3 | v4;
    u32 y2 = (u16) (s16) (g - r1) << 16;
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

void Unk020fb6ccB::func_ov001_020fe120(s32 b) {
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
    func_ov001_020fd744_inline(&mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    x = (b + 300) * (b + 300) * (b + 300) / 0x493e0;
    y = (x - 250) / 50;
    i = func_ov001_020fe050_inline(y, data_ov001_020fef00);
    z = x / 50;
    for (; i <= z; i++) {
        r.mUnk_00 = i * 130 + 0x10e1;
        r.mUnk_04 = i * 130 + 0x10e1;
        __clear(&p, 12);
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
        q = (u32) (x - i * 50 << 12) / 300;
        n = 0x1000 - q << 8;
        VEC_MultAdd(_ll_mul(func_ov001_020fead4(q = q * 5), n) + 0x800 >> 12, &u, &p, &p);
        VEC_MultAdd(_ll_mul(func_ov001_020feabc(q), n) + 0x800 >> 12, &v, &p, &p);
        if (n < 100000) {
            n = func_ov001_020feabc((n << 14) / 100000);
        } else {
            n = 0x1000;
        }
        k = func_020b2bd4(&r, 4);
        func_ov001_020fe050(k, p.x, p.y, p.z / 32, n);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    w = (u32) (b << 12) / 300;
    w = 0x1000 - w;
    z = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(w))));
    w = _ll_mul(FX_Sqrt(FX_Sqrt(w)), z) + 0x800 >> 12;
    if (w > 0) {
        w = func_020c1718(w);
    }
    func_ov001_020fd744_inline(&mUnk_08, 0x200f0000);
    w = func_ov001_020fd6c8_inline(data_ov001_020fef0c, w);
    c = w - 0x1000;
    reg_G3_MTX_SCALE = c / 4;
    reg_G3_MTX_SCALE = c / 8;
    reg_G3_MTX_SCALE = 0x1000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_08.func_ov001_020fe6b8(0x80000, 0x60000, -4, w);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void Unk020fb6ccB::func_ov001_020fe050(s32 b, s32 c, s32 d, s32 e, s32 f) {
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
    mUnk_1c.func_ov001_020fe6b8(c + 0x80000, d + 0x60000, -1, (_ll_mul(r, f) + 0x800) >> 12);
    reg_G3_END_VTXS = 0;
}

void Back2::func_ov001_020fdd6c(s32 b) {
    u32 r;
    u32 s;
    s32 t;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0x7fff;
    func_v0(b);
    func_ov001_020fd744_inline(&mUnk_68, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_68.func_ov001_020fe7d4(0x80000, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov001_020fd744_inline(&mUnk_18, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_18.func_ov001_020fe7d4(0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov001_020fd744_inline(&mUnk_04, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_04.func_ov001_020fe7d4(0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    func_ov001_020fd744_inline(&mUnk_54, 0x50000);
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

void Land2::func_v0(u32 b) {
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
    func_ov001_020fd744_inline(&mUnk_7c, 0xf0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov001_020fe7d4(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    func_ov001_020fda34(this, &mUnk_cc, 0x57, 0x12, 0x1000 - (func_ov001_020fead4(b * 0x1f40) + 0x1000) / 4);
    func_ov001_020fda34(this, &mUnk_cc, 0xd8, 0x22, 0x1000 - (func_ov001_020fead4(b * 0x1b58) + 0x1000) / 4);
    func_ov001_020fda34(this, &mUnk_e0, 0x28, 0x14, 0x1000 - (func_ov001_020fead4(b * 0x1770) + 0x1000) / 4);
    func_ov001_020fda34(this, &mUnk_e0, 0xf, 0xa, 0x1000 - (func_ov001_020fead4(b * 0x1388) + 0x1000) / 4);
    func_ov001_020fda34(this, &mUnk_e0, 0xf0, 0xf, 0x1000 - (func_ov001_020fead4(b * 0xfa0) + 0x1000) / 4);
    s = b * 4;
    r.mUnk_00 = 1;
    r.mUnk_04 = 1;
    for (i = 0; i < 12; i++) {
        s32 x = func_020b2bd4(&r, 3);
        s32 y = func_020b2bd4(&r, 0x6000);
        s32 z = func_020b2bd4(&r, 0x8000);
        func_ov001_020fd84c(x, y - 0x3000, (s + z) & 0xfff);
    }
    d = b * 0x30;
    e = (b >> 3) & 3;
    if (((b >> 7) & 1) == 0) {
        e = 4;
    }
    g = func_ov001_020fead4(d);
    h = func_ov001_020feabc(d);
    j = func_ov001_020fead4(d);
    func_ov001_020fd744(e, (_ll_mul(g, 0x1770) + 0x800) >> 12, h - 0xfa0, -2, (0x1000 - j) / 2, 0x4000);
}

void func_ov001_020fda34(Land2 *a, Unk020fb59cC *b, s32 c, s32 d, s16 e) {
    func_ov001_020fd744_inline(b, 0xf0000);
    reg_G3_POLYGON_ATTR = (e * 31 / 0x1000 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    b->func_ov001_020fe7d4(c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

void Land2::func_ov001_020fd84c(s32 b, s16 c, s16 d) {
    Unk020fb59cC *s;
    s32 r;
    switch (b) {
        case 0:
            func_ov001_020fd744_inline(&mUnk_90, 0x200f0000);
            break;
        case 1:
            func_ov001_020fd744_inline(&mUnk_a4, 0x200f0000);
            break;
        case 2:
            func_ov001_020fd744_inline(&mUnk_b8, 0x200f0000);
            break;
    }
    r = func_020c1718(d * 8 + 0x1000);
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_90.func_ov001_020fe6b8(((_ll_mul((c << 8) / 2, r) + 0x800) >> 12) + 0x80000, r * 150 + 0x32000, -r / 1000 - 1,
                                r * 2);
    reg_G3_END_VTXS = 0;
}

void Land2::func_ov001_020fd744(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    func_ov001_020fd744_inline(&mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020fead4(g), func_ov001_020feabc(g));
    func_ov001_020fe460(&mUnk_f4, 0, b * 36, 36, (b + 1) * 36, 0x80000, 0x60000, e, f);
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

void Sea2::func_v0(u32 b) {
    u32 s28;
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
    s32 i;
    s32 j;
    u32 m;
    u32 b6;
    Unk020b2bfc r;
    func_ov001_020fd744_inline(&mUnk_7c, 0xf0000);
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
    func_ov001_020fd744_inline(&mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR = ((func_ov001_020fead4(b * 0xfa0) + 0x1000) / 2 * 12 / 0x1000 + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_90.func_ov001_020fe7d4(0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    r.mUnk_00 = 13;
    r.mUnk_04 = 13;
    s56 = b * 16;
    c1 = func_ov001_020fead4(s56);
    func_ov001_020fcf98(0, c1 * 2, -func_ov001_020feabc(s56) / 2, -2, 0x1000, 0x4000);
    for (m = 0; m < 8; m++) {
        t1 = func_ov001_020fe120_inline(&r, 0x9c4);
        t2 = func_ov001_020fe120_inline(&r, 0x9c4);
        t3 = func_ov001_020feabc(s56);
        t4 = -func_ov001_020fead4(s56) / 2;
        func_ov001_020fcf98(1, t2 + t3 * 2, t4 + t1, -1, 0x1000, 0xc000);
    }
    s28 = b * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    k = 0;
    while (k < 32) {
        b6 = (s28 + func_020b2bd4(&r, 0x8000)) & 0xfff;
        t1 = func_ov001_020fe120_inline(&r, 0x1f4000);
        s60 = b6 * 500;
        t5 = t1 + func_ov001_020fead4(s60) * 2;
        t2 = func_ov001_020fe120_inline(&r, 0x1f4000);
        t6 = t2 + func_ov001_020feabc(s60) * 2;
        func_ov001_020fd128(t5, t6, b6, 0x1000 - func_020b2bd4(&r, 0x800));
        n = 0;
        s40 = b6 * 800;
        for (; n < func_020b2bd4(&r, 4); n++) {
            t1 = func_ov001_020fe120_inline(&r, 0x40);
            t2 = func_ov001_020fe120_inline(&r, 0x40000);
            t3 = func_ov001_020fe120_inline(&r, 0x40000);
            c1 = func_ov001_020fead4(s40);
            c2 = func_ov001_020feabc(s40);
            func_ov001_020fd128(t5 + t3 - 0x20000 + c1 * 5, t6 + t2 - 0x20000 + c2 * 5, b6 + t1 - 32,
                                (0x1000 - func_020b2bd4(&r, 0x800)) >> 2);
        }
        k++;
    }
}

void Sea2::func_ov001_020fd128(s32 b, s32 c, s32 d, s32 e) {
    s32 f;
    f = (s32) ((_ll_mul(func_020c1718(d * 8 + 0x1000), e) + 0x800) >> 12);
    reg_G3_TEXIMAGE_PARAM =
        func_ov001_020fd744_inline2((Unk020fd744) mUnk_a4.mUnk_00, func_ov001_020feaf0(mUnk_a4.mUnk_04 - 1) - 2,
                                    func_ov001_020feaf0(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0x200f0000);
    if (mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_a4.mUnk_10 >> (4 - (mUnk_a4.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov001_020fe6b8((s32) ((_ll_mul(b, f) + 0x800) >> 12) + 0x28000,
                                (s32) ((_ll_mul(c, f) + 0x800) >> 12) + 0x28000, -3, f);
    reg_G3_END_VTXS = 0;
}

void Sea2::func_ov001_020fcf98(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    if (d > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    if (b == 0) {
        reg_G3_TEXIMAGE_PARAM =
            func_ov001_020fd744_inline2((Unk020fd744) mUnk_e0.mUnk_00, func_ov001_020feaf0(mUnk_e0.mUnk_04 - 1) - 2,
                                        func_ov001_020feaf0(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0x200c0000);
        if (mUnk_e0.mUnk_10 != -1) {
            reg_G3_TEXPLTT_BASE = (u32) mUnk_e0.mUnk_10 >> (4 - (mUnk_e0.mUnk_00 == 2 ? 1 : 0));
        }
    } else {
        reg_G3_TEXIMAGE_PARAM =
            func_ov001_020fd744_inline2((Unk020fd744) mUnk_cc.mUnk_00, func_ov001_020feaf0(mUnk_cc.mUnk_04 - 1) - 2,
                                        func_ov001_020feaf0(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0x200c0000);
        if (mUnk_cc.mUnk_10 != -1) {
            reg_G3_TEXPLTT_BASE = (u32) mUnk_cc.mUnk_10 >> (4 - (mUnk_cc.mUnk_00 == 2 ? 1 : 0));
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020fead4(g), func_ov001_020feabc(g));
    reg_G3_BEGIN_VTXS = 1;
    if (b == 0) {
        mUnk_e0.func_ov001_020fe6b8(0x80000, 0x60000, e, f);
    } else {
        mUnk_cc.func_ov001_020fe6b8(0x80000, 0x60000, e, f);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

static inline const s32 &func_ov001_020fce5c_inline(const s32 &a, const s32 &b) {
    return a < b ? a : b;
}

static inline const s32 &func_ov001_020fce5c_inline2(const s32 &a, const s32 &b) {
    return a < b ? b : a;
}

void func_ov001_020fce5c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h) {
    s32 s = e;
    s32 t;
    s32 r;
    t = func_020c1734((e & 0xfff) - 0x200, 0xc00);
    e = (e & 0xfffff000) |
        func_ov001_020fce5c_inline2(func_ov001_020fce5c_inline(data_ov001_020fef10, t), data_ov001_020fef08);
    *f = a + (s32) ((_ll_mul(c - a, s) + 0x800) >> 12);
    r = (s32) ((_ll_mul((s & 0xfff) << 2, (s & 0xfff) - 0x1000) + 0x800) >> 12) / 0x100;
    *g = b + (r + (s32) ((_ll_mul(d - b, s) + 0x800) >> 12));
    e = e & 0xfff;
    if (e < 0x55) {
        *h = 0;
    } else if (e < 0xaa) {
        *h = 1;
    } else if (e < 0x100) {
        *h = 2;
    } else if (e < 0xf00) {
        *h = 3;
    } else if (e < 0xf56) {
        *h = 4;
    } else if (e < 0xfab) {
        *h = 5;
    } else {
        *h = 6;
    }
}

static inline void func_ov001_020fbba8_inline(Unk020fd744 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000))) | (e << 16) | 0x20000000;
}

static inline void func_ov001_020fbba8_inline2(Unk020fd744 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = (b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000)) | e;
}

static inline s32 func_ov001_020fbba8_inline3(s32 a, s32 b, s32 c) {
    s32 q = (func_ov001_020fead4(a) + 0x1800) / 3;
    s32 w = func_ov001_020fead4(b) + 0x1000;
    s32 t = c;
    if (t != 0) {
        w /= t;
    }
    return MUL_FIXED12_ROUNDED(w, q);
}

void Forest2::func_v0(u32 b) {
    func_ov001_020fbba8_inline2((Unk020fd744) mUnk_7c.mUnk_00, func_ov001_020feaf0(mUnk_7c.mUnk_04 - 1) - 2,
                                func_ov001_020feaf0(mUnk_7c.mUnk_08 - 1) - 2, mUnk_7c.mUnk_0c, 0x000f0000);
    if (mUnk_7c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_7c.mUnk_10 >> (4 - (mUnk_7c.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov001_020fe7d4(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    s32 d = b * 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    s32 r = -func_ov001_020fead4(d) / 3 + 1000;
    reg_G3_MTX_TRANS = func_ov001_020feabc(d) / 6;
    reg_G3_MTX_TRANS = r;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x1000;
    G3_RotZ(func_ov001_020feabc(d), func_ov001_020fead4(d));

    func_ov001_020fbba8_inline((Unk020fd744) mUnk_180.mUnk_00, func_ov001_020feaf0(mUnk_180.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_180.mUnk_08 - 1) - 2, mUnk_180.mUnk_0c, 0xf);
    if (mUnk_180.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_180.mUnk_10 >> (4 - (mUnk_180.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov001_020fe5ac(&mUnk_180, 0, 0, 0x20, 0x20, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    r = func_ov001_020fbba8_inline3(b * 0x190, b * 0x7d0, 0x3c);
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_a4.mUnk_00, func_ov001_020feaf0(mUnk_a4.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_a4.mUnk_10 >> (4 - (mUnk_a4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov001_020fe7d4(r * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    r = func_ov001_020fbba8_inline3(b * 0x190 + 100, b * 0x9c4, 0x3c) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_b8.mUnk_00, func_ov001_020feaf0(mUnk_b8.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_b8.mUnk_08 - 1) - 2, mUnk_b8.mUnk_0c, 0xf);
    if (mUnk_b8.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_b8.mUnk_10 >> (4 - (mUnk_b8.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_b8.func_ov001_020fe7d4(0xca000, r + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline((Unk020fd744) mUnk_cc.mUnk_00, func_ov001_020feaf0(mUnk_cc.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xf);
    if (mUnk_cc.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_cc.mUnk_10 >> (4 - (mUnk_cc.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_cc.func_ov001_020fe7d4(0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    r = func_ov001_020fbba8_inline3(b * 100, b * 0xfa0, 30) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_e0.mUnk_00, func_ov001_020feaf0(mUnk_e0.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xf);
    if (mUnk_e0.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_e0.mUnk_10 >> (4 - (mUnk_e0.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_e0.func_ov001_020fe7d4(0xe4000, r + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    r = func_ov001_020fbba8_inline3(b * 100 + 25, b * 0x1194, 30) / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_f4.mUnk_00, func_ov001_020feaf0(mUnk_f4.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_f4.mUnk_08 - 1) - 2, mUnk_f4.mUnk_0c, 0xf);
    if (mUnk_f4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_f4.mUnk_10 >> (4 - (mUnk_f4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_f4.func_ov001_020fe7d4(0x24000, r + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    func_ov001_020fbba8_inline((Unk020fd744) mUnk_108.mUnk_00, func_ov001_020feaf0(mUnk_108.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_108.mUnk_08 - 1) - 2, mUnk_108.mUnk_0c, 0xf);
    if (mUnk_108.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_108.mUnk_10 >> (4 - (mUnk_108.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r = func_ov001_020fbba8_inline3(b * 100, b * 0x1f40, 50) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 5, b * 0x2134, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 10, b * 0x1b58, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 15, b * 0x2328, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 20, b * 0x251c, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 25, b * 0x1770, 150) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    func_ov001_020fe5ac(&mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    r = func_ov001_020fbba8_inline3(b * 100 + 5, b * 0xbb8, 80) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_11c.mUnk_00, func_ov001_020feaf0(mUnk_11c.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_11c.mUnk_08 - 1) - 2, mUnk_11c.mUnk_0c, 0xf);
    if (mUnk_11c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_11c.mUnk_10 >> (4 - (mUnk_11c.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_11c.func_ov001_020fe7d4(0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 15, b * 0xbb8, 70) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_130.mUnk_00, func_ov001_020feaf0(mUnk_130.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_130.mUnk_08 - 1) - 2, mUnk_130.mUnk_0c, 0xf);
    if (mUnk_130.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_130.mUnk_10 >> (4 - (mUnk_130.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_130.func_ov001_020fe7d4(0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100, b * 0xdac, 80) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_144.mUnk_00, func_ov001_020feaf0(mUnk_144.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_144.mUnk_08 - 1) - 2, mUnk_144.mUnk_0c, 0xf);
    if (mUnk_144.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_144.mUnk_10 >> (4 - (mUnk_144.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_144.func_ov001_020fe7d4(0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov001_020fbba8_inline3(b * 100 + 25, b * 0xaf0, 50) * 30 / 2;
    func_ov001_020fbba8_inline((Unk020fd744) mUnk_158.mUnk_00, func_ov001_020feaf0(mUnk_158.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_158.mUnk_08 - 1) - 2, mUnk_158.mUnk_0c, 0xf);
    if (mUnk_158.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_158.mUnk_10 >> (4 - (mUnk_158.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov001_020feabc(r), func_ov001_020fead4(r));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_158.func_ov001_020fe7d4(0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    s32 n = b + 0x9c;
    u32 z, c;
    s32 x = func_ov001_020fead4(n * 200) / 0x100 + 8;
    s32 y = func_ov001_020fead4(n * 1000);
    z = n * 4 + MUL_FIXED12_ROUNDED(y, x);
    s32 l = func_ov001_020fead4(n * 200) / 0x80 + 8;
    y = func_ov001_020fead4(n * 1000);
    c = n * 2 + MUL_FIXED12_ROUNDED(y, l);
    z = z * 10 / 10;
    c = c * 10 / 10 % 0xc0;
    func_ov001_020fba8c(z & 0xff, c, 0x1000, (s16) (n * 1000 + func_ov001_020feabc(n * 1000)));

    func_ov001_020fbba8_inline((Unk020fd744) mUnk_90.mUnk_00, func_ov001_020feaf0(mUnk_90.mUnk_04 - 1) - 2,
                               func_ov001_020feaf0(mUnk_90.mUnk_08 - 1) - 2, mUnk_90.mUnk_0c, 0xf);
    if (mUnk_90.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_90.mUnk_10 >> (4 - (mUnk_90.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = (((func_ov001_020fead4(b * 0x1f40) + 0x1000) / 2 * 7) / 0x1000 + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = 0x7fff;
    mUnk_90.func_ov001_020fe7d4(0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    s32 p1;
    s32 p2;
    s32 p3;
    s16 h1 = b * 96 + 0xdcc6;
    func_ov001_020fce5c(0xc0, 0x78, 0x40, 96, h1, &p1, &p2, &p3);
    func_ov001_020fb964((s16) p1, (s16) p2, -3, 0x1000, (s16) p3, 0);
    s16 h5 = d + 0xd477;
    func_ov001_020fce5c(0x46, 0x9b, 0xaa, 0xa0, h5, &p1, &p2, &p3);
    func_ov001_020fb964((s16) p1, (s16) p2, -3, 0x800, (s16) p3, 1);
    h5 = d + 0xb3b2;
    func_ov001_020fce5c(0xc0, 0x64, 0x74, 0xa0, h5, &p1, &p2, &p3);
    func_ov001_020fb964((s16) p1, (s16) p2, -1, 0x800, (s16) p3, 0);
}

inline Unk020fb6ccB::Unk020fb6ccB() : mUnk_00(0), mUnk_04(0) {
    data_ov001_020ff620 = this;
    mUnk_08.func_ov001_020fe8b8(1, "/title/pokemonD_t.dat", 0x80, 0x80, "/title/pokemonD_p.dat", 0x40);
    mUnk_1c.func_ov001_020fe8b8(1, "/title/starC_t.dat", 0x20, 0x20, "/title/starC_p.dat", 0x40);
}

inline Unk020fb6ccB::~Unk020fb6ccB() {
    data_ov001_020ff620 = 0;
}

void Forest2::func_ov001_020fba8c(s16 b, s16 c, s32 d, s32 e) {
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov001_020feabc(e), func_ov001_020fead4(e));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    reg_G3_TEXIMAGE_PARAM =
        func_ov001_020fd744_inline2((Unk020fd744) mUnk_16c.mUnk_00, func_ov001_020feaf0(mUnk_16c.mUnk_04 - 1) - 2,
                                    func_ov001_020feaf0(mUnk_16c.mUnk_08 - 1) - 2, mUnk_16c.mUnk_0c, 0x200f0000);
    if (mUnk_16c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_16c.mUnk_10 >> (4 - (mUnk_16c.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_16c.func_ov001_020fe6b8(b << 12, c << 12, (-d * 5) / 0x1000, d);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void Forest2::func_ov001_020fb964(s16 b, s16 c, s32 d, s16 e, s32 f, u8 g) {
    f = (s16) (6 - f % 7);
    reg_G3_TEXIMAGE_PARAM =
        func_ov001_020fd744_inline2((Unk020fd744) mUnk_194.mUnk_00, func_ov001_020feaf0(mUnk_194.mUnk_04 - 1) - 2,
                                    func_ov001_020feaf0(mUnk_194.mUnk_08 - 1) - 2, mUnk_194.mUnk_0c, 0x200f0000);
    if (mUnk_194.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) mUnk_194.mUnk_10 >> (4 - (mUnk_194.mUnk_00 == 2 ? 1 : 0));
    }
    reg_G3_BEGIN_VTXS = 1;
    if (g == 0) {
        func_ov001_020fe460(&mUnk_194, 0, (s16) (f * 27), 0x23, (s16) ((f + 1) * 27), b << 12, c << 12, d, e);
    } else {
        func_ov001_020fe460(&mUnk_194, 0x23, (s16) (f * 27), 0, (s16) ((f + 1) * 27), b << 12, c << 12, d, e);
    }
    reg_G3_END_VTXS = 0;
}

inline Back2::Back2() {
    mUnk_04.func_ov001_020fe8b8(1, "/title/ranger_logo_final_t.dat", 0xc4, 0x66, "/title/ranger_logo_final_p.dat",
                                0x200);
    mUnk_18.func_ov001_020fe8b8(1, "/title/ranger_logo_final_back_t.dat", 0xb5, 0x73,
                                "/title/ranger_logo_final_back_p.dat", 0x200);
    mUnk_2c.func_ov001_020fe8b8(1, "/title/title_main_back_t.dat", 0x82, 0x5a, "/title/title_main_back_p.dat", 0x40);
    mUnk_40.func_ov001_020fe8b8(6, "/title/title_main_star_t.dat", 0xfd, 0x32, "/title/title_main_star_p.dat", 0x40);
    mUnk_54.func_ov001_020fea0c(6, data_ov001_020feb40, 0x10, 8, data_ov001_020feafc, 0x10);
    mUnk_68.func_ov001_020fe8b8(3, "/title/copyright_t.dat", 0x100, 0x20, "/title/copyright_p.dat", 0x20);
}

inline Land2::Land2() {
    mUnk_7c.func_ov001_020fe8b8(4, "/title/pokemonA_t.dat", 0x100, 0xc0, "/title/pokemonA_p.dat", 0x200);
    mUnk_90.func_ov001_020fe8b8(1, "/title/cloudA_t.dat", 0x6c, 0x2f, "/title/cloudA_p.dat", 0x40);
    mUnk_a4.func_ov001_020fe8b8(1, "/title/cloudB_t.dat", 0x6c, 0x2f, "/title/cloudB_p.dat", 0x40);
    mUnk_b8.func_ov001_020fe8b8(1, "/title/cloudC_t.dat", 0x6c, 0x2f, "/title/cloudC_p.dat", 0x40);
    mUnk_cc.func_ov001_020fe8b8(1, "/title/starA_t.dat", 0x12, 0x17, "/title/starA_p.dat", 0x40);
    mUnk_e0.func_ov001_020fe8b8(1, "/title/starB_t.dat", 6, 7, "/title/starB_p.dat", 0x40);
    mUnk_f4.func_ov001_020fe8b8(1, "/title/onidrill1_t.dat", 0x24, 0xb4, "/title/onidrill1_p.dat", 0x40);
}

inline Sea2::Sea2() {
    mUnk_7c.func_ov001_020fe8b8(4, "/title/pokemonB_t.dat", 256, 192, "/title/pokemonB_p.dat", 512);
    mUnk_90.func_ov001_020fe8b8(6, "/title/light_t.dat", 128, 150, "/title/light_p.dat", 64);
    mUnk_a4.func_ov001_020fe8b8(1, "/title/bubble_t.dat", 32, 32, "/title/bubble_p.dat", 64);
    mUnk_b8.func_ov001_020fe8b8(1, "/title/fish_t.dat", 32, 16, "/title/fish_p.dat", 64);
    mUnk_cc.func_ov001_020fe8b8(1, "/title/lovecass_t.dat", 16, 16, "/title/lovecass_p.dat", 64);
    mUnk_e0.func_ov001_020fe8b8(1, "/title/mantain_t.dat", 32, 16, "/title/mantain_p.dat", 64);
}

inline Forest2::Forest2() {
    mUnk_7c.func_ov001_020fe8b8(4, "/title/pokemonC_t.dat", 256, 192, "/title/pokemonC_p.dat", 512);
    mUnk_90.func_ov001_020fe8b8(6, "/title/sun_light_t.dat", 217, 160, "/title/sun_light_p.dat", 64);
    mUnk_a4.func_ov001_020fe8b8(3, "/title/treeA_00_t.dat", 100, 116, "/title/treeA_00_p.dat", 32);
    mUnk_b8.func_ov001_020fe8b8(3, "/title/treeA_01_t.dat", 108, 141, "/title/treeA_01_p.dat", 32);
    mUnk_cc.func_ov001_020fe8b8(3, "/title/treeB_00_t.dat", 256, 118, "/title/treeB_00_p.dat", 32);
    mUnk_e0.func_ov001_020fe8b8(3, "/title/treeC_00_t.dat", 57, 110, "/title/treeC_00_p.dat", 32);
    mUnk_f4.func_ov001_020fe8b8(3, "/title/treeC_01_t.dat", 72, 119, "/title/treeC_01_p.dat", 32);
    mUnk_108.func_ov001_020fe8b8(3, "/title/treeD_00_t.dat", 155, 78, "/title/treeD_00_p.dat", 32);
    mUnk_11c.func_ov001_020fe8b8(3, "/title/treeE_00_t.dat", 55, 31, "/title/treeE_00_p.dat", 32);
    mUnk_130.func_ov001_020fe8b8(3, "/title/treeE_01_t.dat", 45, 36, "/title/treeE_01_p.dat", 32);
    mUnk_144.func_ov001_020fe8b8(3, "/title/treeE_02_t.dat", 80, 50, "/title/treeE_02_p.dat", 32);
    mUnk_158.func_ov001_020fe8b8(3, "/title/treeE_03_t.dat", 74, 44, "/title/treeE_03_p.dat", 32);
    mUnk_16c.func_ov001_020fe8b8(3, "/title/leaf_00_t.dat", 25, 22, "/title/leaf_00_p.dat", 32);
    mUnk_180.func_ov001_020fe8b8(1, "/title/onidrill2_t.dat", 32, 32, "/title/onidrill2_p.dat", 64);
    mUnk_194.func_ov001_020fe8b8(1, "/title/manky_t.dat", 35, 189, "/title/manky_p.dat", 64);
}

UnkStruct_020fb6cc::UnkStruct_020fb6cc()
    : mUnk_08(0), mUnk_0c(0), mUnk_0e(1), mUnk_0f(0), mUnk_14(0), mUnk_18(0), mUnk_1c(0) {
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    mUnk_00 = new Unk020fb6ccB;
    mUnk_04 = (Back2 *) func_020b20e8(sizeof(Forest2));
    new (mUnk_04) Land2;
}

UnkStruct_020fb6cc::~UnkStruct_020fb6cc() {
    func_020b20b0(mUnk_04);
    delete mUnk_00;
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020a60cc(&mUnk_10, 10);
}

void UnkStruct_020fb6cc::func_ov001_020fad9c() {
    u32 r6;
    u32 r5;
    s32 v;
    s32 x;
    s32 y;
    if (mUnk_1c != 0) {
        func_020a60ec(&mUnk_10, 0xe2, 1);
        mUnk_1c = 0;
    }
    reg_GX_POWCNT;
    mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? 1 : 0;
    mUnk_0e = 1;
    v = func_020a5a10(data_020f4fb0, 0x32);
    r6 = mUnk_08;
    mUnk_08 = mUnk_08 + (v != 0 ? 2 : 1);
    if (mUnk_0e != 0) {
        r5 = mUnk_08;
        if (r5 % 0xc6c > 0x84 && r5 % 0xc6c < 0x12c) {
            x = (u32) mUnk_08 % 0xc6c + 0x12c;
            y = r6 % 0xc6c + 0x12c;
            x = x * x * x / 0x493e0 / 50;
            y = y * y * y / 0x493e0 / 50;
            if (x != y) {
                mUnk_20.func_v8(0x7f);
                mUnk_20.func_v2(0x50);
            }
        }
        if (r6 % 0xc6c < 0x12c && mUnk_08 % 0xc6c >= 0x12c) {
            func_020a5c0c(data_020f4fb8, 0x7f);
            func_020a5d28(data_020f4fb8, 0x2012);
        }
        if (r6 / 0xc6c != mUnk_08 / 0xc6c) {
            mUnk_00->~Unk020fb6ccB();
            new (mUnk_00) Unk020fb6ccB;
            mUnk_0c = (mUnk_0c + 1) % 3;
            switch (mUnk_0c) {
                case 0:
                    new (mUnk_04) Land2;
                    break;
                case 1:
                    new (mUnk_04) Sea2;
                    break;
                case 2:
                    new (mUnk_04) Forest2;
                    break;
            }
        }
        if ((r6 - 1) / 0xc6c != (mUnk_08 - 1) / 0xc6c) {
            mUnk_18 = 60;
        }
        if (func_020a60dc(&mUnk_10) == 0 && (r6 - 1) % 0xc6c < 0x168 && (mUnk_08 - 1) % 0xc6c >= 0x168) {
            mUnk_1c = 1;
            mUnk_18 = 0;
            mUnk_14 = 0x7f;
        }
    } else if (mUnk_0f == 0 && func_020a60dc(&mUnk_10) == 0 && mUnk_08 % 0xc6c > 13) {
        mUnk_1c = 1;
        mUnk_18 = 0;
        mUnk_14 = 0x7f;
    }
    if (mUnk_18 != 0) {
        mUnk_18 = mUnk_18 - 1;
        if (mUnk_18 == 0) {
            func_020a60cc(&mUnk_10, 1);
        }
        func_020a5f3c(data_020f4fb4, mUnk_14 * mUnk_18 / 60);
    } else {
        func_020a5f3c(data_020f4fb4, mUnk_14);
    }
}

void func_ov001_020facc4(s32 a, s16 b) {
    s32 c;
    s32 *p;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    c = (s32) ((_ll_mul(b, 31) + 0x800) >> 12);
    p = &data_ov001_020feef4;
    if (*p >= c) {
        p = &c;
    }
    if ((s16) *p != 0) {
        reg_G3_POLYGON_ATTR = ((s16) *p << 16) | 0x0a0000c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = a != 0 ? 0 : 0x7fff;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0xffec;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    }
}

void UnkStruct_020fb6cc::func_ov001_020fac00() {
    u32 r;
    if (mUnk_0e != 0) {
        r = mUnk_08 % 0xc6c;
        if (r < 300) {
            mUnk_00->func_ov001_020fe120(r);
        } else if (r < 360) {
            func_ov001_020facc4(0, 0x1000);
        } else {
            mUnk_04->func_ov001_020fdd6c(r);
            if (r < 90) {
                func_ov001_020facc4(1, (s16) (((90 - r) << 12) / 90));
            } else if (r >= 360 && r < 470) {
                func_ov001_020facc4(0, (s16) (((470 - r) << 12) / 90));
            } else if (r >= 0xc12 && r < 0xc6c) {
                func_ov001_020facc4(1, (s16) (((r - 0xc12) << 12) / 90));
            }
        }
    } else {
        mUnk_04->func_ov001_020fdd6c(mUnk_08);
    }
}

#pragma thumb off
