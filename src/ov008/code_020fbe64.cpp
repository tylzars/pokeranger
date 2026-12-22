#include "ov008/code_020fbe64.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c54f0.h"
#include "code_020c5678.h"
#include "vram_load_3d_graphics.h"
#include "file_archive_access_7.h"
#include "main/code_020aef18.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_0209b7a8.h"
#include "main/code_020d93b4.h"
#include "code_020c39b8.h"
#include "cpu_copy_fill.h"
#include "registers.h"
#include "ov008/code_020fb0c0_ov008.h"
#include "main/code_02096248.h"
#include "code_020d2b04.h"
#include "code_020d3544.h"
#include "code_020d3510.h"
#include "fixed_arctangent.h"
#include "code_020c1734.h"
#include "code_020c1504.h"
#include "ov008/code_020fa3a0_ov008.h"

extern char data_ov008_020fd2a4[];
extern char data_ov008_020fd2c0[];
extern char data_ov008_020fd2dc[];
extern char data_ov008_020fd2f8[];

#pragma thumb on

static inline s32 func_ov008_020fcb78_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void *func_ov008_020fcb78(void *a) {
    FSFile f1;
    FSFile f2;
    FSFile f3;
    FSFile f4;
    u8 *p;
    u16 *q;
    u32 i;
    u8 *r;
    u32 n;
    u32 k = 1;
    func_020b46d8(&f1, data_ov008_020fd2a4);
    p = (u8 *) func_020b20e8(func_020b4554(&f1) * k);
    func_020b44a0(&f1, p, 0);
    func_020b46d8(&f2, data_ov008_020fd2c0);
    q = (u16 *) func_020b20e8(((func_020b4554(&f2) >> 1) + 1) << 1);
    func_020b44a0(&f2, q, 0);
    for (i = 0; i < func_020b4554(&f1); i++) {
        r = p + i;
        n = p[i];
        if (n < func_020b4554(&f2)) {
            s32 v = q[*r];
            *r = ((v & 0x3c0) >> 2) | ((v & 0x1e) >> 1);
        }
    }
    func_020b20b0(q);
    DC_FlushRange(p, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(p, 0x10000, func_020b4554(&f1));
    GX_EndLoadTex();
    func_020b20b0(p);
    if (func_ov008_020fcb78_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov008_020fcb78_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    func_020b46d8(&f3, data_ov008_020fd2dc);
    p = (u8 *) func_020b20e8(func_020b4554(&f3) * k);
    func_020b44a0(&f3, p, 0);
    DC_FlushRange(p, func_020b4554(&f3));
    GX_BeginLoadTex();
    GX_LoadTex(p, 0x14000, func_020b4554(&f3));
    GX_EndLoadTex();
    func_020b20b0(p);
    func_020b46d8(&f4, data_ov008_020fd2f8);
    q = (u16 *) func_020b20e8(((func_020b4554(&f4) >> 1) + 1) << 1);
    func_020b44a0(&f4, q, 0);
    DC_FlushRange(q, func_020b4554(&f4));
    GX_BeginLoadTexPltt();
    func_020c5548(q, 0x1200, ((func_020b4554(&f4) >> 1) + 1) << 1);
    func_020c54f0();
    func_020b20b0(q);
    if (func_ov008_020fcb78_inline(&f4) != 0) {
        FS_CloseFile(&f4);
    }
    if (func_ov008_020fcb78_inline(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    return a;
}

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
    u8 *d = (u8 *) ::operator new(b);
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
    __clear(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        ::operator delete(a->mUnk_00);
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
    m[4] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    func_ov008_020fc83c(&e, h, m[4]);
    e.mUnk_10 = a->mUnk_04;
    __clear(&m[1], 1);
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    __clear(&m[2], 1);
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j);
    e.mUnk_04 += j;
    __clear(&m[3], 1);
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
    func_020af51c_inline(&e, h, Unk020a9b4cG());
    e.mUnk_10 = a->mUnk_04;
    Unk020a9b4cG();
    func_020d342c(e.mUnk_00 + e.mUnk_10 + e.mUnk_04, 0, b * 4);
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    Unk020a9b4cG();
    j = l - k;
    e.mUnk_10 -= j;
    func_020d3440(e.mUnk_00 + e.mUnk_10, k, j * 4);
    e.mUnk_04 += j;
    Unk020a9b4cG();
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
        __clear(&e[0], 1);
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
    __clear(&e, 1);
    a->mUnk_04 = a->mUnk_04 - b;
    if (a->mUnk_00 != 0) {
        ::operator delete(a->mUnk_00);
    }
    return a;
}

void func_ov008_020fc510(Unk020a9b4cA *a, u32 b, Unk020fc4f4G c) {
    u8 e[4];
    u32 f;
    if (b > a->mUnk_08 || a->mUnk_04 > a->mUnk_08 - b) {
        f = a->mUnk_04 + b - a->mUnk_08;
        __clear(&e[0], 1);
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

extern s16 data_020df688[];
extern u8 data_ov008_020fd228[];
extern u8 data_ov008_020fd248[];
extern u8 data_ov008_020fd268[];

static inline s32 func_ov008_020fbf0c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

#pragma thumb off

void func_ov008_020fc1e4(Unk020fa8b0B *a, s32 b, s32 c, u32 d, bool e, s32 f, s32 g, s32 h) {
    s32 r7;
    s32 r8;
    s32 r1;
    s32 r2;
    s32 r5;
    s32 i;
    s32 j;
    if (e != 0) {
        r7 = 5;
        r7 += a->mUnk_00;
        r5 = a->mUnk_08 + (r7 << 12) - (b << 12);
        i = (a->mUnk_04 + 5 << 12) + a->mUnk_0c - (c << 12);
        if (func_ov008_020fc4f4(r5) < 0x40000 && func_ov008_020fc4f4(i) < 0x40000) {
            r7 = FX_Sqrt(MUL_FIXED12_ROUNDED(r5, r5) + MUL_FIXED12_ROUNDED(i, i));
            if (r7 > 0) {
                i = FX_Atan2Idx(i, r5) >> 4 << 1;
                r1 = r7;
                j = data_020df688[i + 1];
                r7 = data_020df688[i];
                i = j;
                r1 >>= d + 5;
                if (r1 < 0x1000) {
                    r2 = func_020c1734(0x1000 - r1, 0x1000 + r1) >> 2;
                    if (d != 0) {
                        r2 <<= 1;
                    }
                    a->mUnk_10 += MUL_FIXED12_ROUNDED(i, r2) << 8;
                    a->mUnk_14 += MUL_FIXED12_ROUNDED(r7, r2) << 8;
                }
            }
        }
    }
    a->mUnk_10 = a->mUnk_10 - (a->mUnk_08 >> 3);
    a->mUnk_14 = a->mUnk_14 - (a->mUnk_0c >> 3);
    a->mUnk_10 = a->mUnk_10 >> 1;
    a->mUnk_14 = a->mUnk_14 >> 1;
    a->mUnk_08 = a->mUnk_08 + a->mUnk_10;
    a->mUnk_0c = a->mUnk_0c + a->mUnk_14;
    r5 = 0x1000;
    r8 = (a->mUnk_00 + 5 << 12) + a->mUnk_08 - (f << 12);
    r7 = (a->mUnk_04 + 5 << 12) + a->mUnk_0c - (g << 12);
    if (func_ov008_020fc4f4(r8) < 0x1000 && func_ov008_020fc4f4(r7) < 0x1000) {
        r5 = FX_Sqrt(MUL_FIXED12_ROUNDED(r8, r8) + MUL_FIXED12_ROUNDED(r7, r7));
    }
    r1 = r5;
    r1 >>= 7;
    if (r1 >= 0x1000) {
        h = 0;
    } else {
        h = MUL_FIXED12_ROUNDED(h, func_020c1734(0x1000 - r1, 0x1000 + r1));
    }
    a->mUnk_1c = a->mUnk_1c + (h >> 2);
    a->mUnk_1c = a->mUnk_1c - (data_020df688[((a->mUnk_18 << 4 & 0xffff) >> 4) * 2] >> 4);
    a->mUnk_1c = a->mUnk_1c >> 2;
    if (a->mUnk_1c > 512) {
        a->mUnk_1c = 512;
    }
    if (a->mUnk_1c < -512) {
        a->mUnk_1c = -512;
    }
    a->mUnk_18 = a->mUnk_18 + a->mUnk_1c;
    if (func_ov008_020fc4f4(a->mUnk_18 << 20 >> 20) < 128 && func_ov008_020fc4f4(a->mUnk_1c) < 128) {
        a->mUnk_1c = 0;
        a->mUnk_18 = a->mUnk_1c;
    }
}

Unk020fc4f4B *func_ov008_020fbf0c(Unk020fc4f4B *a, u32 b) {
    Unk020fc4f4G m[9];
    char v1[67];
    Unk020fc4f4A *p;
    Unk020fc4f4A *q;
    FSFile f1;
    FSFile f2;
    FSFile f3;
    u32 r6;
    u32 r7;
    a->mUnk_00.mUnk_00 = 0;
    a->mUnk_00.mUnk_04 = 0;
    a->mUnk_00.mUnk_08 = 0;
    a->mUnk_0c.mUnk_00 = 0;
    p = &a->mUnk_0c;
    p->mUnk_04 = 0;
    p->mUnk_08 = 0;
    a->mUnk_18.mUnk_00 = 0;
    q = &a->mUnk_18;
    q->mUnk_04 = 0;
    q->mUnk_08 = 0;
    sprintf((char *) v1, (const char *) data_ov008_020fd228, b);
    func_020b46d8(&f1, v1);
    r6 = func_ov008_020fc4fc(func_020b4554(&f1));
    m[3] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    r7 = a->mUnk_00.mUnk_04;
    if (r6 > r7) {
        func_ov008_020fc588(&a->mUnk_00, r6 - r7, m[3]);
    } else if (r6 < r7) {
        __clear(&m[6], 1);
        a->mUnk_00.mUnk_04 = a->mUnk_00.mUnk_04 - (r7 - r6);
    }
    func_020b44a0(&f1, a->mUnk_00.mUnk_00, 0);
    DC_FlushRange(a->mUnk_00.mUnk_00, a->mUnk_00.mUnk_04);
    sprintf((char *) v1, (const char *) data_ov008_020fd248, b);
    func_020b46d8(&f2, v1);
    r6 = func_ov008_020fc4fc(func_020b4554(&f2));
    m[4] = *(Unk020fc4f4G *) __clear(&m[1], 1);
    r7 = a->mUnk_18.mUnk_04;
    if (r6 > r7) {
        func_ov008_020fc588(&a->mUnk_18, r6 - r7, m[4]);
    } else if (r6 < r7) {
        __clear(&m[7], 1);
        a->mUnk_18.mUnk_04 = a->mUnk_18.mUnk_04 - (r7 - r6);
    }
    func_020b44a0(&f2, a->mUnk_18.mUnk_00, 0);
    DC_FlushRange(a->mUnk_18.mUnk_00, a->mUnk_18.mUnk_04);
    sprintf((char *) v1, (const char *) data_ov008_020fd268, b);
    func_020b46d8(&f3, v1);
    b = func_ov008_020fc4fc(func_020b4554(&f3));
    m[5] = *(Unk020fc4f4G *) __clear(&m[2], 1);
    r6 = a->mUnk_0c.mUnk_04;
    if (b > r6) {
        func_ov008_020fc588(&a->mUnk_0c, b - r6, m[5]);
    } else if (b < r6) {
        __clear(&m[8], 1);
        a->mUnk_0c.mUnk_04 = a->mUnk_0c.mUnk_04 - (r6 - b);
    }
    func_020b44a0(&f3, a->mUnk_0c.mUnk_00, 0);
    DC_FlushRange(a->mUnk_0c.mUnk_00, a->mUnk_0c.mUnk_04);
    if (func_ov008_020fbf0c_inline(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    if (func_ov008_020fbf0c_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov008_020fbf0c_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    return a;
}

void func_ov008_020fbe94(Unk020fc4f4B *a) {
    func_020b6674(data_020f5008, 63, (s32) a->mUnk_00.mUnk_00, 0, a->mUnk_00.mUnk_04);
    func_020b6674(data_020f5008, 54, (s32) a->mUnk_18.mUnk_00, 0, a->mUnk_18.mUnk_04);
    func_020b6674(data_020f5008, 57, (s32) a->mUnk_0c.mUnk_00, 0, a->mUnk_0c.mUnk_04);
}

void func_ov008_020fbe64(Unk020fa8b0B *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_22 = 0;
}
#pragma thumb on
