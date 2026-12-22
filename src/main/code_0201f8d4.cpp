#include "main/code_0201f8d4.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_020b6508.h"
#include "main/code_02062280.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"
#include "main/code_0206fd84.h"
#include "registers.h"
#include "code_020c3de4.h"
#include "code_020bc990.h"
#include "main/code_02017a30.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_020a5c54.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02017b34.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020b5bec.h"
#include "code_020c1734.h"

void func_0202017c(void *a, s32 b, s32 c) {
    func_02020378(a, 0, 3);
    func_02020388((s32) a, 0, 2, c, 0);
    data_020f1900 = b;
}

void func_02020150(void *a, s32 b, s32 c) {
    func_02020378(a, 0, 3);
    func_02020388((s32) a, 0, 1, c, 0);
    data_020f1900 = b;
}

void func_02020130(void *a, s32 b) {
    func_02020378(a, 0, 4);
    func_02020388((s32) a, 0, 2, 90, 0);
}

void func_02020114(void *a, s32 b) {
    data_020f190c = b;
    func_020b6714(data_020f5008, 40, data_020f190c);
}

void func_020200f4(s32 a, s32 b) {
    data_020f190c |= b;
    func_020b6714(data_020f5008, 40, data_020f190c);
}

s32 func_020200e8(UnkStruct_020f18c8 *a) {
    return data_020f190c;
}

void func_020200cc(void *a, s32 b) {
    data_020f1910 = b;
    func_020b6714(data_020f5008, 0x2c, b);
}

void func_0202004c() {
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    Unk0202004c *p;

    a = 0;
    b = 0;
    for (i = 0; i < 2; i++) {
        p = &data_020f194c[i];
        if (p->mUnk_04 == 1) {
            c = a;
        } else if (p->mUnk_04 == 2) {
            c = 0x1000;
        } else {
            continue;
        }
        if (p->mUnk_14 > 0) {
            p->mUnk_14--;
        } else {
            p->mUnk_10++;
        }
        d = p->mUnk_12;
        if (p->mUnk_10 < d) {
            e = p->mUnk_08;
            d = e + p->mUnk_10 * ((c - e) / d);
            if (d < 0) {
                d = b;
            } else if (d > 0x1000) {
                d = 0x1000;
            }
            p->mUnk_0c = d;
        } else {
            p->mUnk_10 = d;
            p->mUnk_0c = c;
        }
    }
}

inline Unk020b63a0C::Unk020b63a0C() {
    func_020b6494(this);
}

