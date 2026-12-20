#include "ov002/code_0210b2c0.h"
#include "main/code_0201950c.h"
#include "main/code_02017b34.h"
#include "main/code_0201800c.h"
#include "main/code_020147d4.h"
#include "main/code_0209b2f0.h"
#include "main/code_0201c424.h"
#include "main/code_02095958.h"
#include "main/code_02047210.h"
#include "main/code_0201b854.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b5504.h"
#include "main/code_020b1064.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020a5df4.h"
#include "main/code_02070808.h"
#include "main/code_02097160.h"
#include "main/code_02096248.h"
#include "main/code_020200e8.h"
#include "main/code_020b6714.h"
#include "main/code_020b6508.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_02053f70.h"
#include "main/code_020346f0.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "ov002/code_020fb90c.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_02105fa8.h"
#include "main/code_0201b174.h"
#include "main/code_0201cf54.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b054.h"
#include "main/code_020b567c.h"
#include "main/code_0201a654.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201f8d4.h"
#include "main/code_02002708.h"
#include "main/code_02001184.h"
#include "main/code_0207107c.h"
#include "main/code_02006e80.h"

s32 func_ov002_0210c2a8(UnkStruct_0210b9d8 *a, s32 b, s32 c, s32 d, s32 e) {
    a->mUnk_bf98 = b;
    switch (b) {
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            a->mUnk_bf9c = c;
            a->mUnk_bfa0 = d;
            break;
        case 10:
        case 11:
            a->mUnk_bf9cB[0] = c;
            a->mUnk_bf9cB[1] = d;
            a->mUnk_bfa0B = e != 0 ? 1 : 0;
            break;
    }
    return 1;
}

void func_ov002_0210c0f4(UnkStruct_0210b9d8 *a) {
    u8 r;
    if (a->mUnk_bf94 != 0) {
        a->mUnk_bf94--;
        return;
    }
    if (a->mUnk_bf98 == 0) {
        return;
    }
    r = 0;
    switch (a->mUnk_bf98) {
        case 5:
            func_02070a8c(data_020f4724, 4, a->mUnk_bf9c, a->mUnk_bfa0, 0);
            r = 1;
            break;
        case 6:
            func_02070a8c(data_020f4724, 4, a->mUnk_bf9c, a->mUnk_bfa0, 1);
            r = 1;
            break;
        case 7:
            func_02070a8c(data_020f4724, 3, a->mUnk_bf9c, a->mUnk_bfa0, 0);
            r = 1;
            break;
        case 8:
            func_02070a8c(data_020f4724, 5, a->mUnk_bf9c, a->mUnk_bfa0, 0);
            r = 1;
            break;
        case 1:
        case 9:
            func_02070950(data_020f4724);
            r = 1;
            break;
        case 3:
            func_02070aac(data_020f4724, 2, 0x80, 0x60, 0);
            r = 1;
            break;
        case 10:
            if (a->mUnk_bfa0B != 0) {
                r = 1;
            }
            func_02070aac(data_020f4724, 1, a->mUnk_bf9cB[0], a->mUnk_bf9cB[1], r);
            r = 1;
            break;
        case 11:
            func_02070aac(data_020f4724, 10, a->mUnk_bf9cB[0], a->mUnk_bf9cB[1], 0);
            r = 1;
            break;
        case 2: {
            s32 y = a->mUnk_bfa0;
            s32 x = a->mUnk_bf9c;
            Unk020f4724B *p = data_020f4724->mUnk_09c;
            if (p != 0) {
                p->vfunc_20(x, y);
            }
            s32 g = data_ov002_0210c520;
            s32 h = data_ov002_0210caa8;
            UnkStruct_020f18c8 *d = data_020f18c8;
            if (h == 0) {
                d->mUnk_14607 = 0;
                d->mUnk_14606 = g;
            } else {
                d->mUnk_14607 = h;
                d->mUnk_14608 = g;
            }
            break;
        }
    }
    a->mUnk_bf98 = 0;
    a->mUnk_bf94 = 20;
    if (r != 0) {
        s32 g = data_ov002_0210c524;
        s32 h = data_ov002_0210c528;
        UnkStruct_020f18c8 *d = data_020f18c8;
        if (h == 0) {
            d->mUnk_14607 = 0;
            d->mUnk_14606 = g;
        } else {
            d->mUnk_14607 = h;
            d->mUnk_14608 = g;
        }
    }
}

