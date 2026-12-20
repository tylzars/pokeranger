#include "main/code_020aef18.h"
#include "main/code_020ad118.h"
#include "main/code_020ac3ac.h"
#include "main/code_020ab8ac.h"
#include "main/code_020a9470.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_0200140c.h"
#include "main/code_02001af4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_020b132c.h"
#include "main/code_02074ad4.h"
#include "main/code_02096248.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206e888.h"
#include "main/code_0206a390.h"
#include "main/code_020077e0.h"
#include "main/code_02040018.h"
#include "main/code_02007818.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"

#pragma thumb on

void func_020af5cc(Unk020af558A *a, Unk02003260A *b, u32 c) {
    u32 i;
    s32 d;
    Unk0206a318C e;
    Unk0206a318B *f;
    Unk020af558B *g;
    s32 h;
    s32 j;
    s32 k;
    if (c > 20) {
        c = 20;
    }
    func_020af558(a);
    a->mUnk_bc = c;
    a->mUnk_be = 0x10000 / c;
    func_02007830(&a->mUnk_a0, b);
    i = 0;
    a->mUnk_b8 = i;
    a->mUnk_c0 = i;
    d = 0;
    h = 0;
    j = 0;
    k = 0;
    for (; i < c; i++) {
        f = func_0206a390(&func_0200780c(&a->mUnk_a0)->mUnk_19b0, 0x132, 0, 0, 0, 0, 0xffff, d, d, 6);
        func_0206f048(&e, f);
        g = &a->mUnk_00[i];
        g->mUnk_00 = e;
        func_0206e8b8(g, h);
        func_0206e928(&g->mUnk_00_b, j);
        func_0206e8b8(g, k);
    }
}

s32 func_020af59c(Unk020af558A *a) {
    s16 b = a->mUnk_bc;
    if (b == 0) {
        return 1;
    }
    if (a->mUnk_b8 >= a->mUnk_c0 + 100 + (b - 1) * 10) {
        return 1;
    }
    return 0;
}

s32 func_020af57c(Unk020af558A *a) {
    if (func_020af59c(a)) {
        return 1;
    }
    if (a->mUnk_b8 >= 60) {
        return 1;
    }
    return 0;
}

void func_020af558(Unk020af558A *a) {
    u32 i;
    Unk020af558B *b;
    for (i = 0; i < 20; i++) {
        b = &a->mUnk_00[i];
        if (func_0206efd8(&b->mUnk_00_b)) {
            func_0206e858(&b->mUnk_00_c);
        }
    }
}

void func_020af51c(Unk020a9b4cA *a, u32 b, Unk020a9b4cG c) {
    Unk020a9b4cB **d;
    if (b > 0x3fffffff) {
        func_020af4c8();
    }
    d = (Unk020a9b4cB **) func_020b2118(b * 4);
    if (d == 0) {
        func_020d35ac(data_020ef56c, data_020ef530);
        func_020d2c84();
    }
    a->mUnk_00 = d;
    a->mUnk_08 = b;
}

