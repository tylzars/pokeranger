#include "main/code_0205ff3c.h"
#include "main/code_020613cc.h"
#include "main/code_020519cc.h"
#include "main/code_02003260.h"
#include "main/code_02053dd0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02007558.h"
#include "main/code_020346f0.h"
#include "code_020c3de4.h"
#include "code_020c39b8.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_0204efa8.h"

#pragma thumb on

struct Unk0205ff3cA {
    s32 x;
    s32 y;
};

static inline void func_0205ff3c_inline(s16 s, s16 t) {
    reg_G3_TEXCOORD = (u16) s | (u16) t << 16;
}
static inline void func_0205ff3c_inline2(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) y << 16 | (u16) x;
}
static inline void func_0205ff3c_inline3(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) y << 16 | (u16) x;
    reg_G3_VTX_16 = z;
}
// non-matching: frame, regs, order: sub sp #44 vs #52; y in r7 vs stored to sp+0 at +0x8c; the copy of a->mUnk_14
// at sp+36 and sp+40 vs sp+44 and sp+48; 71 words differ (first +0x0)
void func_0205ff3c(Unk0205f778B *a) {
    s32 k;
    s32 f;
    u32 t1;
    u32 t2;
    s32 x;
    s32 y;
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
        x = s.x;
        y = s.y;
        f = (x - 0x80) << 21 >> 16;
        y = -(y - 0x60) << 21 >> 16;
        reg_G3_BEGIN_VTXS = 1;
        c = k * 0x300 >> 8;
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline3(f - 0x2d00, f + 0x2d00, 0);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(f - 0x2d00, y);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(f, y);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(f, y + 0x2d00);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline3(f - 0x2d00, y, 0);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(f - 0x2d00, y - 0x2d00);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(f, y - 0x2d00);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(f, 0);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline3(f, y + 0x2d00, 0);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline2(f, 0);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(f + 0x2d00, y);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(f + 0x2d00, y + 0x2d00);
        func_0205ff3c_inline(0, 0);
        func_0205ff3c_inline3(f, 0, 0);
        func_0205ff3c_inline(0, c);
        func_0205ff3c_inline2(f, y + 0x2d00);
        func_0205ff3c_inline(c, c);
        func_0205ff3c_inline2(f + 0x2d00, y - 0x2d00);
        func_0205ff3c_inline(c, 0);
        func_0205ff3c_inline2(f + 0x2d00, y);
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

void func_0206025c(Unk0205f778B *a) {}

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

Unk0205f778B *func_02060290(Unk0205f778B *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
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

void func_02060500(Unk0205f2c4G *a) {
    if (a->mUnk_08 != 0) {
        a->mUnk_1c = a->mUnk_1c + (s32) (((s64) a->mUnk_0c * 0x3000 + 0x800) >> 12);
        if (a->mUnk_1c > 0x80000) {
            a->mUnk_1c = a->mUnk_1c - 0x80000;
        }
    }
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

Unk0205f2c4G *func_020605a8(Unk0205f2c4G *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_30);
    return a;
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

void func_02060a44(Unk0205f2c4F *a, s32 b) {
    if (a->mUnk_08 != 0) {
        a->mUnk_08 = (b > 0) ? 3 : 0;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
}

void func_02060a60(Unk0205f2c4F *a, s32 b) {
    if (a->mUnk_08 != 2) {
        a->mUnk_08 = (b > 0) ? 1 : 2;
        a->mUnk_1c = 0;
        a->mUnk_1e = b;
    }
}

Unk0205f2c4F *func_02060a7c(Unk0205f2c4F *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_b0);
    func_020b6480((Unk02007558 *) &a->mUnk_a4);
    return a;
}

enum Unk02060a94A { Unk02060a94A_0 };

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

static inline void func_02060b3c_inline(MapWeatherSmokeWhite *a, Vec3 *w) {
    Vec3 u;
    u = a->mUnk_50;
    func_020b141c(w, &u);
}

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

MapWeatherSmokeWhite::~MapWeatherSmokeWhite() {}

MapWeatherSmokeWhite::MapWeatherSmokeWhite(Map *a, s32 b) : MapWeatherSmoke(a) {
    mUnk_3a = b;
    mUnk_4b = 0;
    mUnk_4a = 0;
    mUnk_4c = 0;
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

enum Unk02060df4A { Unk02060df4A_0 };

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

MapWeatherSmoke::~MapWeatherSmoke() {
    func_020b6480((Unk02007558 *) &mUnk_04);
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

enum Unk0206118cA { Unk0206118cA_0 };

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
