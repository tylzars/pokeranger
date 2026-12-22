#include "main/code_0205f778.h"
#include "main/code_020519cc.h"
#include "main/code_02003260.h"
#include "main/code_02053a20.h"
#include "main/code_02007558.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b5bec.h"
#include "main/code_020b60f8.h"
#include "main/code_020b62ac.h"
#include "main/code_020b45b8.h"
#include "main/code_020d580c.h"
#include "main/code_020621c0.h"
#include "main/code_020b2690.h"
#include "main/code_020b46fc.h"
#include "code_020c3de4.h"
#include "code_020c1734.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_02000b88.h"
#include "code_020cbe2c.h"
#include "main/code_020b2bb8.h"
#include "code_020c39b8.h"
#include "fixed_vector_math_4.h"
#include "main/code_02048acc.h"
#include "main/code_0205f738.h"

static char data_020e7c7c[] = "wipe/kiri_zentai.dat";
static char data_020e7ce0[] = "wipe/kiri3.dat";

static Unk020e7c0c data_020e7c0c[6] = {
    {-112, 8, 10, 8, 3276, 4096}, {-96, -20, 12, 6, 1638, 4096}, {-48, -2, 16, 10, 2457, 4096},
    {16, 2, 10, 8, 3276, 4096},   {8, -64, 28, 10, 0, 4096},     {56, -48, 24, 8, 819, 4096},
};
static s32 data_020e7b7c = 15;
static s32 data_020e7b78 = 25;
static s32 data_020e7b74 = 30;
static s32 data_020e7b6c = 30;
static s32 data_020e7b70 = 180;
static s32 data_020e7b80 = 364;

enum Unk0206118cA { Unk0206118cA_0 };

enum Unk02060df4A { Unk02060df4A_0 };

static inline void func_02060b3c_inline(MapWeatherSmokeWhite *a, Vec3 *w);

enum Unk02060a94A { Unk02060a94A_0 };

static inline void func_0205fc04_inline(s16 s, s16 t);

static inline void func_0205fc04_inline3(s16 x, s16 y, s16 z);

static inline void func_0205fc04_inline2(s16 x, s16 y);

static inline s32 func_02061f70_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

u8 *func_020620d0(Unk020519ccC *a, u8 *b, u32 c) {
    s32 i;
    s32 k;
    s32 m;
    s32 n;
    s32 j;
    Unk020613ccB t;
    u8 *g;

    if ((c & 3) != 0) {
        c += 4 - (c & 3);
    }
    i = 0;
    n = a->mUnk_0000;
    for (; i < n; i++) {
        if (func_020d580c((const char *) a->mUnk_0004[i].mUnk_00, (const char *) b) == 0) {
            a->mUnk_0004[i].mUnk_08 = 20;
            return (u8 *) a->mUnk_0004[i].mUnk_04;
        }
    }
    k = -1;
    if (n == 5) {
        m = 21;
        for (j = 0; j < n; j++) {
            if (m > a->mUnk_0004[j].mUnk_08) {
                m = a->mUnk_0004[j].mUnk_08;
                k = j;
            }
        }
        if (k == -1) {
            return 0;
        }
        func_020b20b0(a->mUnk_0004[k].mUnk_04);
    } else {
        k = n;
        a->mUnk_0000++;
    }
    t.mUnk_00 = 0;
    g = (u8 *) data_020f1864->mUnk_00;
    t.mUnk_04 = g;
    t.mUnk_01 = 4;
    t.mUnk_08 = func_020621c0(g + 32, &t.mUnk_01);
    t.mUnk_09 = func_020621cc(g + 34, &t.mUnk_00);
    a->mUnk_0004[k].mUnk_00 = b;
    a->mUnk_0004[k].mUnk_08 = 20;
    a->mUnk_0004[k].mUnk_04 = func_020b20e8(c);
    t.mUnk_04[34] = t.mUnk_09;
    t.mUnk_04[32] = t.mUnk_08;
    return (u8 *) a->mUnk_0004[k].mUnk_04;
}

void func_02062064(Unk020519ccC *a) {
    s32 i;
    s32 j;

    for (i = 0; i < a->mUnk_0000; i++) {
        if (a->mUnk_0004[i].mUnk_08 > 0) {
            a->mUnk_0004[i].mUnk_08--;
        }
    }
    for (j = 0; j < a->mUnk_0000; j++) {
        if (a->mUnk_0004[j].mUnk_08 == 0) {
            func_020b20b0(a->mUnk_0004[j].mUnk_04);
            while (j < a->mUnk_0000 - 1) {
                a->mUnk_0004[j].mUnk_00 = a->mUnk_0004[j + 1].mUnk_00;
                a->mUnk_0004[j].mUnk_04 = a->mUnk_0004[j + 1].mUnk_04;
                a->mUnk_0004[j].mUnk_08 = a->mUnk_0004[j + 1].mUnk_08;
                j++;
            }
            a->mUnk_0000--;
            return;
        }
    }
}