s32 data_020f1910;
s32 data_020f190c;
u8 data_020f1908;
u8 data_020f1904;
u8 data_020f1900;
static s16 data_020e61bc = 0x7f;
static s16 data_020e61b8 = 0x7f;
static const u32 data_020dd314[16] = {
    0xf8f8f8f8, 0xf8f8f8f8, 0xf9f9f9f8, 0xf9f9f9f9, 0xfafaf9f8, 0xfafafafa, 0xfbfaf9f8, 0xfbfbfbfb,
    0xfbfaf9f8, 0xfcfcfcfc, 0xfbfaf9f8, 0xfdfdfdfc, 0xfbfaf9f8, 0xfefefdfc, 0xfbfaf9f8, 0xfffefdfc,
};
const s32 data_020dd300[5] = {1, 60, 60, 30, 30};
static const u16 data_020dd2f0[8] = {0, 0x1ce7, 0x2d6b, 0x3def, 0x4e73, 0x5ef7, 0x6f7b, 0x7fff};
static const u16 data_020dd2ec[2] = {0, 0};
static s32 data_020f1914[2];
static const u32 data_020dd354[256] = {
    0,          0,          0,          0,          0,          0,          0,          0xf8000000, 0,
    0,          0,          0,          0,          0,          0,          0xf8000000, 0,          0,
    0,          0,          0,          0,          0,          0xf8180000, 0,          0,          0,
    0,          0,          0,          0,          0xf8300000, 0,          0,          0,          0,
    0,          0,          0,          0xf8500000, 0,          0,          0,          0,          0,
    0,          0,          0xf8780000, 0,          0,          0,          0,          0,          0,
    0,          0xf8a00000, 0,          0,          0,          0,          0,          0,          0,
    0xf8c80000, 0,          0,          0,          0,          0,          0,          0,          0xf8e81800,
    0,          0,          0,          0,          0,          0,          0,          0xf8f86800, 0,
    0,          0,          0,          0,          0,          0,          0xf8f8a800, 0,          0,
    0,          0,          0,          0,          0,          0xf8f8e018, 0,          0,          0,
    0,          0,          0,          0,          0xf8f8f878, 0,          0,          0,          0,
    0,          0,          0,          0xf8f8f8c8, 0,          0,          0,          0,          0,
    0,          0x68000000, 0xf8f8f8f8, 0,          0,          0,          0,          0,          0,
    0xc8000000, 0xf8f8f8f8, 0,          0,          0,          0,          0,          0,          0xf8800000,
    0xf8f8f8f8, 0,          0,          0,          0,          0,          0,          0xf8e03800, 0xf8f8f8f8,
    0,          0,          0,          0,          0,          0,          0xf8f8b000, 0xf8f8f8f8, 0,
    0,          0,          0,          0,          0,          0xf8f8f890, 0xf8f8f8f8, 0,          0,
    0,          0,          0,          0x70000000, 0xf8f8f8f0, 0xf8f8f8f8, 0,          0,          0,
    0,          0,          0xe0600000, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,
    0,          0xf8e06000, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0,
    0xf8f8e070, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0x90000000, 0xf8f8f8f0,
    0xf8f8f8f8, 0xf8f8f8f8, 0,          0,          0,          0,          0xf8b83800, 0xf8f8f8f8, 0xf8f8f8f8,
    0xf8f8f8f8, 0,          0,          0,          0,          0xf8f8e080, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
    0,          0,          0,          0xc8680000, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0,
    0,          0x18000000, 0xf8f8c878, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0,          0,
    0xe0a86018, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0x30100000, 0xc8a07850, 0xf8f8f8e8,
    0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
    0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8, 0xf8f8f8f8,
};
Unk020b63a0C data_020f191c;
Unk020b63a0C data_020f1934;

void func_0201ffbc(void *a) {
    s32 r;
    r = ((0x1000 - data_020f194c[0].mUnk_0c) * 0x7f) >> 12;
    if (r > data_020e61b8) {
        r = data_020e61b8;
    }
    if (r > data_020e61bc) {
        r = data_020e61bc;
    }
    if (r > 0x7f) {
        r = 0x7f;
    } else if (r < 0) {
        r = 0;
    }
    if (data_020f1904 != 0) {
        if (r != data_020f4fb8->mUnk_14c) {
            func_020a5c0c(data_020f4fb8, r);
        }
    }
    if (data_020f1908 != 0) {
        if (r != (s32) data_020f4fb4->mUnk_14) {
            func_020a5f3c(data_020f4fb4, r);
        }
    }
}

void func_0201ffac(void *a) {
    func_0202004c();
    func_0201ffbc(a);
}

void func_0201ff94(void *a, s32 b) {
    if (b > 0x7f) {
        b = 0x7f;
    } else if (b < 0) {
        b = 0;
    }
    data_020e61b8 = b;
}

void func_0201ff7c(void *a, s32 b) {
    if (b > 0x7f) {
        b = 0x7f;
    } else if (b < 0) {
        b = 0;
    }
    data_020e61bc = b;
}

void func_0201ff40(void *a, s32 b, s32 c) {
    if (c != data_020f1914[b]) {
        if (b == 0) {
            func_020b6714(data_020f5008, 145, c);
        } else {
            func_020b6714(data_020f5008, 146, c);
        }
        data_020f1914[b] = c;
    }
}

void func_0201ff24(void *a, s32 b) {
    func_0201ff40(a, b, -(*(s32 *) ((u8 *) &data_020f1958 + b * 24) << 4) >> 12);
}

void func_0201ff08(void *a, s32 b) {
    func_0201ff40(a, b, (*(s32 *) ((u8 *) &data_020f1958 + b * 24) << 4) >> 12);
}