Unk020a9b4cA *func_020af4f4(Unk020a9b4cA *a) {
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

Unk020a9b4cA *func_020af4e4(Unk020a9b4cA *a) {
    a->mUnk_04 = 0;
    func_020af4f4(a);
    return a;
}

void func_020af4c8() {
    func_020d35ac(data_020ef56c, data_020ef51c);
    func_020d2c84();
}

void func_020af48c(Unk020a9b4cA *a, u32 b, Unk020a9b4cG c) {
    Unk020a9b4cB **d;
    if (b > 0x3fffffff) {
        func_020af4c8();
    }
    d = (Unk020a9b4cB **) func_020b2118(b * 4);
    if (d == 0) {
        func_020d35ac(data_020ef56c, data_020ef530);
        func_020d2c84();
    }
    a->mUnk_00 = d;
    a->mUnk_08 = b;
}

u32 func_020af418(Unk020a9b4cA *a, u32 b) {
    u32 c = a->mUnk_08;
    u32 d;
    u32 f;
    u32 *e;
    if (b > 0x3fffffff - c) {
        func_020af4c8();
    }
    if (c < 0x15555555) {
        d = (c + 1) * 3 / 5;
        e = d < b ? &b : &d;
        return c + *e;
    }
    if (c < 0x2aaaaaaa) {
        f = (c + 1) >> 1;
        e = f < b ? &b : &f;
        return c + *e;
    }
    return 0x3fffffff;
}

// non-matching: size: the vector zero stores go to sp+20..28 where they go to sp+12..20; the store of the address of
// the word at +8 and the store of zero at sp+24 and sp+28 are not made; 4 bytes smaller
void func_020af32c(Unk020a9b4cA *a, u32 b, Unk020a9b4cB **c) {
    Unk020a9b4cB **d;
    Unk020a9b4cA e;
    u32 *f;
    u32 g;
    u32 h;
    u32 i;
    u32 j;
    Unk020a9b4cB **k;
    Unk020a9b4cB **l;
    u8 m[8];
    Unk020a9b4cG t;
    e.mUnk_00 = 0;
    e.mUnk_04 = 0;
    e.mUnk_08 = 0;
    f = &a->mUnk_08;
    g = 0;
    h = func_020af418(a, a->mUnk_04 + b - a->mUnk_08);
    t = *(Unk020a9b4cG *) func_020d93b4(&m[0], 1);
    func_020af51c(&e, h, t);
    g = a->mUnk_04;
    func_020d93b4(&m[1], 1);
    d = e.mUnk_00 + g + e.mUnk_04;
    for (i = b; i != 0; i--) {
        *d++ = *c;
    }
    e.mUnk_04 += b;
    k = a->mUnk_00;
    l = k + a->mUnk_04;
    func_020d93b4(&m[2], 1);
    j = l - k;
    g -= j;
    func_020d3440(e.mUnk_00 + g, k, j * 4);
    e.mUnk_04 += j;
    func_020d93b4(&m[3], 1);
    a->mUnk_04 = 0;
    {
        u32 n = a->mUnk_08;
        a->mUnk_08 = e.mUnk_08;
        e.mUnk_08 = n;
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

Unk020a9b4cA *func_020af304(Unk020a9b4cA *a) {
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

// non-matching: size: the swap of the word at +8 uses [r7, #12] directly (ldr r0, [r7, #12]; str r1, [r7, #12]) where
// an address register is built (adds r2, r7, #0; adds r2, #12; ldr r0, [r2, #0]; str r1, [r2, #0]); 4 bytes smaller
void func_020af26c(Unk020a9b4cA *a, u32 b) {
    Unk020a9b4cA c;
    Unk020a9b4cB **d;
    Unk020a9b4cB **e;
    u32 f;
    u8 g[4];
    c.mUnk_00 = 0;
    c.mUnk_04 = 0;
    c.mUnk_08 = 0;
    func_020af48c(&c, b, *(Unk020a9b4cG *) func_020d93b4(&g[0], 1));
    d = a->mUnk_00;
    e = d + a->mUnk_04;
    func_020d93b4(&g[1], 1);
    f = e - d;
    func_020d3440(c.mUnk_00 + c.mUnk_04, d, f * 4);
    c.mUnk_04 += f;
    func_020d93b4(&g[2], 1);
    a->mUnk_04 = 0;
    {
        u32 h = a->mUnk_08;
        a->mUnk_08 = c.mUnk_08;
        c.mUnk_08 = h;
    }
    {
        Unk020a9b4cB **h = a->mUnk_00;
        a->mUnk_00 = c.mUnk_00;
        c.mUnk_00 = h;
    }
    {
        u32 h = a->mUnk_04;
        a->mUnk_04 = c.mUnk_04;
        c.mUnk_04 = h;
    }
    func_020af304(&c);
}

void func_020af244(Unk020a9b4cA *a, Unk020a9b4cB **b, Unk020a9b4cG c) {
    u8 e;
    func_020d93b4(&e, 1);
    func_020af418(a, 1);
    func_020af32c(a, 1, b);
}

Unk020a9b4cA *func_020af21c(Unk020a9b4cA *a) {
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

s32 func_020af1f8(s32 a, s32 b, s32 c) {
    s32 d = b - a;
    return a + MUL_FIXED12_ROUNDED(d, c);
}

s32 func_020af1e4(Unk020a9b4cC *a, u32 b, Vec3 *c) {
    c->z = a->mUnk_08;
    if (b >= a->mUnk_04) {
        return 1;
    }
    return 0;
}

s32 func_020af1d0(Unk020a9b4cD *a, u32 b, Vec3 *c) {
    data_020f4fc0 = data_020f4fc4;
    return 1;
}

UnkStruct_020aeccc::~UnkStruct_020aeccc() {}

void func_020af0d0(Unk020aef18B *a) {
    Unk020aef18D *p;
    Unk020a9b4cB **v1;
    Unk020a9b4cB **e;
    UnkStruct_020f1878 *q;
    s32 c;
    s32 d;
    s32 f;
    if (a->mUnk_ac.mUnk_00 == a->mUnk_a0.mUnk_00 + a->mUnk_a0.mUnk_04) {
        return;
    }
    data_020f4fc4 = a->mUnk_54;
    p = &a->mUnk_ac;
    for (;;) {
        v1 = a->mUnk_ac.mUnk_00;
        if (((Unk020aef18F *) (*v1)->mUnk_00)[0](*v1, a->mUnk_58++, &a->mUnk_5c) == 0) {
            break;
        }
        e = a->mUnk_a0.mUnk_00 + a->mUnk_a0.mUnk_04;
        p->mUnk_00++;
        if (a->mUnk_ac.mUnk_00 == e) {
            return;
        }
        a->mUnk_58 = 0;
    }
    a->mUnk_54++;
    c = a->mUnk_5c.z == 0 ? 0x4000 : 0;
    f = a->mUnk_5c.y;
    q = data_020f1878;
    q->mUnk_b2[0] = a->mUnk_5c.x;
    q->mUnk_b2[1] = f;
    q->mUnk_b2[2] = c;
    func_02029f10(a, data_020f1878->mUnk_54.mUnk_02, data_020f1878->mUnk_54.mUnk_04);
    d = (func_02001af8(&data_020f1878->mUnk_54) & 0x4000) != 0 ? 1 : 0;
    func_0202a148(a, d);
    func_02029f5c(a, a->mUnk_5c.z == 2 ? 1 : 0);
}

static inline Unk020aef18D func_020aed20_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00;
    return r;
}

static inline Unk020aef18D func_020aed14_inline(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00 + a->mUnk_04;
    return r;
}

static inline void func_020aef80_inline(Unk020aef18D a, Unk020aef18D b) {
    for (; a.mUnk_00 != b.mUnk_00; a.mUnk_00++) {
        func_020b20cc(*a.mUnk_00);
    }
}

void func_020aef80(Unk020aef18B *a, s32 b) {
    u8 e[2];
    u32 i;
    func_020d93b4(&e[0], 1);
    func_020aef80_inline(func_020aed20_inline(&a->mUnk_a0), func_020aed14_inline(&a->mUnk_a0));
    i = a->mUnk_a0.mUnk_04;
    func_020d93b4(&e[1], 1);
    a->mUnk_a0.mUnk_04 = a->mUnk_a0.mUnk_04 - i;
    Unk020aef18E g(OFFSET_PTR(u8, a, 0x68));
    a->mUnk_58 = 0;
    a->mUnk_54 = a->mUnk_58;
    a->mUnk_ac.mUnk_00 = a->mUnk_a0.mUnk_00;
    switch (b) {
        case 0:
            func_020ad118(a, &a->mUnk_a0);
            break;
        case 1:
            func_020ac3ac(a, &a->mUnk_a0);
            break;
        case 10:
            func_020ab8ac(a, &a->mUnk_a0);
            break;
        case 11:
            func_020a9b4c(a, &a->mUnk_a0);
            break;
        case 21:
            func_020a9a04(a, &a->mUnk_a0);
            break;
        case 22:
            func_020a98b0(a, &a->mUnk_a0);
            break;
        case 23:
            func_020a97cc(a, &a->mUnk_a0);
            break;
        case 24:
            func_020a9620(a, &a->mUnk_a0);
            break;
        case 25:
            func_020a9470(a, &a->mUnk_a0);
            break;
    }
}

UnkStruct_020aeccc::UnkStruct_020aeccc() : UnkStruct_02029434(0, 0) {
    Vec3 v;
    func_02029390(data_020ef55c);
    mUnk_50 = func_02029380(data_020ef54c);
    func_0202a088(this, (s32) mUnk_50, 0, 1);
    func_020b1468(&v, 64, 64, 0x800);
    func_02029efc(this, &v);
}

void func_020aef18(Vec3 *a) {
    a->x = 0;
    a->y = 0;
    a->z = 2;
}