void func_02061f70(Unk020519ccC *a, Unk020b63a0 *b, const char *c, s32 d) {
    FSFile f;
    Unk020b4f84 u;
    u8 *p;
    u8 *q;
    u32 r;
    u32 s;
    u32 n;
    u8 *t;
    u8 *w;

    func_020cbe2c(&f);
    func_020b45b8(&f, c);
    n = func_020b4554(&f);
    p = func_020620d0(a, (u8 *) c, n);
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, n);
    n = func_020b4554(&f);
    func_020b5124(&u);
    func_020b5148(&u, p, n);
    q = func_020b4fb0(&u, "texel");
    t = func_020b4fb0(&u, "palette");
    r = *(u32 *) func_020b4fb0(&u, "texsize");
    s = *(u32 *) func_020b4fb0(&u, "pltsize");
    if ((r & 3) != 0) {
        r += 4 - (r & 3);
    }
    if ((s & 3) != 0) {
        s += 4 - (s & 3);
    }
    func_020b62ac((Unk020b62ac *) b, r, s);
    func_020b5fcc((Unk020b60f8 *) b, d, (s32) q, r, 0, 0);
    func_020b5f7c((Unk020b60f8 *) b, (s32) t, s);
    if (func_02061f70_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

Unk0205f2c4B *func_02061f08(Unk0205f2c4B *a, Map *b) {
    s32 i;

    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_24 = 7;
    a->mUnk_28 = 7;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = (Unk0200298c *) func_020b20e8(0x48);
    for (i = 0; (u32) i < 6; i++) {
        a->mUnk_20[i].mUnk_00 = func_020b2bd4((Unk020b2bfc *) &a->mUnk_24, 100);
        a->mUnk_20[i].mUnk_04 = func_020b2bd4((Unk020b2bfc *) &a->mUnk_24, 8);
        a->mUnk_20[i].mUnk_08 = 0;
    }
    return a;
}

Unk0205f2c4B *func_02061ef0(Unk0205f2c4B *a) {
    if (a->mUnk_20 != 0) {
        func_020b20b0(a->mUnk_20);
    }
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_02061eec(Unk0205f2c4B *a) {}

void func_02061e9c(Unk0205f2c4B *a) {
    s32 i;

    if (a->mUnk_14 != 0 && a->mUnk_10 != 0 && a->mUnk_20 != 0) {
        for (i = 0; (u32) i < 6; i++) {
            a->mUnk_20[i].mUnk_00++;
            if ((a->mUnk_20[i].mUnk_00 & 15) == 0) {
                a->mUnk_20[i].mUnk_04 = func_020b2bd4((Unk020b2bfc *) &a->mUnk_24, 8);
            }
        }
    }
}

void func_02061c34(Unk0205f2c4B *a) {
    s32 i;
    s32 k;
    s32 v1;
    s32 v2;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 e;
    s32 m;
    u32 t1;
    u32 t2;
    u32 c;
    u32 d;
    u32 h;
    u32 l;
    Unk020e7c0c *r;

    if (a->mUnk_14 == 0) {
        return;
    }
    if (a->mUnk_10 == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, "wipe/komorebi.dat", 1);
        a->mUnk_10 = 1;
    }
    k = a->mUnk_14;
    for (i = 0; (u32) i < 6; i++) {
        r = &data_020e7c0c[i];
        if (k > r->mUnk_0c) {
            a->mUnk_20[i].mUnk_08 = r->mUnk_06 << 12;
        } else if (k < r->mUnk_08) {
            a->mUnk_20[i].mUnk_08 = 0;
        } else {
            m = func_020c1734(k - r->mUnk_08, r->mUnk_0c - r->mUnk_08);
            a->mUnk_20[i].mUnk_08 = m * r->mUnk_06;
        }
    }
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    t1 = func_020b63b8(&a->mUnk_04);
    t2 = func_020b63a0(&a->mUnk_04);
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x45210000;
    reg_G3_TEXPLTT_BASE = t2 >> 4;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    v1 = a->mUnk_18;
    v2 = a->mUnk_1c;
    for (i = 0; (u32) i < 6; i++) {
        m = a->mUnk_20[i].mUnk_08 >> 12;
        if (m > 0) {
            reg_G3_POLYGON_ATTR = (m << 16) | 0x010000c0;
            reg_G3_BEGIN_VTXS = 1;
            r = &data_020e7c0c[i];
            x = (v1 + r->mUnk_00) << 21 >> 16;
            y = (v2 + r->mUnk_02) << 21 >> 16;
            w = r->mUnk_04;
            z = (s16) (x + (w << 5));
            e = a->mUnk_20[i].mUnk_04 << 12;
            c = (u16) (e << 8 >> 16);
            reg_G3_TEXCOORD = c | 0x02000000;
            h = (u16) y << 16;
            reg_G3_VTX_16 = (u16) x | h;
            reg_G3_VTX_16 = 0;
            c |= 0xfe000000;
            reg_G3_TEXCOORD = c;
            d = (u16) (s16) (y + 0x2000) << 16;
            reg_G3_VTX_XY = (u16) (s16) (x + 0x1ac0) | d;
            l = (u16) (e + (w << 13) << 8 >> 16);
            reg_G3_TEXCOORD = l | 0xfe000000;
            reg_G3_VTX_XY = (u16) (s16) (z + 0x1ac0) | d;
            reg_G3_TEXCOORD = l | 0x02000000;
            reg_G3_VTX_XY = (u16) z | h;
            reg_G3_END_VTXS = 0;
        }
    }
    reg_G3_MTX_POP = 1;
}

Unk0205f2c4D *func_02061be8(Unk0205f2c4D *a, Map *b, s32 c, s32 d, s32 e) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    func_020b6494((Unk020b6494 *) &a->mUnk_10);
    a->mUnk_1d = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_30 = 0;
    a->mUnk_1c = 0;
    a->mUnk_34 = c;
    if (d == -1) {
        a->mUnk_20 = 25;
    } else {
        a->mUnk_20 = d;
    }
    if (e == -1) {
        a->mUnk_24 = 30;
    } else {
        a->mUnk_24 = e;
    }
    return a;
}

Unk0205f2c4E *func_02061b9c(Unk0205f2c4E *a, Map *b, s32 c, s32 d, s32 e) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    func_020b6494((Unk020b6494 *) &a->mUnk_10);
    a->mUnk_1d = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_30 = 0;
    a->mUnk_1c = 0;
    a->mUnk_34 = c;
    if (d == -1) {
        a->mUnk_20 = 25;
    } else {
        a->mUnk_20 = d;
    }
    if (e == -1) {
        a->mUnk_24 = 30;
    } else {
        a->mUnk_24 = e;
    }
    return a;
}

Unk0205f2c4E *func_02061b88(Unk0205f2c4E *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_10);
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4D *func_02061b74(Unk0205f2c4D *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_10);
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_02061b0c(Unk0205f2c4D *a) {
    if (a->mUnk_1d != 0) {
        a->mUnk_2c += 0x13b;
        if (a->mUnk_2c > 0x80000) {
            a->mUnk_2c -= 0x80000;
        } else if (a->mUnk_2c < -0x80000) {
            a->mUnk_2c += 0x80000;
        }
        a->mUnk_30 += 0x13b;
        if (a->mUnk_30 > 0x80000) {
            a->mUnk_30 -= 0x80000;
        } else if (a->mUnk_30 < -0x80000) {
            a->mUnk_30 += 0x80000;
        }
    }
}

void func_02061b08(Unk0205f2c4D *a) {}

void func_02061718(Unk0205f2c4D *a) {
    u8 *h;
    s32 k;
    s32 m;
    s32 d;
    s32 c1;
    s32 x;
    s32 y;
    s32 v1;
    s32 v2;
    u32 t1;
    u32 t2;
    u32 t3;
    u32 p;
    u32 q;
    u32 r;
    u32 u;
    u32 s;
    u32 e;
    u32 f;
    u32 g;
    u32 n;
    u32 b;

    if (a->mUnk_1d == 0 || a->mUnk_28 <= 0) {
        return;
    }
    if (a->mUnk_1c == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_10, data_020e7c7c, 6);
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7ce0, 6);
        a->mUnk_1c = 1;
    }
    h = data_020f44bc->mUnk_6f18;
    if (h == 0) {
        return;
    }
    Vec3 v = func_02053e88(h);
    Vec3 w = func_02053dd0(h, (Unk02003260C *) a->mUnk_00);
    m = a->mUnk_28;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = a->mUnk_34;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    k = 0;
    if (m > 0x800) {
        k = a->mUnk_20;
    } else if (m >= 0) {
        c1 = func_020c1734(m, 0x800);
        d = a->mUnk_20;
        k = (s32) (((s64) d * c1 + 0x800) >> 12);
        if (k > d) {
            k = d;
        } else if (k < 0) {
            k = 0;
        }
    }
    if (k > 0) {
        t1 = func_020b63b8(&a->mUnk_04);
        t2 = func_020b63a0(&a->mUnk_04);
        reg_G3_POLYGON_ATTR = (k << 16) | 0x020000c0;
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a430000;
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        x = ((w.x >> 9) % 128 << 12) + a->mUnk_2c;
        y = ((w.z >> 9) % 128 << 12) + a->mUnk_30;
        reg_G3_BEGIN_VTXS = 1;
        q = (u16) (y << 8 >> 16) << 16;
        p = (u16) (x << 8 >> 16);
        reg_G3_TEXCOORD = p | q;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        r = (u16) ((x + 0x100000) << 8 >> 16);
        reg_G3_TEXCOORD = r | q;
        reg_G3_VTX_XY = 0x10001000;
        u = (u16) ((y + 0x100000) << 8 >> 16) << 16;
        reg_G3_TEXCOORD = r | u;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = p | u;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
    k = a->mUnk_24;
    if (k > 0) {
        if (m > 0x1000) {
        } else if (m < 0) {
            k = 0;
        } else {
            c1 = func_020c1734(m, 0x1000);
            d = a->mUnk_24;
            k = (s32) (((s64) d * c1 + 0x800) >> 12);
            if (k > d) {
                k = d;
            } else if (k < 0) {
                k = 0;
            }
        }
        if (k > 0) {
            t1 = func_020b63b8(&a->mUnk_10);
            t2 = func_020b63a0(&a->mUnk_10);
            reg_G3_POLYGON_ATTR = (k << 16) | 0x010000c0;
            reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a400000;
            reg_G3_TEXPLTT_BASE = t2 >> 4;
            v1 = -((w.x - v.x) >> 9) << 5;
            v2 = ((w.z - v.z) >> 9) << 5;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_TEXCOORD = 0xf800f800;
            q = (u16) (s16) (v2 + 0x2000) << 16;
            s = (u16) (s16) (v1 - 0x2000);
            reg_G3_VTX_16 = s | q;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0xf8000800;
            u = (u16) (s16) v1;
            e = u | q;
            reg_G3_VTX_XY = e;
            reg_G3_TEXCOORD = 0x08000800;
            f = (u16) (s16) v2 << 16;
            reg_G3_VTX_XY = u | f;
            reg_G3_TEXCOORD = 0x0800f800;
            g = s | f;
            reg_G3_VTX_XY = g;
            reg_G3_TEXCOORD = 0xf8000800;
            reg_G3_VTX_16 = e;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0xf800f800;
            n = (u16) (s16) (v1 + 0x2000);
            reg_G3_VTX_XY = n | q;
            reg_G3_TEXCOORD = 0x0800f800;
            b = n | f;
            reg_G3_VTX_XY = b;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_XY = u | f;
            reg_G3_TEXCOORD = 0x0800f800;
            reg_G3_VTX_16 = g;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_XY = u | f;
            reg_G3_TEXCOORD = 0xf8000800;
            t3 = (u16) (s16) (v2 - 0x2000) << 16;
            reg_G3_VTX_XY = u | t3;
            reg_G3_TEXCOORD = 0xf800f800;
            reg_G3_VTX_XY = s | t3;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_16 = u | f;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x0800f800;
            reg_G3_VTX_XY = b;
            reg_G3_TEXCOORD = 0xf800f800;
            reg_G3_VTX_XY = n | t3;
            reg_G3_TEXCOORD = 0xf8000800;
            reg_G3_VTX_XY = u | t3;
            reg_G3_END_VTXS = 0;
        }
    }
}