void func_0201fb7c(void *a, s32 b) {
    Unk0201fb7c s;
    Unk0201fb7c p;
    Unk0201fb7c w;
    Unk0201fb7c u;
    s32 t;
    s32 x;
    s32 y;
    u32 m;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 g;
    u32 h;
    u32 i;
    u32 q;
    u32 r;
    u32 j;
    u32 k;
    u32 l;
    Vec3 *v;
    UnkStruct_02007bc4 *n;
    u8 *o;
    if (b == 0) {
        t = *(s32 *) ((u8 *) &data_020f1958 + b * 24);
        if (t > 0 && t < 0x1000) {
            if (func_020b63b8(&data_020f191c) == 0) {
                func_020b5fcc((Unk020b60f8 *) &data_020f191c, 6, (s32) data_020dd354, 0x400, 0, 0);
                func_020b5f7c((Unk020b60f8 *) &data_020f191c, (s32) data_020dd2ec, 4);
            }
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = 0x7fff;
            reg_G3_DIF_AMB = 0x7fffffff;
            reg_G3_SPE_EMI = 0x7fff7fff;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            q = func_020b63b8(&data_020f191c);
            r = func_020b63a0(&data_020f191c);
            reg_G3_POLYGON_ATTR = 0x161f0080;
            reg_G3_TEXIMAGE_PARAM = (q >> 3) | 0x59200000;
            reg_G3_TEXPLTT_BASE = r >> 4;
            p.mUnk_00[0] = 0x80;
            p.mUnk_00[1] = 0x60;
            n = func_02017b34(&data_020f18ac->mUnk_60dc[data_020f1900]);
            if (n != NULL) {
                o = (u8 *) n->mUnk_2f8;
                if (o != NULL) {
                    v = n->vfunc_130();
                    x = ((v->z - *(s32 *) (o + 0x1a18) - *(s32 *) (o + 0x19f4)) >> 9) -
                        ((v->y - *(s32 *) (o + 0x1a14) - *(s32 *) (o + 0x19f0)) >> 9);
                    y = ((v->x - *(s32 *) (o + 0x1a10) - *(s32 *) (o + 0x19ec)) >> 9) + 0x80;
                    x += 0x60;
                    u.mUnk_00[0] = y;
                    u.mUnk_00[1] = x;
                    w = u;
                    p = w;
                    p.mUnk_00[1] -= 10;
                }
            }
            s = p;
            x = ((s.mUnk_00[0] - 0x80) << 21) >> 16;
            y = ((-(s.mUnk_00[1] - 0x60)) << 21) >> 16;
            reg_G3_BEGIN_VTXS = 1;
            m = (u16) ((t * 0x300) << 8 >> 16);
            c = m | (m << 16);
            reg_G3_TEXCOORD = c;
            d = (u16) (s16) (x + 0x2d00);
            e = (u16) (s16) (x - 0x2d00);
            reg_G3_VTX_16 = e | (d << 16);
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = m;
            f = (u16) y << 16;
            g = e | f;
            reg_G3_VTX_XY = g;
            reg_G3_TEXCOORD = 0;
            h = (u16) x;
            i = h | f;
            reg_G3_VTX_XY = i;
            reg_G3_TEXCOORD = m << 16;
            j = (u16) (s16) (y + 0x2d00) << 16;
            k = h | j;
            reg_G3_VTX_XY = k;
            reg_G3_TEXCOORD = m;
            reg_G3_VTX_16 = g;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = c;
            l = (u16) (s16) (y - 0x2d00) << 16;
            reg_G3_VTX_XY = e | l;
            reg_G3_TEXCOORD = m << 16;
            reg_G3_VTX_XY = h | l;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = i;
            reg_G3_TEXCOORD = m << 16;
            reg_G3_VTX_16 = k;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = i;
            reg_G3_TEXCOORD = m;
            reg_G3_VTX_XY = d | f;
            reg_G3_TEXCOORD = c;
            reg_G3_VTX_XY = d | j;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_16 = i;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = m << 16;
            reg_G3_VTX_XY = h | l;
            reg_G3_TEXCOORD = c;
            reg_G3_VTX_XY = d | l;
            reg_G3_TEXCOORD = m;
            reg_G3_VTX_XY = d | f;
            reg_G3_END_VTXS = 0;
        } else {
            if (func_020b63b8(&data_020f191c) != 0) {
                func_020b6468((Unk02007558 *) &data_020f191c);
            }
        }
        if (t < 0xe00) {
            func_0201ff40(a, b, 0);
        } else if (t < 0xf00) {
            func_0201ff40(a, b, -(func_020c1734(t - 0xe00, 0x100) << 4) >> 12);
        } else {
            func_0201ff40(a, b, -16);
        }
    }
}

