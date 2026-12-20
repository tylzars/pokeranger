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

// non-matching: size, frame: 4 bytes smaller (0x2ac vs 0x2b0), sub sp #44 where it has #52; the loads from +0x14 and
// +0x18 are stored to sp+0x2c and sp+0x30 and not reloaded; the packed halves are spilled to other sp slots in a
// different order
void func_0205ff3c(Unk0205f778B *a) {
    s32 k;
    s32 f;
    u32 t1;
    u32 t2;
    s32 x;
    s32 y;
    u32 c;
    u32 c16;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;
    u32 v8;
    u32 v9;
    u32 v10;
    u32 v11;
    u32 v12;
    u32 v13;
    u32 v14;
    u32 v15;
    u32 v16;
    u32 v17;
    u32 v18;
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
            func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7c94, 6);
        }
        k = 0x1000 - a->mUnk_12 * 0x88;
        func_020601ec(a, 0x7fff);
        t1 = func_020b63b8(&a->mUnk_04);
        t2 = func_020b63a0(&a->mUnk_04);
        reg_G3_POLYGON_ATTR = 0x021f0080;
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x59200000;
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        x = a->mUnk_14;
        y = a->mUnk_18;
        f = (x - 0x80) << 21 >> 16;
        y = -(y - 0x60) << 21 >> 16;
        reg_G3_BEGIN_VTXS = 1;
        c = (u16) (k * 0x300 << 8 >> 16);
        c16 = c << 16;
        v1 = c | c16;
        reg_G3_TEXCOORD = v1;
        v2 = (u16) (s16) (f + 0x2d00);
        v3 = (u16) (s16) (f - 0x2d00);
        reg_G3_VTX_16 = v3 | (v2 << 16);
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = c;
        v4 = (u16) y << 16;
        reg_G3_VTX_XY = v3 | v4;
        reg_G3_TEXCOORD = 0;
        v5 = (u16) f;
        reg_G3_VTX_XY = v5 | v4;
        reg_G3_TEXCOORD = c16;
        v6 = (u16) (s16) (y + 0x2d00) << 16;
        reg_G3_VTX_XY = v5 | v6;
        reg_G3_TEXCOORD = c;
        reg_G3_VTX_16 = v3 | v4;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = v1;
        v7 = (u16) (s16) (y - 0x2d00) << 16;
        reg_G3_VTX_XY = v3 | v7;
        reg_G3_TEXCOORD = c16;
        reg_G3_VTX_XY = v5 | v7;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_XY = v5;
        reg_G3_TEXCOORD = c16;
        reg_G3_VTX_16 = v5 | v6;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_XY = v5;
        reg_G3_TEXCOORD = c;
        reg_G3_VTX_XY = v2 | v4;
        reg_G3_TEXCOORD = v1;
        reg_G3_VTX_XY = v2 | v6;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = v5;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = c16;
        reg_G3_VTX_XY = v5 | v6;
        reg_G3_TEXCOORD = v1;
        reg_G3_VTX_XY = v2 | v7;
        reg_G3_TEXCOORD = c;
        reg_G3_VTX_XY = v2 | v4;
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

Unk0205f778B *func_020602a0(Unk0205f778B *a, UnkStruct_020519cc *b) {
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
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_30, data_020e7ca8, 6);
    }
}

Unk0205f2c4G *func_020605a8(Unk0205f2c4G *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_30);
    return a;
}

Unk0205f2c4G *func_020605b8(Unk0205f2c4G *a, UnkStruct_020519cc *b) {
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

// non-matching: frame, pool, regs, order: the loop body address is built from a+0x2c plus the index times 12 and the
// stores use [r4,#4]; the shifted halves are held in different registers and the spills to sp differ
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
    Unk0205f2c4I *z;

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
            z = &a->mUnk_2c[i];
            p = (s16) (z->mUnk_00 - 0x3c00 + ((z->mUnk_04 >> 12) << 8));
            q = z->mUnk_02;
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

// non-matching: size: 4 bytes larger; the element address is added to a+0x2c first and the members are at +4, +8 and
// +0, +2 of it; the element base is a plus the index times 12 with members at +0x30, +0x34, +0x2c, +0x2e
void func_02060960(Unk0205f2c4F *a) {
    s32 i;
    Unk0205f2c4I *z;

    if (a->mUnk_08 != 0) {
        for (i = 0; i < 10; i++) {
            z = &a->mUnk_2c[i];
            z->mUnk_04 = z->mUnk_04 + z->mUnk_08;
            if (z->mUnk_04 >> 12 > 120) {
                z->mUnk_00 = -0xe80;
                z->mUnk_02 = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0xc00);
                z->mUnk_04 = 0;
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
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_a4, data_020e7cbc, 6);
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_b0, data_020e7ccc, 6);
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

// non-matching: size: 8 bytes larger; the element address is kept as a+0x2c plus a stored product at sp+0; the loop
// keeps r7 = 0x1000 and r6 = the index times 12 with members at +0x2c..+0x34 of a
Unk0205f2c4F *func_02060a94(Unk0205f2c4F *a, UnkStruct_020519cc *b) {
    s32 i;
    Unk0205f2c4I *z;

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
        z = &a->mUnk_2c[i];
        z->mUnk_00 = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0x1680);
        z->mUnk_02 = func_020b2bb8((Unk020b2bfc *) &a->mUnk_24, 0xc00);
        z->mUnk_04 = func_020b2bd4((Unk020b2bfc *) &a->mUnk_24, 0x78) << 12;
        if (i < 3) {
            z->mUnk_08 = 0x1000;
        } else if (i < 6) {
            z->mUnk_08 = 0xaaa;
        } else {
            z->mUnk_08 = 0x800;
        }
    }
    return a;
}