Unk0205f2c4D *func_02061700(Unk0205f2c4D *a, Map *b) {
    func_02061be8(a, b, 0, 12, 0);
    return a;
}

Unk0205f2c4C *func_020616e4(Unk0205f2c4C *a, Map *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_14 = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_10 = 0;
    return a;
}

Unk0205f2c4C *func_020616d4(Unk0205f2c4C *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_020616b0(Unk0205f2c4C *a, s32 b) {
    if (b == 0) {
        a->mUnk_20 = 0x1000;
        a->mUnk_14 = a->mUnk_20;
        return;
    }
    a->mUnk_1c = a->mUnk_14;
    a->mUnk_20 = 0x1000;
    a->mUnk_18 = 0;
    a->mUnk_1a = b;
}

void func_02061694(Unk0205f2c4C *a, s32 b) {
    if (b == 0) {
        a->mUnk_20 = 0;
        a->mUnk_14 = a->mUnk_20;
        return;
    }
    a->mUnk_1c = a->mUnk_14;
    a->mUnk_20 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1a = b;
}

void func_02061604(Unk0205f2c4C *a) {
    s32 s;
    s32 q;
    s64 m;

    if (a->mUnk_14 != a->mUnk_20) {
        a->mUnk_18++;
        if (a->mUnk_18 >= a->mUnk_1a) {
            a->mUnk_14 = a->mUnk_20;
        } else {
            s = a->mUnk_1c;
            q = (a->mUnk_18 << 12) / a->mUnk_1a;
            m = a->mUnk_20 - s;
            a->mUnk_14 = s + (s32) ((m * q + 0x800) >> 12);
            if (a->mUnk_14 > 0x1000) {
                a->mUnk_14 = 0x1000;
            } else if (a->mUnk_14 < 0) {
                a->mUnk_14 = 0;
            }
        }
    }
    if (a->mUnk_14 > 0 && a->mUnk_10 == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7ce0, 6);
        a->mUnk_10 = 1;
    }
}

void func_0206159c(Unk0205f2c4C *a) {
    if (a->mUnk_14 > 0) {
        a->mUnk_24 += 0x13b;
        if (a->mUnk_24 > 0x80000) {
            a->mUnk_24 -= 0x80000;
        } else if (a->mUnk_24 < -0x80000) {
            a->mUnk_24 += 0x80000;
        }
        a->mUnk_28 += 0x13b;
        if (a->mUnk_28 > 0x80000) {
            a->mUnk_28 -= 0x80000;
        } else if (a->mUnk_28 < -0x80000) {
            a->mUnk_28 += 0x80000;
        }
    }
}

void func_020613cc(Map *a, Unk020b63a0 *b, u32 c, s32 d, s32 e, s32 f, s32 g) {
    u32 t1;
    u32 t2;
    s32 k;
    s32 x;
    s32 y;
    u32 p;
    u32 q;
    u32 r;
    u32 u;
    u8 *h;

    if (d > 0) {
        h = data_020f44bc->mUnk_6f18;
        if (h != 0) {
            Vec3 v = func_02053dd0(h, (Unk02003260C *) a);
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = c;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            k = 0;
            if (d > 0x1000) {
                k = e;
            } else if (d >= 0) {
                k = (s32) (((s64) e * d + 0x800) >> 12);
                if (k > e) {
                    k = e;
                } else if (k < 0) {
                    k = 0;
                }
            }
            if (k > 0) {
                t1 = func_020b63b8(b);
                t2 = func_020b63a0(b);
                reg_G3_POLYGON_ATTR = (k << 16) | 0x010000c0;
                reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a430000;
                reg_G3_TEXPLTT_BASE = t2 >> 4;
                x = ((v.x >> 9) % 128 << 12) + f;
                y = ((v.z >> 9) % 128 << 12) + g;
                reg_G3_BEGIN_VTXS = 1;
                q = (u16) (y << 8 >> 16) << 16;
                p = (u16) (x << 8 >> 16);
                reg_G3_TEXCOORD = p | q;
                reg_G3_VTX_16 = 0x1000f000;
                reg_G3_VTX_16 = 0;
                r = (u16) ((x + 0x100000) << 8 >> 16);
                reg_G3_TEXCOORD = r | q;
                reg_G3_VTX_XY = 0x10001000;
                u = (u16) ((y + 0x100000) << 8 >> 16) << 16;
                reg_G3_TEXCOORD = r | u;
                reg_G3_VTX_XY = 0xf0001000;
                reg_G3_TEXCOORD = p | u;
                reg_G3_VTX_XY = 0xf000f000;
                reg_G3_END_VTXS = 0;
            }
        }
    }
}

void func_020613a0(Unk0205f2c4C *a) {
    if (a->mUnk_14 > 0) {
        func_020613cc(a->mUnk_00, &a->mUnk_04, 0x7fff, a->mUnk_14, 25, a->mUnk_24, a->mUnk_28);
    }
}

Unk02061324B *func_0206137c(Unk02061324B *a, Map *b) {
    a->mUnk_00 = b;
    func_020b6494(&a->mUnk_04);
    a->mUnk_14 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_18 = 0;
    a->mUnk_1a = 0;
    a->mUnk_10 = 0;
    a->mUnk_11 = 0;
    return a;
}