void func_0201f934(void *a, s32 b) {
    s32 t;
    s32 u;
    s32 w;
    s32 v;
    u32 r;
    u32 q;
    u32 t0;
    u32 t1;
    u32 c3;
    u32 c4;
    u32 c1;
    u32 c7;
    if (b == 0) {
        t = *(s16 *) ((u8 *) &data_020f195c + b * 24);
        if (t < 60) {
            func_0201ff40(a, b, (t * -0x440) >> 12);
        } else if (t < 75) {
            u = ((t - 60) << 12) / 15;
            if (func_020b63b8(&data_020f1934) == 0) {
                func_020b5fcc((Unk020b60f8 *) &data_020f1934, 6, (s32) data_020dd314, 0x40, 0, 0);
                func_020b5f7c((Unk020b60f8 *) &data_020f1934, (s32) data_020dd2f0, 0x10);
            }
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = 0x7fff;
            reg_G3_DIF_AMB = 0x7fffffff;
            reg_G3_SPE_EMI = 0x7fff7fff;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            q = func_020b63b8(&data_020f1934);
            r = func_020b63a0(&data_020f1934);
            reg_G3_POLYGON_ATTR = 0x161f0080;
            reg_G3_TEXIMAGE_PARAM = (q >> 3) | 0x58000000;
            reg_G3_TEXPLTT_BASE = r >> 4;
            w = (u << 5) + 0x8000;
            reg_G3_BEGIN_VTXS = 1;
            v = w - 0x18000;
            t0 = (u16) (v << 8 >> 16);
            c3 = t0 | (t0 << 16);
            reg_G3_TEXCOORD = c3;
            reg_G3_VTX_16 = 0x0c00f000;
            reg_G3_VTX_16 = 0;
            t1 = (u16) (w << 8 >> 16);
            c4 = t0 | (t1 << 16);
            reg_G3_TEXCOORD = c4;
            reg_G3_VTX_XY = 0xf000;
            c7 = t1 | (t1 << 16);
            reg_G3_TEXCOORD = c7;
            reg_G3_VTX_XY = 0;
            c1 = t1 | (t0 << 16);
            reg_G3_TEXCOORD = c1;
            reg_G3_VTX_XY = 0x0c000000;
            reg_G3_TEXCOORD = c4;
            reg_G3_VTX_16 = 0xf000;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = c3;
            reg_G3_VTX_XY = 0xf400f000;
            reg_G3_TEXCOORD = c1;
            reg_G3_VTX_XY = 0xf4000000;
            reg_G3_TEXCOORD = c7;
            reg_G3_VTX_XY = 0;
            reg_G3_TEXCOORD = c1;
            reg_G3_VTX_16 = 0x0c000000;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = c7;
            reg_G3_VTX_XY = 0;
            reg_G3_TEXCOORD = c4;
            reg_G3_VTX_XY = 0x1000;
            reg_G3_TEXCOORD = c3;
            reg_G3_VTX_XY = 0x0c001000;
            reg_G3_TEXCOORD = c7;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = c1;
            reg_G3_VTX_XY = 0xf4000000;
            reg_G3_TEXCOORD = c3;
            reg_G3_VTX_XY = 0xf4001000;
            reg_G3_TEXCOORD = c4;
            reg_G3_VTX_XY = 0x1000;
            reg_G3_END_VTXS = 0;
            func_0201ff40(a, b, 0);
        } else {
            func_0201ff40(a, b, 16);
            if (func_020b63b8(&data_020f1934) != 0) {
                func_020b6468((Unk02007558 *) &data_020f1934);
            }
        }
    }
}

void func_0201f8d4(void *a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        switch (data_020f194c[i].mUnk_00) {
            case 1:
                func_0201ff24(a, i);
                break;
            case 2:
                func_0201ff08(a, i);
                break;
            case 3:
                func_0201fb7c(a, i);
                break;
            case 4:
                func_0201f934(a, i);
                break;
        }
    }
}