s32 func_ov002_0210c0d4(UnkStruct_0210b9d8 *a) {
    if (a->mUnk_bf94 == 0 && a->mUnk_bf98 == 0) {
        return 1;
    }
    return 0;
}

void func_ov002_0210c0a4() {
    if (data_020f44cc != 0) {
        data_020f44cc->func_02053f70();
    }
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

UnkStruct_0210be30::UnkStruct_0210be30() {
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 3);
    func_0201f114(&(Unk0201f034 &) *this, 12);
    func_0201f094(&(Unk0201f034 &) *this, 32);
    func_0201f0f4(&(Unk0201f034 &) *this, 16);
    func_0201f0d4(&(Unk0201f034 &) *this, 64);
    func_020b6674(data_020f5008, 0x27, 1, 5, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_02020114(this, 31);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    func_020b6714(data_020f5008, 0x55, 2);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 8, 16, 16);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 12, 16, 16);
    func_020b65b4(data_020f5008, 0x49, 0, 0, 0, 2, 0);
    func_020b6714(data_020f5008, 0x56, 1);
    func_020b6618(data_020f5008, 0x4c, 2, 0, 1, 4);
    func_020b6714(data_020f5008, 0x57, 1);
    func_020b6618(data_020f5008, 0x52, 2, 0, 5, 8);
    func_020b6714(data_020f5008, 0x58, 2);
    func_020b5600((Unk020b5504 *) data_020f5004, 0x40000, 0x4000);
    func_0201ca90(data_020f18bc, 0, 0, 0x8000, 0x10000, 0x10000, 0x20000, 0x20000, 0x40000, 0, 0x8000, 0, 0x8000, 0,
                  0x8000, 0, 0x8000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov002_0210c0a4);
    func_0201f074(&(Unk0201f034 &) *this, 128);
    func_0201f054(&(Unk0201f034 &) *this, 256);
    GXS_SetGraphicsMode(0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1700;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0xc00;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4d00;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0xf00;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

UnkStruct_0210b9d8::UnkStruct_0210b9d8()
    : mUnk_00d0(0), mUnk_b974(0), mUnk_b980(-0x10000), mUnk_b984(-0x10000), mUnk_b988(-0x10000), mUnk_b98c(0),
      mUnk_b98d(0), mUnk_b98e(0), mUnk_b98f(0), mUnk_b998(0), mUnk_b999(0), mUnk_b99a(1), mUnk_b99b(0), mUnk_b99c(0),
      mUnk_b99d(0), mUnk_b99e(0), mUnk_b99f(0), mUnk_b9a0(0), mUnk_b9a2(0), mUnk_b9a6(0), mUnk_b9b0(0), mUnk_b38c(0) {
    s32 *q = &data_020f18ac->mUnk_7448;
    Unk020f4724 *p;
    q[0] = q[6];
    q[1] = q[7];
    p = (Unk020f4724 *) func_020b2118(0x2e0);
    if (p != 0) {
        p = func_0207132c(p);
    }
    mUnk_bfa8 = p;
    func_02015834(&data_020f18ac->mUnk_60dc[0]);
    mUnk_bf98 = 0;
    mUnk_bf94 = 0;
    func_020972dc(&mUnk_7ce0);
    mUnk_bfa4[0] = 0;
    func_020a5f58(data_020f4fb4, 0);
    data_020f1908 = 1;
    data_020f1904 = 1;
    mUnk_bf90 = 1;
}

UnkStruct_0210b9d8::~UnkStruct_0210b9d8() {
    Unk0201c78c *p;
    if (mUnk_bfa8 != 0) {
        mUnk_bfa8->func_v1();
    }
    p = mUnk_00d0;
    if (p != 0) {
        if (p != 0) {
            func_0201c760(p);
            func_020b20cc(p);
        }
    }
    func_0201b8c0((Unk0201b174 *) data_020f18b4);
    func_ov002_0210b530(this);
    func_020644b8(func_02064494());
    func_020b55d0((Unk020b5504 *) data_020f5004);
    func_020b1074(1, 0);
    data_020f1908 = 0;
    data_020f1904 = 0;
}

UnkStruct_02047104::~UnkStruct_02047104() {
    ((UnkStruct_02066b4c *) mUnk_320)->UnkStruct_02066b4c::~UnkStruct_02066b4c();
    ((UnkStruct_02066b4c *) mUnk_68)->UnkStruct_02066b4c::~UnkStruct_02066b4c();
}

// non-matching: regs: the zero constant in r2 vs r1; the pointer loaded from data_020f18b4 in r0 vs r2; the pool
// constant in r1 vs r0; the multiply by 100 as muls r1, r0 vs muls r0, r1; the loaded value at +0x24 in r2 vs r1;
// 11 words differ (first +0x14)
void func_ov002_0210b8cc(UnkStruct_0210b9d8 *a, Unk02014c24 *b) {
    Unk020fb90c *p = a->mUnk_bfa4[data_020f18ac->mUnk_56e4];
    s32 v = 0;
    s32 i;
    s16 w;
    Unk020f18b4 *d;
    b->mUnk_0003 = 0;
    d = data_020f18b4;
    w = d->mUnk_000;
    if (w >= 0x1000) {
        i = w - 0x1000;
        if (i < 0) {
            i = 0;
        }
        v = *(s32 *) (d->mUnk_144 + i * 100 + 0x24);
    }
    if (v > 0) {
        b->mUnk_0004 = v;
        b->mUnk_0008 = 0;
    } else {
        b->mUnk_0004 = 0;
        b->mUnk_0008 = p->mUnk_1c->mUnk_1a68->mUnk_04;
    }
    b->mUnk_150c.mUnk_00 = 1;
    b->mUnk_150c.mUnk_04 = a->mUnk_b980;
    b->mUnk_150c.mUnk_08 = a->mUnk_b984;
    b->mUnk_150c.mUnk_0c = a->mUnk_b988;
    b->mUnk_150c.mUnk_01 = a->mUnk_b99a;
    func_ov002_021067f8(a->mUnk_bfa4[0], (Unk020519ccB *) b);
    if (a->mUnk_00d0 != 0) {
        func_0201c69c(a->mUnk_00d0, b);
    }
    func_020959c8(&a->mUnk_00e4, (Unk02095958 *) b);
    func_02047900(&a->mUnk_0910, (u8 *) b);
}

// non-matching: size, frame: sub sp #4 vs #20; no store of the three fields to the stack at sp+8, sp+12, sp+13 vs three
// stores and three reloads; 4 bytes smaller
void func_ov002_0210b870(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    Unk0210b870B s;
    Unk0210b870B *t = &s;
    data_020f18b4->mUnk_002 = b;
    t->mUnk_08 = 0;
    t->mUnk_0d = 0;
    t->mUnk_0c = 0;
    data_020f18ac->mUnk_741c = b;
    data_020f18ac->mUnk_7420 = c;
    data_020f18ac->mUnk_7424 = t->mUnk_08;
    data_020f18ac->mUnk_7428 = t->mUnk_0c;
    data_020f18ac->mUnk_7429 = t->mUnk_0d;
    a->mUnk_bf90 = 1;
}

void func_ov002_0210b854(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    a->mUnk_b978 = b;
    a->mUnk_b97c = c;
    a->mUnk_bf90 = 2;
}

void func_ov002_0210b7a8(UnkStruct_0210b9d8 *a, s32 b) {
    s32 n;
    s32 i;
    UnkStruct_02007bc4 *g;
    a->func_v68(b, 0, 0);
    a->func_v70(b, 0, 0, 0);
    a->func_v72(b, 0, 0);
    a->func_v74(b, 0);
    a->func_v33(b, 0);
    n = data_020f18ac->mUnk_60dc[b].mUnk_20;
    for (i = 0; i < n; i++) {
        g = func_02017b74(&data_020f18ac->mUnk_60dc[b], i);
        if (g != 0) {
            g->mUnk_46c = 0;
        }
    }
}

void func_ov002_0210b710(UnkStruct_0210b9d8 *a) {
    s16 v = data_020f18b4->mUnk_000;
    u16 n;
    Unk020194b0 *q;
    if (v == -1) {
        v = 0;
    }
    n = data_020f18ac->mUnk_56e4;
    a->mUnk_b988 = -0x10000;
    func_ov002_0210b7a8(a, n);
    q = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[n]];
    if (v > 0x1000) {
        q->mUnk_7cc[v - 0x1000].mUnk_00 = 5;
        if (v > 0x1000) {
            q->mUnk_7cc[v - 0x1000].mUnk_01 = 1;
            func_0201950c(q);
        }
        func_0201950c(q);
    }
}