Unk02061324B *func_0206136c(Unk02061324B *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_02061344(Unk02061324 *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0x1000;
        a->mUnk_14 = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_14;
        a->mUnk_24 = 0x1000;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
    a->mUnk_11 = 0;
}

void func_02061324(Unk02061324 *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0;
        a->mUnk_14 = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_14;
        a->mUnk_24 = 0;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
    a->mUnk_11 = 0;
}

struct Unk0205ff3cA {
    s32 x;
    s32 y;
};

static inline void func_0205ff3c_inline(s16 s, s16 t) {
    reg_G3_TEXCOORD = (u16) s | (u16) t << 16;
}
static inline void func_0205ff3c_inline2(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | (u16) y << 16;
}
static inline void func_0205ff3c_inline3(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | (u16) y << 16;
    reg_G3_VTX_16 = z;
}
void func_02061278(Unk02061324B *a) {
    s32 s;

    if (a->mUnk_14 != a->mUnk_24) {
        a->mUnk_1c++;
        if (a->mUnk_1c >= a->mUnk_1e) {
            a->mUnk_14 = a->mUnk_24;
        } else {
            s = a->mUnk_20;
            a->mUnk_14 = s + (s32) (((s64) (a->mUnk_24 - s) * ((a->mUnk_1c << 12) / a->mUnk_1e) + 0x800) >> 12);
            if (a->mUnk_14 > 0x1000) {
                a->mUnk_14 = 0x1000;
            } else if (a->mUnk_14 < 0) {
                a->mUnk_14 = 0;
            }
        }
    }
    if (a->mUnk_14 > 0) {
        if (a->mUnk_10 == 0) {
            func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7ce0, 6);
            a->mUnk_10 = 1;
        }
        if (a->mUnk_11 != 0) {
            a->mUnk_30 = a->mUnk_30 + 150;
            if (a->mUnk_30 > 0x4000) {
                a->mUnk_30 = 0x4000;
            }
        }
    }
}

void func_0206118c(Unk02061324B *a) {
    Unk0206118cA t;
    s32 c;
    s32 e;
    s32 f;

    if (a->mUnk_14 != a->mUnk_24) {
        t = (Unk0206118cA) data_020e7b80;
        t = (Unk0206118cA) (s32) (a->mUnk_18 + (s32) t);
        if ((s32) t > 0xffff) {
            a->mUnk_18 = 0;
        } else {
            a->mUnk_18 = (s32) t;
        }
        a->mUnk_1a = 0;
    }
    if (a->mUnk_1a != 0) {
        if (a->mUnk_14 == 0x1000) {
            a->mUnk_1a--;
        }
    } else {
        t = (Unk0206118cA) data_020e7b80;
        t = (Unk0206118cA) (s32) (a->mUnk_18 + (s32) t);
        if ((s32) t > 0xffff) {
            a->mUnk_18 = 0;
            a->mUnk_1a = data_020e7b70;
        } else {
            a->mUnk_18 = (s32) t;
        }
    }
    if (a->mUnk_14 > 0) {
        c = 0x13b;
        e = c;
        if (a->mUnk_11 != 0) {
            f = a->mUnk_30;
            c = c + f;
            if (c > 0x4000) {
                c = 0x4000;
            }
            e = e + f;
            if (e > 0x4000) {
                e = 0x4000;
            }
        }
        a->mUnk_28 = a->mUnk_28 + c;
        if (a->mUnk_28 > 0x80000) {
            a->mUnk_28 = a->mUnk_28 - 0x80000;
        } else if (a->mUnk_28 < -0x80000) {
            a->mUnk_28 = a->mUnk_28 + 0x80000;
        }
        a->mUnk_2c = a->mUnk_2c + e;
        if (a->mUnk_2c > 0x80000) {
            a->mUnk_2c = a->mUnk_2c - 0x80000;
        } else if (a->mUnk_2c < -0x80000) {
            a->mUnk_2c = a->mUnk_2c + 0x80000;
        }
    }
}

