#include "main/code_020613cc.h"
#include "main/code_020519cc.h"
#include "main/code_02003260.h"
#include "main/code_02053dd0.h"
#include "main/code_02053e88.h"
#include "main/code_020b63a0.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02007558.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b5f7c.h"
#include "main/code_020b5fcc.h"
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
#include "main/code_0204efa8.h"
#include "main/code_020346f0.h"
#include "main/code_02000b88.h"
#include "code_020cbe2c.h"

#pragma thumb on

static inline s32 func_02061f70_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020613cc(UnkStruct_020519cc *a, Unk020b63a0 *b, u32 c, s32 d, s32 e, s32 f, s32 g) {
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

Unk0205f2c4C *func_020616d4(Unk0205f2c4C *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4C *func_020616e4(Unk0205f2c4C *a, UnkStruct_020519cc *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_14 = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_10 = 0;
    return a;
}

Unk0205f2c4D *func_02061700(Unk0205f2c4D *a, UnkStruct_020519cc *b) {
    func_02061be8(a, b, 0, 12, 0);
    return a;
}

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

void func_02061b08(Unk0205f2c4D *a) {}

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

Unk0205f2c4D *func_02061b74(Unk0205f2c4D *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_10);
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4E *func_02061b88(Unk0205f2c4E *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_10);
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4E *func_02061b9c(Unk0205f2c4E *a, UnkStruct_020519cc *b, s32 c, s32 d, s32 e) {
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

Unk0205f2c4D *func_02061be8(Unk0205f2c4D *a, UnkStruct_020519cc *b, s32 c, s32 d, s32 e) {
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
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7cf0, 1);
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

void func_02061eec(Unk0205f2c4B *a) {}

Unk0205f2c4B *func_02061ef0(Unk0205f2c4B *a) {
    if (a->mUnk_20 != 0) {
        func_020b20b0(a->mUnk_20);
    }
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4B *func_02061f08(Unk0205f2c4B *a, UnkStruct_020519cc *b) {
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

void func_02061f70(Unk020519ccC *a, Unk020b63a0 *b, u8 *c, s32 d) {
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
    p = func_020620d0(a, c, n);
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, n);
    n = func_020b4554(&f);
    func_020b5124(&u);
    func_020b5148(&u, p, n);
    q = func_020b4fb0(&u, data_020e7d04);
    t = func_020b4fb0(&u, data_020e7d0c);
    r = *(u32 *) func_020b4fb0(&u, data_020e7d14);
    s = *(u32 *) func_020b4fb0(&u, data_020e7d1c);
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
        if (func_020d580c(a->mUnk_0004[i].mUnk_00, b) == 0) {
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