void func_ov002_0210b6f4(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    a->func_v3();
    a->func_v2(b, c);
}

void func_ov002_0210b6a0(UnkStruct_0210b9d8 *a, s32 b, s32 c) {
    u16 n = data_020f18ac->mUnk_56e4;
    a->func_v3();
    a->func_v16(n, b, c, 0);
    func_ov002_0210b4f8(a);
    data_020f18b4->mUnk_002 = -1;
    func_ov002_0210b854(a, n, b);
}

// non-matching: regs: the first loaded halfword in r5 vs r4; the signed halfword in r4 vs r5; the compares at +0x18,
// +0x20, +0x26, +0x42, +0x52: r4 vs r5; the subs at +0x46 and the adds at +0x6c: r4 vs r5; the lsls at +0x32 and +0x74:
// r5 vs r4; 12 words differ (first +0xc)
void func_ov002_0210b5e0(UnkStruct_0210b9d8 *a) {
    u16 n = data_020f18ac->mUnk_56e4;
    s16 v = data_020f18b4->mUnk_000;
    Unk020194b0 *q;
    Unk020fb90c *p;
    if (v == -1) {
        v = 0;
    }
    if (v >= 0x1039 && v <= 0x103f) {
        q = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[n]];
        if (v > 0x1000) {
            q->mUnk_7cc[v - 0x1000].mUnk_00 = 5;
            if (v > 0x1000) {
                q->mUnk_7cc[v - 0x1000].mUnk_01 = 1;
                func_0201950c(q);
            }
            func_0201950c(q);
        }
        func_020154bc(data_020f18ac, v, 0);
    }
    p = a->mUnk_bfa4[n];
    if (p != 0) {
        p->mUnk_5f1 = 1;
    }
}