void func_02061058(Unk02061324B *a) {
    s32 p;
    s32 c;
    s32 e;
    s32 r;

    if (a->mUnk_10 != 0 && a->mUnk_14 > 0) {
        p = (0x1000 - data_020df688[((a->mUnk_18 >> 4) << 1) + 1]) >> 1;
        c = data_020e7b74;
        if (p > 0) {
            c = c - ((p * (c - data_020e7b6c)) >> 12);
        }
        func_020613cc(a->mUnk_00, &a->mUnk_04, 0x7fff, a->mUnk_14, c, a->mUnk_28, a->mUnk_2c);
        e = data_020e7b78;
        if (p > 0) {
            e = e - ((p * (e - data_020e7b7c)) >> 12);
        }
        if (a->mUnk_14 > 0x1000) {
            r = e;
        } else if (a->mUnk_14 < 0) {
            r = 0;
        } else {
            r = (s32) (((s64) e * a->mUnk_14 + 0x800) >> 12);
            if (r > e) {
                r = e;
            } else if (r < 0) {
                r = 0;
            }
        }
        if (r > 0) {
            reg_G3_COLOR = 0x7fff;
            reg_G3_POLYGON_ATTR = (r << 16) | 0x020000c0;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0x1000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0xf000f000;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherSmoke::MapWeatherSmoke(Map *a) {
    func_020b6494((Unk020b6494 *) &mUnk_04);
    mUnk_34 = a;
    mUnk_1c = 0;
    mUnk_24 = 0;
    mUnk_28 = 0x1000;
    mUnk_2c = 0;
    mUnk_30 = 0;
    mUnk_12 = 0;
    mUnk_14 = 0;
    mUnk_10 = 0;
    mUnk_3a = 0x7fff;
    mUnk_3c = 0x13b;
    mUnk_40 = 0x13b;
    mUnk_44 = 30;
    mUnk_45 = 30;
    mUnk_46 = 30;
    mUnk_47 = 15;
    mUnk_48 = 25;
    mUnk_49 = 20;
    mUnk_38 = 0;
    mUnk_39 = 1;
}

MapWeatherSmoke::~MapWeatherSmoke() {
    func_020b6480((Unk02007558 *) &mUnk_04);
}

void MapWeatherSmoke::vfunc_5(s32 b) {
    if (b == 0) {
        mUnk_24 = 0x1000;
        mUnk_1c = mUnk_24;
    } else {
        mUnk_20 = mUnk_1c;
        mUnk_24 = 0x1000;
        mUnk_16 = 0;
        mUnk_18 = b;
    }
}

void MapWeatherSmoke::vfunc_6(s32 b) {
    if (b == 0) {
        mUnk_24 = 0;
        mUnk_1c = mUnk_24;
    } else {
        mUnk_20 = mUnk_1c;
        mUnk_24 = 0;
        mUnk_16 = 0;
        mUnk_18 = b;
    }
}

void MapWeatherSmoke::vfunc_2() {
    s32 s;

    if (mUnk_1c != mUnk_24) {
        mUnk_16++;
        if (mUnk_16 >= mUnk_18) {
            mUnk_1c = mUnk_24;
        } else {
            s = mUnk_20;
            mUnk_1c = s + (s32) (((s64) (mUnk_24 - s) * ((mUnk_16 << 12) / mUnk_18) + 0x800) >> 12);
            if (mUnk_1c > 0x1000) {
                mUnk_1c = 0x1000;
            } else if (mUnk_1c < 0) {
                mUnk_1c = 0;
            }
        }
    }
    if (mUnk_1c > 0 && mUnk_10 == 0) {
        func_02061f70(&mUnk_34->mUnk_0374, &mUnk_04, data_020e7ce0, 6);
        mUnk_10 = 1;
    }
}

void MapWeatherSmoke::vfunc_3() {
    Unk02060df4A t;

    if (mUnk_1c != mUnk_24) {
        t = (Unk02060df4A) data_020e7b80;
        t = (Unk02060df4A) (s32) (mUnk_12 + (s32) t);
        if ((s32) t > 0xffff) {
            mUnk_12 = 0;
        } else {
            mUnk_12 = (s32) t;
        }
        mUnk_14 = 0;
    }
    if (mUnk_14 != 0) {
        if (mUnk_1c == 0x1000) {
            mUnk_14--;
        }
    } else {
        t = (Unk02060df4A) data_020e7b80;
        t = (Unk02060df4A) (s32) (mUnk_12 + (s32) t);
        if ((s32) t > 0xffff) {
            mUnk_12 = 0;
            mUnk_14 = data_020e7b70;
        } else {
            mUnk_12 = (s32) t;
        }
    }
    if (mUnk_1c > 0) {
        mUnk_2c = mUnk_2c + mUnk_3c;
        if (mUnk_2c > 0x80000) {
            mUnk_2c = mUnk_2c - 0x80000;
        } else if (mUnk_2c < -0x80000) {
            mUnk_2c = mUnk_2c + 0x80000;
        }
        mUnk_30 = mUnk_30 + mUnk_40;
        if (mUnk_30 > 0x80000) {
            mUnk_30 = mUnk_30 - 0x80000;
        } else if (mUnk_30 < -0x80000) {
            mUnk_30 = mUnk_30 + 0x80000;
        }
    }
}

void MapWeatherSmoke::vfunc_4() {
    s32 p;
    s32 c;
    s32 e;
    s32 m;
    s32 h;

    if (mUnk_10 == 0) {
        return;
    }
    if (mUnk_1c <= 0) {
        return;
    }
    h = data_020df688[((mUnk_12 >> 4) << 1) + 1];
    p = (0x1000 - h) >> 1;
    if (mUnk_38 != 0) {
        if (p > 0) {
            c = mUnk_45 - ((p * (mUnk_45 - mUnk_44)) >> 12);
        } else {
            c = mUnk_45;
        }
    } else {
        c = mUnk_46;
    }
    if (mUnk_28 < 0x1000) {
        c = (c * mUnk_28) >> 12;
    }
    func_020613cc(mUnk_34, &mUnk_04, mUnk_3a, mUnk_1c, c, mUnk_2c, mUnk_30);
    if (mUnk_39 != 0) {
        if (mUnk_38 != 0) {
            if (p > 0) {
                e = mUnk_48 - ((p * (mUnk_48 - mUnk_47)) >> 12);
            } else {
                e = mUnk_48;
            }
        } else {
            e = mUnk_49;
        }
        if (mUnk_1c > 0x1000) {
            m = e;
        } else if (mUnk_1c < 0) {
            m = 0;
        } else {
            m = (s32) (((s64) e * mUnk_1c + 0x800) >> 12);
            if (m > e) {
                m = e;
            } else if (m < 0) {
                m = 0;
            }
        }
        if (mUnk_28 < 0x1000) {
            m = (m * mUnk_28) >> 12;
        }
        if (m > 0) {
            reg_G3_COLOR = mUnk_3a;
            reg_G3_POLYGON_ATTR = (m << 16) | 0x020000c0;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0x1000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0xf000f000;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherSmokeWhite::MapWeatherSmokeWhite(Map *a, s32 b) : MapWeatherSmoke(a) {
    mUnk_3a = b;
    mUnk_4b = 0;
    mUnk_4a = 0;
    mUnk_4c = 0;
}

MapWeatherSmokeWhite::~MapWeatherSmokeWhite() {}

void MapWeatherSmokeWhite::vfunc_2() {
    Vec3 w;
    u8 *g;
    s32 t;
    s32 m;
    s32 d;

    if (mUnk_4a != 0) {
        g = data_020f44bc->mUnk_6f18;
        if (g != 0) {
            const Vec3 &r = func_02053dd0(g, (Unk02003260C *) mUnk_34);
            w = r;
            func_02060b3c_inline(this, &w);
            m = VEC_Mag(&w);
            if (m < 0x10000) {
                t = 0x1000;
            } else if (m > 0x20000) {
                t = 0;
            } else {
                t = 0x1000 - func_020c1734(m - 0x10000, 0x10000);
            }
        } else {
            t = 0x1000;
        }
        d = t - mUnk_28;
        if (d > 68) {
            t = mUnk_28 + 68;
        } else if (d < -68) {
            t = mUnk_28 - 68;
        }
        mUnk_28 = t;
    } else {
        mUnk_28 = 0x1000;
    }
    if (mUnk_4b != 0) {
        if (mUnk_1c == 0x1000) {
            if (mUnk_4c > 0) {
                mUnk_4c--;
                if (mUnk_4c == 0) {
                    vfunc_6(0x2d0);
                }
            }
        }
    }
    MapWeatherSmoke::vfunc_2();
}

Unk0205f2c4F *func_02060a94(Unk0205f2c4F *a, Map *b) {
    s32 i;
    Unk0205f2c4F *z;

    a->mUnk_00 = b;
    a->mUnk_24 = 7;
    a->mUnk_28 = 7;
    func_020b6494((Unk020b6494 *) &a->mUnk_a4);
    func_020b6494((Unk020b6494 *) &a->mUnk_b0);
    a->mUnk_08 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_1e = 0;
    a->mUnk_20 = 30;
    a->mUnk_04 = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = data_020df688[0];
    a->mUnk_14 = data_020df688[1];
    for (i = 0; i < 10; i++) {
        Unk02060a94A k = (Unk02060a94A) (i * 12);
        s16 h = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0x1680);
        z = (Unk0205f2c4F *) ((u8 *) a + (s32) k);
        z->mUnk_2c[0].mUnk_00 = h;
        z->mUnk_2c[0].mUnk_02 = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0xc00);
        z->mUnk_2c[0].mUnk_04 = func_020b2bd4((Unk020b2bfc *) &a->mUnk_24, 0x78) << 12;
        if (i < 3) {
            z->mUnk_2c[0].mUnk_08 = 0x1000;
        } else if (i < 6) {
            z->mUnk_2c[0].mUnk_08 = 0xaaa;
        } else {
            z->mUnk_2c[0].mUnk_08 = 0x800;
        }
    }
    return a;
}

Unk0205f2c4F *func_02060a7c(Unk0205f2c4F *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_b0);
    func_020b6480((Unk02007558 *) &a->mUnk_a4);
    return a;
}

void func_02060a60(Unk0205f2c4F *a, s32 b) {
    if (a->mUnk_08 != 2) {
        a->mUnk_08 = (b > 0) ? 1 : 2;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
}

void func_02060a44(Unk0205f2c4F *a, s32 b) {
    if (a->mUnk_08 != 0) {
        a->mUnk_08 = (b > 0) ? 3 : 0;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
}

void func_020609d0(Unk0205f2c4F *a) {
    if (a->mUnk_1c < a->mUnk_1e) {
        a->mUnk_1c++;
        if (a->mUnk_1c == a->mUnk_1e) {
            if (a->mUnk_08 == 1) {
                a->mUnk_08 = 2;
            } else {
                a->mUnk_08 = 0;
            }
            a->mUnk_1e = 0;
            a->mUnk_1c = a->mUnk_1e;
        }
    }
    if (a->mUnk_08 != 0 && a->mUnk_04 == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_a4, "wipe/kaze4.dat", 6);
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_b0, "wipe/kaze_bg.dat", 6);
        a->mUnk_04 = 1;
    }
}

static inline void func_02060b3c_inline(MapWeatherSmokeWhite *a, Vec3 *w) {
    Vec3 u;
    u = a->mUnk_50;
    func_020b141c(w, &u);
}

void func_02060960(Unk0205f2c4F *a) {
    s32 i;

    if (a->mUnk_08 != 0) {
        for (i = 0; i < 10; i++) {
            a->mUnk_2c[i].mUnk_04 = a->mUnk_2c[i].mUnk_04 + a->mUnk_2c[i].mUnk_08;
            if (a->mUnk_2c[i].mUnk_04 >> 12 > 120) {
                a->mUnk_2c[i].mUnk_00 = -0xe80;
                a->mUnk_2c[i].mUnk_02 = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0xc00);
                a->mUnk_2c[i].mUnk_04 = 0;
            }
        }
        a->mUnk_18 = a->mUnk_18 + 0x3000;
        if (a->mUnk_18 > 0x80000) {
            a->mUnk_18 = a->mUnk_18 - 0x80000;
        }
    }
}

void func_020605fc(Unk0205f2c4F *a) {
    s32 k;
    s32 d;
    s32 m;
    s32 i;
    s32 t;
    u8 *g;
    Vec3 v;
    Vec3 w;
    u32 t1;
    u32 t2;
    s32 p;
    s32 q;
    u32 v1;
    u32 v2;
    u32 p2;
    u32 v3;
    u32 c;
    u32 e;

    if (a->mUnk_04 == 0) {
        return;
    }
    if (a->mUnk_08 == 0) {
        return;
    }
    if (a->mUnk_08 == 2) {
        k = 0x1000;
    } else if (a->mUnk_08 == 1) {
        if (a->mUnk_1c == a->mUnk_1e) {
            k = 0x1000;
        } else {
            k = (a->mUnk_1c << 12) / a->mUnk_1e;
        }
    } else if (a->mUnk_08 == 3) {
        if (a->mUnk_1c == a->mUnk_1e) {
            k = 0;
        } else {
            k = 0x1000 - (a->mUnk_1c << 12) / a->mUnk_1e;
        }
    } else {
        k = 0;
    }
    if (a->mUnk_20 < 1) {
        k = 0;
    } else if (a->mUnk_20 < 31) {
        d = (a->mUnk_20 << 12) / 30;
        k = (s32) (((s64) k * d + 0x800) >> 12);
        if (k > 0x1000) {
            k = 0x1000;
        } else if (k < 0) {
            k = 0;
        }
    }
    if (k <= 0) {
        return;
    }
    g = data_020f44bc->mUnk_6f18;
    if (g == 0) {
        return;
    }
    v = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    G3_RotZ(-a->mUnk_10, a->mUnk_14);
    if (k == 0) {
        m = 0;
    } else if (k == 0x1000) {
        m = 30;
    } else {
        m = (s32) (((s64) k * 30 + 0x800) >> 12);
        if (m > 30) {
            m = 30;
        } else if (m < 0) {
            m = 0;
        }
    }
    if (m > 0) {
        reg_G3_POLYGON_ATTR = (m << 16) | 0x01000080;
        t1 = func_020b63b8(&a->mUnk_a4);
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x59330000;
        t2 = func_020b63a0(&a->mUnk_a4);
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        reg_G3_BEGIN_VTXS = 1;
        for (i = 0; i < 10; i++) {
            Unk0205f2c4F *y = (Unk0205f2c4F *) ((u8 *) a + i * 12);
            p = (s16) (y->mUnk_2c[0].mUnk_00 - 0x3c00 + ((y->mUnk_2c[0].mUnk_04 >> 12) << 8));
            q = y->mUnk_2c[0].mUnk_02;
            reg_G3_TEXCOORD = 0x01000000;
            v2 = (u16) q << 16;
            v1 = (u16) p;
            reg_G3_VTX_16 = v1 | v2;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x01000400;
            p2 = (u16) (s16) (p + 0x800);
            reg_G3_VTX_XY = p2 | v2;
            reg_G3_TEXCOORD = 0x400;
            v3 = (u16) (s16) (q + 0x200) << 16;
            reg_G3_VTX_XY = p2 | v3;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = v1 | v3;
        }
        reg_G3_END_VTXS = 0;
    }
    if (k == 0) {
        k = 0;
    } else if (k == 0x1000) {
        k = 16;
    } else {
        k = (s32) (((s64) k * 16 + 0x800) >> 12);
        if (k > 16) {
            k = 16;
        } else if (k < 0) {
            k = 0;
        }
    }
    if (k <= 0) {
        return;
    }
    w = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_POLYGON_ATTR = (k << 16) | 0x02000080;
    t1 = func_020b63b8(&a->mUnk_b0);
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a430000;
    t2 = func_020b63a0(&a->mUnk_b0);
    reg_G3_TEXPLTT_BASE = t2 >> 4;
    t = 0x80000 - a->mUnk_18;
    reg_G3_BEGIN_VTXS = 1;
    c = (u16) (t << 8 >> 16);
    reg_G3_TEXCOORD = c;
    reg_G3_VTX_16 = 0x1800e000;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = c | 0x18000000;
    reg_G3_VTX_XY = 0xe800e000;
    e = (u16) ((t + 0x200000) << 8 >> 16);
    reg_G3_TEXCOORD = e | 0x18000000;
    reg_G3_VTX_XY = 0xe8002000;
    reg_G3_TEXCOORD = e;
    reg_G3_VTX_XY = 0x18002000;
    reg_G3_END_VTXS = 0;
}

Unk0205f2c4G *func_020605b8(Unk0205f2c4G *a, Map *b) {
    a->mUnk_00 = b;
    a->mUnk_28 = 7;
    a->mUnk_2c = 7;
    func_020b6494((Unk020b6494 *) &a->mUnk_30);
    a->mUnk_08 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_22 = 0;
    a->mUnk_24 = 30;
    a->mUnk_04 = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = data_020df688[0];
    a->mUnk_18 = data_020df688[1];
    a->mUnk_0c = 0x1000;
    return a;
}

Unk0205f2c4G *func_020605a8(Unk0205f2c4G *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_30);
    return a;
}

void func_02060548(Unk0205f2c4G *a) {
    if (a->mUnk_20 < a->mUnk_22) {
        a->mUnk_20++;
        if (a->mUnk_20 == a->mUnk_22) {
            if (a->mUnk_08 == 1) {
                a->mUnk_08 = 2;
            } else {
                a->mUnk_08 = 0;
            }
            a->mUnk_22 = 0;
            a->mUnk_20 = a->mUnk_22;
        }
    }
    if (a->mUnk_08 != 0 && a->mUnk_04 == 0) {
        a->mUnk_04 = 1;
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_30, "wipe/sandstorm.dat", 6);
    }
}

