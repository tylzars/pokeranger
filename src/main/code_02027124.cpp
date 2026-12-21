#include "main/code_02027124.h"
#include "main/code_0206450c.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "main/code_020021e8.h"
#include "main/code_02048acc.h"
#include "main/code_02022808.h"
#include "main/code_0206facc.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_0200568c.h"
#include "main/code_020147d4.h"
#include "main/code_020070c8.h"
#include "main/code_02026558.h"
#include "main/code_02026570.h"
#include "main/code_02064494.h"
#include "main/code_020b2bb8.h"
#include "main/code_020daa10.h"
#include "code_020d3510.h"

#pragma thumb on

static inline Vec3 func_02027124_inline(UnkStruct_020f44bc_2 *p) {
    Vec3 t;
    if (p) {
        return p->mUnk_19ec;
    }
    t.z = 0;
    t.y = 0;
    t.x = 0;
    return t;
}

Unk02022808::~Unk02022808() {
    if (mUnk_48) {
        func_020b20cc(mUnk_48);
    }
    func_02020550(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}
inline UnkStruct_02028c3c::~UnkStruct_02028c3c() {}

inline Unk02028004::~Unk02028004() {
    func_020b20b0(mUnk_18);
    func_020b20b0(mUnk_14);
    func_020b20b0(mUnk_10);
}

Unk02027124C::~Unk02027124C() {}

s32 func_02027668(Unk02022808 *a, s32 *b) {
    s32 d;
    s32 e;
    s32 f;
    s32 k;
    s32 g;
    s32 h;
    if (a->mUnk_1000 >= 0) {
        d = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_3c : 0;
        d -= (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_38 : 0;
        k = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_30 : 0;
        f = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_34 : 0;
        e = k - f;
        g = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_00;
        h = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_02;
        g = (g - 128) << 5;
        h = (96 - h) << 5;
        b[0] = FX_DivS32((g + (d >> 1)) << 8, d);
        b[1] = FX_DivS32((h + (e >> 1)) * 192, e);
        return 1;
    }
    return 0;
}

s32 func_020275ec(Unk02022808 *a, s32 *b) {
    s32 d;
    s32 e;
    s32 f;
    s32 k;
    s32 g;
    s32 h;
    if (a->mUnk_1000 >= 0) {
        d = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_3c : 0;
        d -= (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_38 : 0;
        k = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_30 : 0;
        f = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_34 : 0;
        e = k - f;
        g = (s16) a->mUnk_0400[0].mUnk_00;
        h = (s16) a->mUnk_0400[0].mUnk_02;
        g = (g - 128) << 5;
        h = (96 - h) << 5;
        b[0] = FX_DivS32((g + (d >> 1)) << 8, d);
        b[1] = FX_DivS32((h + (e >> 1)) * 192, e);
        return 1;
    }
    return 0;
}

Vec3 func_02027570(Unk02022808 *b) {
    Vec3 v;
    Vec3 w;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    func_020b1468(&w, v.x + ((b->mUnk_4c84 + 8) << 9), 0, v.z + ((b->mUnk_4c86 + 3) << 9));
    return w;
}

void func_020273bc(Unk02022808 *a, s32 b, s32 c, s32 d) {
    char v1[36];
    Unk02027124B *p;
    a->mUnk_e1f8 = b;
    a->mUnk_e1fc = c;
    a->mUnk_e204 = d;
    switch (b) {
        case 0:
            a->mUnk_e200 = 0;
            break;
        case 1:
            a->mUnk_e200 = c * 60;
            break;
        case 2:
            a->mUnk_e200 = c * 60;
            break;
        case 3:
            a->mUnk_e200 = c * 60;
            break;
        case 4:
            a->mUnk_e200 = c * 60;
            break;
        case 5:
            a->mUnk_e200 = c * 60;
            break;
        case 6:
            a->mUnk_e200 = c * 60;
            break;
        case 7:
            a->mUnk_e200 = c * 60;
            break;
        case 8:
            a->mUnk_e200 = c * 60;
            break;
        case 9:
            a->mUnk_e200 = c * 60;
            break;
        case 10:
            a->mUnk_e200 = c * 60;
            break;
        case 11:
            a->mUnk_e200 = c * 60;
            break;
        case 12:
            a->mUnk_e200 = c * 60;
            break;
        case 13:
            a->mUnk_e200 = c * 60;
            break;
        case 14:
            a->mUnk_e200 = c;
            break;
        case 15:
            a->mUnk_e200 = c * 60;
            break;
        case 16:
            a->mUnk_e200 = c;
            break;
        case 17:
            a->mUnk_e200 = c;
            break;
    }
    sprintf(v1, data_020e6414, data_020e3ec4[a->mUnk_e1f8]);
    p = (Unk02027124B *) a->mUnk_55cc.mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 |= 1;
    }
    func_02066aa8(&a->mUnk_55cc, v1);
    p = (Unk02027124B *) a->mUnk_55cc.mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 &= ~1;
    }
    a->mUnk_55cc.mUnk_2b8 = func_02066a98(&a->mUnk_55cc, data_020e6404);
    func_020070c8(&a->mUnk_55cc, a->mUnk_55cc.mUnk_2b8);
    a->mUnk_5888.mUnk_87 = data_020dc684[func_02026558(a)];
    s32 e = a->mUnk_e200;
    Unk020f4724B *q = data_020f4724->mUnk_09c;
    if (q) {
        q->vfunc_16(e);
    }
}

// non-matching: regs, order: the loop counter is r4 and the products land in r0 (muls r0, r7) vs counter r5 and muls
// r4, r0; the later temporaries r7, r5, r6 vs r4, r6, r7
void func_02027274(Unk02022808 *a, Vec3 *b) {
    Vec3 v;
    s16 c;
    s16 d;
    s32 j = 0;
    s32 i;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    c = (s16) ((((b->x - v.x - 0x100000) >> 9) - 128) << 5);
    d = (s16) ((((b->z - b->y - v.z - 0x60000) >> 9) - 96) << 5);
    for (i = 0; i < 24; i++) {
        s32 e;
        s32 f;
        s32 g;
        s32 h;
        Unk020b2bfc *p = &data_020f44bc->mUnk_04;
        s32 k = func_020b2bd4(p, 0x6488);
        Unk020b2bfc *q;
        if (k >= 0) {
            e = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= func_020b2bd4(p, 20) + 20;
        f = (e << 4) >> 16;
        q = &data_020f44bc->mUnk_04;
        h = func_020b2bd4(q, 0x6488);
        if (h < 0) {
            h = -h;
        }
        g = func_020b2bd4(q, 20);
        g = (data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * (g + 20) << 4) >> 16;
        if (func_02026608(a, 10, c, d, (s16) (f * 2), (s16) (g * 2), 60) == ~j) {
            break;
        }
    }
}

static inline s32 func_02027124_inline2(s32 g) {
    return g + 20;
}

// non-matching: regs, order: argument f converted by lsls/asrs into r0 and stored, g negated into r1 vs f stored from
// r6 and g converted into r1 after the negate: 4 words differ (first +0xf8)
void func_02027124(Unk02022808 *a, Vec3 *b) {
    Vec3 v;
    s16 c;
    s16 d;
    s32 j = 0;
    s32 i;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    c = (s16) ((b->x - v.x - 0x100000 >> 9) - 128 << 5);
    d = (s16) ((b->z - b->y - v.z - 0x60000 >> 9) - 96 << 5);
    for (i = 0; i < 24; i++) {
        s32 e;
        s32 f;
        s32 g;
        s32 h;
        Unk020b2bfc *p = &data_020f44bc->mUnk_04;
        s32 k = func_020b2bd4(p, 0x6488);
        Unk020b2bfc *q;
        if (k >= 0) {
            e = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= func_020b2bd4(p, 20) + 20;
        f = e << 4 >> 16;
        q = &data_020f44bc->mUnk_04;
        h = func_020b2bb8(q, 0x1922);
        h = (h < 0) ? (-h) : (h);
        g = func_020b2bd4(q, 20);
        g = (u32) (data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * func_02027124_inline2(g)) >> 12;
        g = (u32) (-g);
        if (func_02026608(a, 11, c, d, (s16) f, (s16) (g * 3), 60) == ~j) {
            break;
        }
    }
}