void func_ov002_0210b598(UnkStruct_0210b9d8 *a) {
    s32 i;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        a->mUnk_bfa4[i] = new Unk020fb90c((u8) i, a);
    }
}

void func_ov002_0210b55c(UnkStruct_0210b9d8 *a, Unk02014c24 *b) {
    s32 i;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (a->mUnk_bfa4[i] != 0) {
            func_ov002_021065e0(a->mUnk_bfa4[i], (Unk020519ccB *) b);
        }
    }
}

void func_ov002_0210b530(UnkStruct_0210b9d8 *a) {
    Unk020fb90c **s = &a->mUnk_bfa4[0];
    Unk020fb90c *p = *s;
    if (p != 0) {
        delete p;
    }
    *s = 0;
}

void func_ov002_0210b4f8(UnkStruct_0210b9d8 *a) {
    s32 i;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (a->mUnk_bfa4[i] != 0) {
            func_ov002_02106564(a->mUnk_bfa4[i]);
        }
    }
}

void func_ov002_0210b4c0(UnkStruct_0210b9d8 *a) {
    s32 i;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (a->mUnk_bfa4[i] != 0) {
            func_ov002_0210655c(a->mUnk_bfa4[i]);
        }
    }
}

s32 func_ov002_0210b404(UnkStruct_0210b9d8 *a, s32 b, Vec3 *c, Unk0210b404B *d) {
    Unk020fb90c **s = &a->mUnk_bfa4[b];
    s32 v;
    s32 t;
    if (*s != 0 && (*s)->mUnk_0d == 0 && func_ov002_02100084(*s) == 0 && (*s)->mUnk_10 == 0) {
        v = (*s)->mUnk_638;
        if (v > 0 && d != 0) {
            t = d->func_v4();
            if (t == 0x9f || t == 0xa1 || t == 0xa0 || t == 0x6d || t == 6 || t == 0xa8 || t == 0xba || t == 0xdf ||
                t == 0xe0 || t == 0xe1 || t == 0x15 || t == 0x1d) {
                t = 1;
            } else {
                t = 0;
            }
            if (t != 0) {
                data_020f18c8->vfunc_112(b, v, 0, 0);
                return 0;
            }
        }
        func_ov002_020ffe4c(*s, c, d, 0);
        return 1;
    }
    return 0;
}