void func_02060500(Unk0205f2c4G *a) {
    if (a->mUnk_08 != 0) {
        a->mUnk_1c = a->mUnk_1c + (s32) (((s64) a->mUnk_0c * 0x3000 + 0x800) >> 12);
        if (a->mUnk_1c > 0x80000) {
            a->mUnk_1c = a->mUnk_1c - 0x80000;
        }
    }
}

void func_020602c0(Unk0205f2c4G *a) {
    s32 k;
    s32 d;
    u8 *g;
    Vec3 v;
    Vec3 w;
    u32 t1;
    u32 t2;
    s32 t;
    u32 c;
    u32 e;

    if (a->mUnk_04 == 0) {
        return;
    }
    if (a->mUnk_08 == 0) {
        return;
    }
    if (a->mUnk_08 == 2) {
        k = 0x1000;
    } else if (a->mUnk_08 == 1) {
        if (a->mUnk_20 == a->mUnk_22) {
            k = 0x1000;
        } else {
            k = (a->mUnk_20 << 12) / a->mUnk_22;
        }
    } else if (a->mUnk_08 == 3) {
        if (a->mUnk_20 == a->mUnk_22) {
            k = 0;
        } else {
            k = 0x1000 - (a->mUnk_20 << 12) / a->mUnk_22;
        }
    } else {
        k = 0;
    }
    if (a->mUnk_24 < 1) {
        k = 0;
    } else if (a->mUnk_24 < 31) {
        d = (a->mUnk_24 << 12) / 30;
        k = (s32) (((s64) k * d + 0x800) >> 12);
        if (k > 0x1000) {
            k = 0x1000;
        } else if (k < 0) {
            k = 0;
        }
    }
    if (k <= 0) {
        return;
    }
    g = data_020f44bc->mUnk_6f18;
    if (g == 0) {
        return;
    }
    v = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    G3_RotZ(-a->mUnk_14, a->mUnk_18);
    if (k == 0) {
        k = 0;
    } else if (k == 0x1000) {
        k = 16;
    } else {
        k = (s32) (((s64) k * 16 + 0x800) >> 12);
        if (k > 16) {
            k = 16;
        } else if (k < 0) {
            k = 0;
        }
    }
    if (k <= 0) {
        return;
    }
    w = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_POLYGON_ATTR = (k << 16) | 0x02000080;
    t1 = func_020b63b8(&a->mUnk_30);
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a430000;
    t2 = func_020b63a0(&a->mUnk_30);
    reg_G3_TEXPLTT_BASE = t2 >> 4;
    t = 0x80000 - a->mUnk_1c;
    reg_G3_BEGIN_VTXS = 1;
    c = (u16) (t << 8 >> 16);
    reg_G3_TEXCOORD = c;
    reg_G3_VTX_16 = 0x1800e000;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = c | 0x18000000;
    reg_G3_VTX_XY = 0xe800e000;
    e = (u16) ((t + 0x200000) << 8 >> 16);
    reg_G3_TEXCOORD = e | 0x18000000;
    reg_G3_VTX_XY = 0xe8002000;
    reg_G3_TEXCOORD = e;
    reg_G3_VTX_XY = 0x18002000;
    reg_G3_END_VTXS = 0;
}

