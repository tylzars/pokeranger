#include "main/code_02058084.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"
#include "main/code_02057ffc.h"
#include "main/code_0204fef8.h"
#include "main/code_020585a8.h"
#include "main/code_020346f0.h"

#pragma thumb off

static inline s32 func_02058108_inline(Unk02058450E *a, u32 b) {
    if (a->mUnk_44 != 0) {
        return func_0205017c(a->mUnk_44, b);
    }
    if (data_020f44bc->mUnk_6f2c == 0) {
        return 0;
    }
    return func_0205017c(data_020f44bc->mUnk_6f2c, b);
}

s32 func_02058084(Unk02058450E *a, Vec3 *b) {
    u32 r = func_020583fc(a, b);
    if (a->mUnk_44 != 0) {
        return func_02050110(a->mUnk_44, r);
    }
    if (data_020f44bc->mUnk_6f2c == 0) {
        return 0;
    }
    return func_02050110(data_020f44bc->mUnk_6f2c, r);
}

s32 func_020580d0(Unk02058450E *a, Vec3 *b) {
    s32 c = func_02058108(a, b);
    if (c == 0) {
        return 0;
    }
    return c == func_02058154(a, b);
}

s32 func_02058108(Unk02058450E *a, Vec3 *b) {
    u32 r = func_020583fc(a, b);
    return func_02058108_inline(a, r);
}

// non-matching: regs, order: the three values live across the calls sit in r8, r7 and r4 where r7, r6 and r8 do; same
// instruction count
s32 func_02058154(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    s32 c = 0;
    u32 r = func_020583fc(a, b);
    s32 e = func_02058108_inline(a, r);
    Vec3 v = *b;
    s32 n = e / 8 + 1;
    s32 i;
    for (i = 0; i < n; i++) {
        if ((r & func_020583fc(a, &v)) == 0) {
            break;
        }
        c += 8;
        v.z -= 0x1000;
    }
    c -= 7 - ((b->z >> 9) & 7);
    if (c > e) {
        c = e;
    } else if (c < 0) {
        c = 0;
    }
    return c;
}

// non-matching: regs, order: the pointer at +0x354 is in lr, not r4; the halfword at +0x10 is loaded once into ip, not
// twice; stmfd {lr} and sub sp, sp, #4 in place of push {r4, lr}; 4 bytes larger
s32 func_02058244(void *a, Unk02003260C *b, Unk02058450D *c, Unk0204fc00B *d) {
    Unk02058450M *m = b->mUnk_354;
    s32 r = 0;
    if (m != 0) {
        if ((d->mUnk_10 & 0x8000) <= 0) {
            u16 *p = m->mUnk_00 + m->mUnk_04 * c->mUnk_04;
            p[c->mUnk_00] = d->mUnk_10;
            r = 1;
        }
    }
    return r;
}

// non-matching: size, frame: push {r4, r5, lr} and sub sp, sp, #4 in place of push {r4, lr}; the pointer at +0x354 is
// in r5, not lr; 8 bytes larger
void func_02058298(void *a, Unk02003260C *b, Unk02058450D *c, Unk0204fc00B *d) {
    Unk02058450M *m = b->mUnk_354;
    u16 *p;
    u16 *q;
    if (m == 0) {
        return;
    }
    p = m->mUnk_00 + m->mUnk_04 * c->mUnk_04 + c->mUnk_00;
    if (m != 0) {
        u16 e = *p;
        q = p;
        if ((e & 0x8000) > 0) {
            q = &b->mUnk_1ae8[e & 0x7fff].mUnk_10;
        }
    } else {
        q = 0;
    }
    d->mUnk_10 = *q;
    *p = (u16) (d - b->mUnk_1ae8) | 0x8000;
}

s32 func_02058338(Vec3 *a) {
    u16 *r = func_02057f00(a);
    if (r != 0) {
        return (*r & 0x7f00) >> 8;
    }
    return 0;
}

// non-matching: size, frame: sub sp, sp, #8 in place of #16; the two word stores of the 8-byte local at sp+0 are
// missing; 8 bytes smaller
s32 func_02058360(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    if (a->mUnk_44 != 0) {
        Unk02058450D d;
        Unk02058450D v;
        Unk02058450M *m;
        func_02057ffc(&v, a->mUnk_44, b);
        d = v;
        m = a->mUnk_44->mUnk_354;
        if (m != 0) {
            u16 *w = m->mUnk_00 + m->mUnk_04 * d.mUnk_04;
            return (w[d.mUnk_00] & 0x8000) > 0;
        }
        return 0;
    }
    return func_02057b8c(b);
}

s32 func_020583e8(void *a, Vec3 *b, s32 c) {
    return c & func_020583fc(a, b);
}

s32 func_020583fc(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    if (a->mUnk_44 != 0) {
        Unk02058450D d;
        Unk02058450D v;
        func_02057ffc(&v, a->mUnk_44, b);
        d = v;
        return func_02058450(a, &d);
    }
    return func_02057c68(b);
}