// non-matching: frame, regs: the three Vec3 locals are at sp+0, sp+0xc, sp+0x18 in the other order; the result of the
// call to func_02053dd0 is at sp+0xc and the copy of mUnk_50 at sp+0x18
void func_02060b3c(Unk0205f2c4H *a) {
    Vec3 w;
    Vec3 u;
    Vec3 v;
    u8 *g;
    s32 t;
    s32 m;
    s32 d;

    if (a->mUnk_4a != 0) {
        g = data_020f44bc->mUnk_6f18;
        if (g != 0) {
            v = func_02053dd0(g, (Unk02003260C *) a->mUnk_34);
            w = v;
            u = a->mUnk_50;
            func_020b141c(&w, &u);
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
        d = t - a->mUnk_28;
        if (d > 68) {
            t = a->mUnk_28 + 68;
        } else if (d < -68) {
            t = a->mUnk_28 - 68;
        }
        a->mUnk_28 = t;
    } else {
        a->mUnk_28 = 0x1000;
    }
    if (a->mUnk_4b != 0) {
        if (a->mUnk_1c == 0x1000) {
            if (a->mUnk_4c > 0) {
                a->mUnk_4c--;
                if (a->mUnk_4c == 0) {
                    a->mUnk_00->mUnk_18(a, 0x2d0);
                }
            }
        }
    }
    func_02060eb8(a);
}

Unk0205f2c4H *func_02060c18(Unk0205f2c4H *a) {
    a->mUnk_00 = &data_020e7bcc;
    func_02060f88(a);
    func_020b20cc(a);
    return a;
}

Unk0205f2c4H *func_02060c34(Unk0205f2c4H *a) {
    a->mUnk_00 = &data_020e7bcc;
    func_02060f88(a);
    return a;
}

Unk0205f2c4H *func_02060c48(Unk0205f2c4H *a, UnkStruct_020519cc *b, s32 c) {
    func_02060fd4(a, b);
    a->mUnk_00 = &data_020e7bcc;
    a->mUnk_3a = c;
    a->mUnk_4b = 0;
    a->mUnk_4a = 0;
    a->mUnk_4c = 0;
    return a;
}

void func_02060c74(Unk0205f2c4H *a) {
    s32 p;
    s32 c;
    s32 e;
    s32 m;
    s32 h;

    if (a->mUnk_10 == 0) {
        return;
    }
    if (a->mUnk_1c <= 0) {
        return;
    }
    h = data_020df688[((a->mUnk_12 >> 4) << 1) + 1];
    p = (0x1000 - h) >> 1;
    if (a->mUnk_38 != 0) {
        if (p > 0) {
            c = a->mUnk_45 - ((p * (a->mUnk_45 - a->mUnk_44)) >> 12);
        } else {
            c = a->mUnk_45;
        }
    } else {
        c = a->mUnk_46;
    }
    if (a->mUnk_28 < 0x1000) {
        c = (c * a->mUnk_28) >> 12;
    }
    func_020613cc(a->mUnk_34, &a->mUnk_04, a->mUnk_3a, a->mUnk_1c, c, a->mUnk_2c, a->mUnk_30);
    if (a->mUnk_39 != 0) {
        if (a->mUnk_38 != 0) {
            if (p > 0) {
                e = a->mUnk_48 - ((p * (a->mUnk_48 - a->mUnk_47)) >> 12);
            } else {
                e = a->mUnk_48;
            }
        } else {
            e = a->mUnk_49;
        }
        if (a->mUnk_1c > 0x1000) {
            m = e;
        } else if (a->mUnk_1c < 0) {
            m = 0;
        } else {
            m = (s32) (((s64) e * a->mUnk_1c + 0x800) >> 12);
            if (m > e) {
                m = e;
            } else if (m < 0) {
                m = 0;
            }
        }
        if (a->mUnk_28 < 0x1000) {
            m = (m * a->mUnk_28) >> 12;
        }
        if (m > 0) {
            reg_G3_COLOR = a->mUnk_3a;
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

// non-matching: regs: the two adds of mUnk_12 and data_020e7b80 have the operands in the other order (adds r2, r1, r2)
void func_02060df4(Unk0205f2c4H *a) {
    s32 t;

    if (a->mUnk_1c != a->mUnk_24) {
        t = data_020e7b80 + a->mUnk_12;
        if (t > 0xffff) {
            a->mUnk_12 = 0;
        } else {
            a->mUnk_12 = t;
        }
        a->mUnk_14 = 0;
    }
    if (a->mUnk_14 != 0) {
        if (a->mUnk_1c == 0x1000) {
            a->mUnk_14--;
        }
    } else {
        t = data_020e7b80 + a->mUnk_12;
        if (t > 0xffff) {
            a->mUnk_12 = 0;
            a->mUnk_14 = data_020e7b70;
        } else {
            a->mUnk_12 = t;
        }
    }
    if (a->mUnk_1c > 0) {
        a->mUnk_2c = a->mUnk_2c + a->mUnk_3c;
        if (a->mUnk_2c > 0x80000) {
            a->mUnk_2c = a->mUnk_2c - 0x80000;
        } else if (a->mUnk_2c < -0x80000) {
            a->mUnk_2c = a->mUnk_2c + 0x80000;
        }
        a->mUnk_30 = a->mUnk_30 + a->mUnk_40;
        if (a->mUnk_30 > 0x80000) {
            a->mUnk_30 = a->mUnk_30 - 0x80000;
        } else if (a->mUnk_30 < -0x80000) {
            a->mUnk_30 = a->mUnk_30 + 0x80000;
        }
    }
}

void func_02060eb8(Unk0205f2c4H *a) {
    s32 s;

    if (a->mUnk_1c != a->mUnk_24) {
        a->mUnk_16++;
        if (a->mUnk_16 >= a->mUnk_18) {
            a->mUnk_1c = a->mUnk_24;
        } else {
            s = a->mUnk_20;
            a->mUnk_1c = s + (s32) (((s64) (a->mUnk_24 - s) * ((a->mUnk_16 << 12) / a->mUnk_18) + 0x800) >> 12);
            if (a->mUnk_1c > 0x1000) {
                a->mUnk_1c = 0x1000;
            } else if (a->mUnk_1c < 0) {
                a->mUnk_1c = 0;
            }
        }
    }
    if (a->mUnk_1c > 0 && a->mUnk_10 == 0) {
        func_02061f70(&a->mUnk_34->mUnk_0374, &a->mUnk_04, data_020e7ce0, 6);
        a->mUnk_10 = 1;
    }
}

void func_02060f48(Unk0205f2c4H *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0;
        a->mUnk_1c = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_1c;
        a->mUnk_24 = 0;
        a->mUnk_16 = 0;
        a->mUnk_18 = b;
    }
}

void func_02060f64(Unk0205f2c4H *a, s32 b) {
    if (b == 0) {
        a->mUnk_24 = 0x1000;
        a->mUnk_1c = a->mUnk_24;
    } else {
        a->mUnk_20 = a->mUnk_1c;
        a->mUnk_24 = 0x1000;
        a->mUnk_16 = 0;
        a->mUnk_18 = b;
    }
}

Unk0205f2c4H *func_02060f88(Unk0205f2c4H *a) {
    a->mUnk_00 = &data_020e7bf0;
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4H *func_02060fa0(Unk0205f2c4H *a) {
    a->mUnk_00 = &data_020e7bf0;
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    func_020b20cc(a);
    return a;
}

Unk0205f2c4H *func_02060fbc(Unk0205f2c4H *a) {
    a->mUnk_00 = &data_020e7bf0;
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f2c4H *func_02060fd4(Unk0205f2c4H *a, UnkStruct_020519cc *b) {
    a->mUnk_00 = &data_020e7bf0;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_34 = b;
    a->mUnk_1c = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0x1000;
    a->mUnk_2c = 0;
    a->mUnk_30 = 0;
    a->mUnk_12 = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = 0;
    a->mUnk_3a = 0x7fff;
    a->mUnk_3c = 0x13b;
    a->mUnk_40 = 0x13b;
    a->mUnk_44 = 30;
    a->mUnk_45 = 30;
    a->mUnk_46 = 30;
    a->mUnk_47 = 15;
    a->mUnk_48 = 25;
    a->mUnk_49 = 20;
    a->mUnk_38 = 0;
    a->mUnk_39 = 1;
    return a;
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

// non-matching: regs: the two adds of mUnk_18 and data_020e7b80 have the operands in the other order (adds r2, r1, r2)
void func_0206118c(Unk02061324B *a) {
    s32 t;
    s32 c;
    s32 e;
    s32 f;

    if (a->mUnk_14 != a->mUnk_24) {
        t = data_020e7b80 + a->mUnk_18;
        if (t > 0xffff) {
            a->mUnk_18 = 0;
        } else {
            a->mUnk_18 = t;
        }
        a->mUnk_1a = 0;
    }
    if (a->mUnk_1a != 0) {
        if (a->mUnk_14 == 0x1000) {
            a->mUnk_1a--;
        }
    } else {
        t = data_020e7b80 + a->mUnk_18;
        if (t > 0xffff) {
            a->mUnk_18 = 0;
            a->mUnk_1a = data_020e7b70;
        } else {
            a->mUnk_18 = t;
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