Unk0205f778B *func_020602a0(Unk0205f778B *a, Map *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_1c = 0;
    a->mUnk_11 = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0x80;
    a->mUnk_18 = 0x60;
    return a;
}

Unk0205f778B *func_02060290(Unk0205f778B *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_02060260(Unk0205f778B *a) {
    if (a->mUnk_1c != 0) {
        a->mUnk_12++;
        if (a->mUnk_11 == 0) {
            if (a->mUnk_12 == 80) {
                a->mUnk_1c = 0;
            }
        } else if (a->mUnk_12 == 700) {
            a->mUnk_1c = 0;
        }
    }
}

void func_0206025c(Unk0205f778B *a) {}

void func_020601ec(Unk0205f778B *a, s32 b) {
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = b;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
}

void func_0205ff3c(Unk0205f778B *a) {
    s32 k;
    s32 f;
    u32 t1;
    u32 t2;
    s16 x;
    s16 y;
    s16 c;
    u32 n;

    if (a->mUnk_1c == 0) {
        if (a->mUnk_10 != 0) {
            a->mUnk_10 = 0;
            func_020b6468((Unk02007558 *) &a->mUnk_04);
        }
        return;
    }
    n = a->mUnk_12;
    if (n < 30) {
        if (a->mUnk_10 == 0) {
            a->mUnk_10 = 1;
            func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, "wipe/w_circle.dat", 6);
        }
        k = 0x1000 - a->mUnk_12 * 0x88;
        func_020601ec(a, 0x7fff);
        t1 = func_020b63b8(&a->mUnk_04);
        t2 = func_020b63a0(&a->mUnk_04);
        reg_G3_POLYGON_ATTR = 0x021f0080;
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x59200000;
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        Unk0205ff3cA s = *(Unk0205ff3cA *) &a->mUnk_14;
        x = (s.x - 0x80) << 13 >> 8;
        y = -(s.y - 0x60) << 13 >> 8;
        reg_G3_BEGIN_VTXS = 1;
        c = k * 0x300 >> 8;
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline3(x - 0x2d00, x + 0x2d00, 0);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(x - 0x2d00, y);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(x, y);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(x, y + 0x2d00);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline3(x - 0x2d00, y, 0);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(x - 0x2d00, y - 0x2d00);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(x, y - 0x2d00);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(x, y);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline3(x, y + 0x2d00, 0);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(x, y);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(x + 0x2d00, y);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(x + 0x2d00, y + 0x2d00);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline3(x, y, 0);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(x, y - 0x2d00);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(x + 0x2d00, y - 0x2d00);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(x + 0x2d00, y);
        reg_G3_END_VTXS = 0;
        return;
    }
    if (n < 50) {
        k = 31;
        f = 0x7fff;
    } else if (n < 80) {
        k = (0x1000 - ((s32) ((n - 50) << 12) / 30)) * 31 >> 12;
        f = 0x7fff;
    } else if (n < 90) {
        k = (s32) ((n - 80) << 12) / 10 * 8 >> 12;
        f = 0;
    } else if (n < 700) {
        k = -(((s32) ((n - 90) << 12) / 0x262) * 8) >> 12;
        k += 8;
        f = 0;
    }
    if (k > 31) {
        k = 31;
    }
    if (k > 0) {
        func_020601ec(a, f);
        reg_G3_POLYGON_ATTR = (k << 16) | 0x020000c0;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

void func_0205ff30(Unk0205f778B *a) {
    a->mUnk_1c = 1;
    a->mUnk_12 = 0;
}

s32 func_0205ff18(Unk0205f778B *a) {
    if (a->mUnk_1c != 0) {
        if (a->mUnk_12 >= 30 && a->mUnk_12 <= 50) {
            return 1;
        }
    }
    return 0;
}

Unk0205f778D *func_0205fef8(Unk0205f778D *a, Map *b) {
    a->mUnk_00 = b;
    func_020b6494(&a->mUnk_04);
    a->mUnk_10 = 0;
    a->mUnk_11 = 0;
    a->mUnk_14 = 0x40000;
    a->mUnk_18 = 0;
    return a;
}

Unk0205f778D *func_0205fee8(Unk0205f778D *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_0205fed4(Unk0205f778D *a) {
    if (a->mUnk_10 != 0) {
        if (a->mUnk_18 > 0) {
            a->mUnk_18 = a->mUnk_18 - 1;
        }
    }
}

void func_0205fe94(Unk0205f778D *a) {
    s32 t;
    s32 d;

    if (a->mUnk_10 != 0) {
        if (a->mUnk_18 > 0) {
            t = -0x100000;
        } else {
            t = 0x40000;
        }
        d = t - a->mUnk_14;
        if (d > 0x4000) {
            a->mUnk_14 = a->mUnk_14 + 0x4000;
            return;
        }
        if (d < 0x4000) {
            a->mUnk_14 = a->mUnk_14 - 0x4000;
            return;
        }
        a->mUnk_14 = t;
    }
}

void func_0205fc04(Unk0205f778D *a) {
    u8 *g;
    u32 t1;
    u32 t2;
    s32 k;
    s32 x;
    s32 z;
    s16 c;

    if (a->mUnk_10 == 0) {
        return;
    }
    if (a->mUnk_11 == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7c7c, 6);
        a->mUnk_11 = 1;
    }
    g = data_020f44bc->mUnk_6f18;
    if (g == 0) {
        return;
    }
    Vec3 v = func_02053e88(g);
    Vec3 w = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    t1 = func_020b63b8(&a->mUnk_04);
    t2 = func_020b63a0(&a->mUnk_04);
    reg_G3_POLYGON_ATTR = 0x011e00c0;
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a400000;
    reg_G3_TEXPLTT_BASE = t2 >> 4;
    k = a->mUnk_14 + 0x80000;
    x = -((w.x - v.x) >> 9) << 5;
    z = ((w.z - v.z) >> 9) << 5;
    reg_G3_BEGIN_VTXS = 1;
    c = -k >> 8;
    func_0205fc04_inline(c, c);
    func_0205fc04_inline3(x - 0x2000, z + 0x2000, 0);
    func_0205fc04_inline(0x800, c);
    func_0205fc04_inline2(x, z + 0x2000);
    func_0205fc04_inline(0x800, 0x800);
    func_0205fc04_inline2(x, z);
    func_0205fc04_inline(c, 0x800);
    func_0205fc04_inline2(x - 0x2000, z);
    func_0205fc04_inline(0x800, c);
    func_0205fc04_inline3(x, z + 0x2000, 0);
    func_0205fc04_inline(c, c);
    func_0205fc04_inline2(x + 0x2000, z + 0x2000);
    func_0205fc04_inline(c, 0x800);
    func_0205fc04_inline2(x + 0x2000, z);
    func_0205fc04_inline(0x800, 0x800);
    func_0205fc04_inline2(x, z);
    func_0205fc04_inline(c, 0x800);
    func_0205fc04_inline3(x - 0x2000, z, 0);
    func_0205fc04_inline(0x800, 0x800);
    func_0205fc04_inline2(x, z);
    func_0205fc04_inline(0x800, c);
    func_0205fc04_inline2(x, z - 0x2000);
    func_0205fc04_inline(c, c);
    func_0205fc04_inline2(x - 0x2000, z - 0x2000);
    func_0205fc04_inline(0x800, 0x800);
    func_0205fc04_inline3(x, z, 0);
    func_0205fc04_inline(c, 0x800);
    func_0205fc04_inline2(x + 0x2000, z);
    func_0205fc04_inline(c, c);
    func_0205fc04_inline2(x + 0x2000, z - 0x2000);
    func_0205fc04_inline(0x800, c);
    func_0205fc04_inline2(x, z - 0x2000);
    reg_G3_END_VTXS = 0;
}

inline Unk0205f808A::Unk0205f808A(Map *a)
    : mUnk_0040(0), mUnk_0041(0), mUnk_0042(0), mUnk_0043(0), mUnk_0044(0), mUnk_0045(0), mUnk_0046(0), mUnk_0047(0),
      mUnk_004c(a) {
    func_02061f08(&mUnk_0050, a);
    func_020616e4(&mUnk_007c, a);
    func_02061b9c(&mUnk_00a8, a, 0x7fff, -1, -1);
    func_02061700(&mUnk_00e0, a);
    func_0206137c(&mUnk_0118, a);
    func_02060a94(&mUnk_014c, a);
    func_020605b8(&mUnk_0208, a);
}

inline Unk0205f808A::~Unk0205f808A() {
    func_020605a8(&mUnk_0208);
    func_02060a7c(&mUnk_014c);
    func_0206136c(&mUnk_0118);
    func_02061b74(&mUnk_00e0);
    func_02061b88(&mUnk_00a8);
    func_020616d4(&mUnk_007c);
    func_02061ef0(&mUnk_0050);
}

void func_0205fbfc(Unk0205f778D *a) {
    a->mUnk_10 = 1;
}

void func_0205fbf4(Unk0205f778D *a) {
    a->mUnk_10 = 0;
}

void func_0205fbe8(Unk0205f778D *a) {
    a->mUnk_18 = 0x708;
}

Unk0205f778C *func_0205fbc4(Unk0205f778C *a, Map *b) {
    a->mUnk_00 = b;
    func_020b6494(&a->mUnk_04);
    a->mUnk_10 = 7;
    a->mUnk_14 = 7;
    a->mUnk_19 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1a = 0;
    a->mUnk_1c = 0;
    a->mUnk_1e = 0;
    return a;
}

Unk0205f778C *func_0205fbb4(Unk0205f778C *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

void func_0205fb94(Unk0205f778C *a) {
    if (a->mUnk_19 != 0) {
        if (a->mUnk_20 != 0) {
            a->mUnk_20--;
        } else {
            func_0205f9e0(a);
        }
    }
}

void func_0205fb54(Unk0205f778C *a) {
    if (a->mUnk_19 != 0) {
        if (a->mUnk_1e != 0) {
            a->mUnk_1e--;
            return;
        }
        a->mUnk_1e = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 4) + 1;
        a->mUnk_1a = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 16);
        a->mUnk_1c = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 16);
    }
}