s32 func_ov002_0210b3c8(UnkStruct_0210b9d8 *a, s32 b, Vec3 *c, Unk0210b404B *d) {
    Unk020fb90c **s = &a->mUnk_bfa4[b];
    if (*s != 0 && (*s)->mUnk_0d == 0 && func_ov002_02100084(*s) == 0) {
        func_ov002_020ffe4c(*s, c, d, 1);
        return 1;
    }
    return 0;
}

s32 func_ov002_0210b3a0(UnkStruct_0210b9d8 *a, Unk02092d04E *b) {
    Unk020fb90c *p = a->mUnk_bfa4[b->mUnk_00];
    if (p != 0) {
        func_ov002_020ffd24(p, b, 1);
        return 1;
    }
    return 0;
}

s32 func_ov002_0210b37c(UnkStruct_0210b9d8 *a, Unk020fb90cC *b) {
    Unk020fb90c *p = a->mUnk_bfa4[b->mUnk_00];
    if (p != 0) {
        func_ov002_020fbbd4(p, b);
        return 1;
    }
    return 0;
}

s32 func_ov002_0210b364(void *a, s32 b, s32 c, Unk02003260A *d) {
    return func_0209b2f0((Unk0209b1a4 *) data_020f475c, c, b, d);
}

void func_ov002_0210b338(UnkStruct_0210b9d8 *a, s32 b, s32 c, Unk02003260A *d, u8 e) {
    Unk020fb90c *p = a->mUnk_bfa4[b];
    if (p != 0) {
        p->func_ov002_020fb898(c, d, e);
    }
}

void func_ov002_0210b31c(UnkStruct_0210b9d8 *a, s32 b) {
    Unk020fb90c *p = a->mUnk_bfa4[b];
    if (p != 0) {
        ((UnkStruct_020fb778 *) p)->func_ov002_020fb778();
    }
}

s32 func_ov002_0210b2fc(UnkStruct_0210b9d8 *a, s32 b) {
    Unk020fb90c *p = a->mUnk_bfa4[b];
    if (p != 0) {
        return p->func_ov002_020fb128();
    }
    return 0;
}

void func_ov002_0210b2c0() {
    s32 n = data_020f18ac->mUnk_56e2;
    s32 i;
    for (i = 0; i < n; i++) {
        func_02018280(&data_020f18ac->mUnk_60dc[i]);
    }
}