void func_0205f9e8(Unk0205f778C *a) {
    u32 t1;
    u32 t2;
    s32 x;
    s32 y;
    u32 p;
    u32 q;
    u32 r;
    u32 u;

    if (a->mUnk_19 != 0) {
        if (a->mUnk_18 == 0) {
            func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, "wipe/noise.dat", 6);
            a->mUnk_18 = 1;
        }
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_COLOR = 0x7fff;
        reg_G3_MTX_MODE = 0;
        G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        t1 = func_020b63b8(&a->mUnk_04);
        t2 = func_020b63a0(&a->mUnk_04);
        reg_G3_POLYGON_ATTR = 0x011e00c0;
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x59230000;
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        reg_G3_BEGIN_VTXS = 1;
        x = a->mUnk_1a;
        y = a->mUnk_1c;
        q = (u16) (y << 20 >> 16) << 16;
        p = (u16) (x << 20 >> 16);
        reg_G3_TEXCOORD = p | q;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        r = (u16) ((x + 0x100) << 20 >> 16);
        reg_G3_TEXCOORD = r | q;
        reg_G3_VTX_XY = 0x10001000;
        u = (u16) ((y + 0x100) << 20 >> 16) << 16;
        reg_G3_TEXCOORD = r | u;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = p | u;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

void func_0205f9e0(Unk0205f778C *a) {
    a->mUnk_19 = 0;
}

Unk020519ccC::Unk020519ccC(Map *a)
    : Unk0205f808A(a), mUnk_0244(a, 0x7fff), mUnk_02a4(a, 0x14a5), mUnk_0304(a, 0x7c1f), mUnk_0364(a, 0x5294) {
    func_020602a0(&mUnk_03c4, a);
    func_0205fbc4(&mUnk_03e4, a);
    func_0205fef8(&mUnk_0408, a);
    mUnk_0000 = 0;
}

Unk020519ccC::~Unk020519ccC() {
    s32 i;

    for (i = 0; i < mUnk_0000; i++) {
        func_020b20b0(mUnk_0004[i].mUnk_04);
    }
    mUnk_0000 = 0;
    func_0205fee8(&mUnk_0408);
    func_0205fbb4(&mUnk_03e4);
    func_02060290(&mUnk_03c4);
}

static inline void func_0205fc04_inline(s16 s, s16 t) {
    reg_G3_TEXCOORD = (u16) s | (u16) t << 16;
}
static inline void func_0205fc04_inline2(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | (u16) y << 16;
}
static inline void func_0205fc04_inline3(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | (u16) y << 16;
    reg_G3_VTX_16 = z;
}
void func_0205f804(Unk0205f738 *a, s32 b) {
    a->mUnk_50.mUnk_14 = b;
}

void func_0205f7fc(Unk0205f738 *a, s32 b, s32 c) {
    a->mUnk_50.mUnk_18 = b;
    a->mUnk_50.mUnk_1c = c;
}

void func_0205f7e0(Unk0205f738 *a, s32 b) {
    a->mUnk_43 = b;
    if (b != 0) {
        a->mUnk_a8.mUnk_1d = 1;
    } else {
        a->mUnk_a8.mUnk_1d = 0;
    }
}

void func_0205f7d8(Unk0205f738 *a, s32 b) {
    a->mUnk_a8.mUnk_28 = b;
}

void func_0205f7bc(Unk0205f738 *a, s32 b) {
    a->mUnk_44 = b;
    if (b != 0) {
        a->mUnk_e0.mUnk_1d = 1;
    } else {
        a->mUnk_e0.mUnk_1d = 0;
    }
}

void func_0205f7b0(Unk0205f738 *a, s32 b) {
    a->mUnk_e0.mUnk_28 = b;
}

void func_0205f778(Unk0205f738 *a, s32 b, s32 c) {
    if (c == -1) {
        c = 0x78;
    }
    if (b != 0) {
        a->mUnk_42 = 1;
        func_020616b0(&a->mUnk_7c, c);
    } else {
        a->mUnk_42 = 0;
        func_02061694(&a->mUnk_7c, c);
    }
}
