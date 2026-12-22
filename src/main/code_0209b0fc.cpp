#include "main/code_0209b0fc.h"
#include "main/code_02003260.h"
#include "code_020c80ec.h"
#include "main/code_02007818.h"
#include "main/code_0209b2f0.h"

#pragma thumb on

Unk0209b244B *func_0209b2a4(Unk0209b1a4 *a, s32 b, Unk02003260A *c, u32 d) {
    Unk0209b244B *p = (Unk0209b244B *) func_0209b0fc(a, &a->mUnk_0c);
    if (p != 0) {
        func_02007830(&p->mUnk_154, c);
        p->mUnk_0c = d;
        func_0209b244(a, p, b);
        func_0209b108(a, a, (Unk0209b118 *) p);
    } else {
        func_020c80ec();
    }
    return p;
}

void func_0209b284(Unk0209b1a4 *a, Unk0209b118 *b) {
    func_0209b118(a, a, b);
    func_0209b108(a, &a->mUnk_0c, b);
}

#pragma thumb on

void func_0209b244(Unk0209b1a4 *a, Unk0209b244B *b, s32 c) {
    b->mUnk_1c = func_0209b1c8(a, c);
    b->mUnk_14 = b->mUnk_1c;
    b->mUnk_20 = func_0209b1b4(a, c);
    b->mUnk_28 = -1;
    b->mUnk_2c = -1;
    b->mUnk_30 = 30;
    b->mUnk_13c = -1;
    b->mUnk_150 = -1;
    b->mUnk_24 = 0;
}

#pragma thumb on

s32 func_0209b1e4(Unk0209b1a4 *a, s32 b) {
    Unk0209b244B *p = (Unk0209b244B *) a->mUnk_00;
    s32 i;
    for (i = 0; i < a->mUnk_08; i++) {
        if (p->mUnk_15c == b && func_0209b758(p) != 0) {
            return 1;
        }
        p = p->mUnk_04;
    }
    p = (Unk0209b244B *) a->mUnk_0c.mUnk_00;
    for (i = 0; i < a->mUnk_0c.mUnk_08; i++) {
        if (p->mUnk_15c == b && func_0209b758(p) != 0) {
            return 1;
        }
        p = p->mUnk_04;
    }
    return 0;
}

s32 func_0209b1dc(Unk0209b1a4 *a, s32 b) {
    return a->mUnk_24[b];
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u32 *func_0209b1c8(Unk0209b1a4 *a, s32 b) {
    u32 *r = 0;
    if (a->mUnk_1c != 0) {
        r = &a->mUnk_1c[b + 1]->mUnk_04;
    }
    return r;
}

u32 func_0209b1b4(Unk0209b1a4 *a, s32 b) {
    u32 r = 0;
    if (a->mUnk_1c != 0) {
        r = a->mUnk_1c[b + 1]->mUnk_00;
    }
    return r;
}

void func_0209b1a4(void *a, Unk0209b118 *b, Unk0209b118 *c) {
    c->mUnk_00 = b;
    c->mUnk_04 = b->mUnk_04;
    b->mUnk_04->mUnk_00 = c;
    b->mUnk_04 = c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

Unk0209b118 *func_0209b150(void *a, Unk0209b118B *b, Unk0209b118 *c, Unk0209b118 *d) {
    b->mUnk_08++;
    if (d == 0) {
        if (b->mUnk_04) {
            func_0209b1a4(a, b->mUnk_04, c);
        } else {
            c->mUnk_00 = c;
            c->mUnk_04 = c;
            b->mUnk_00 = c;
        }
        b->mUnk_04 = c;
        return b->mUnk_04;
    }
    if (c == 0) {
        if (b->mUnk_00) {
            func_0209b1a4(a, b->mUnk_00, d);
        } else {
            d->mUnk_00 = d;
            d->mUnk_04 = d;
            b->mUnk_04 = d;
        }
        b->mUnk_00 = d;
        return b->mUnk_00;
    }
    func_0209b1a4(a, c, d);
    return d;
}

#pragma thumb on

Unk0209b118 *func_0209b118(void *a, Unk0209b118B *b, Unk0209b118 *c) {
    b->mUnk_08 = b->mUnk_08 - 1;
    if (b->mUnk_08 != 0) {
        Unk0209b118 *p = b->mUnk_00;
        if (p == c) {
            b->mUnk_00 = p->mUnk_04;
        }
        p = b->mUnk_04;
        if (p == c) {
            b->mUnk_04 = p->mUnk_00;
        }
        c->mUnk_04->mUnk_00 = c->mUnk_00;
        c->mUnk_00->mUnk_04 = c->mUnk_04;
    } else {
        b->mUnk_00 = 0;
        b->mUnk_04 = 0;
    }
    return c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

Unk0209b118 *func_0209b108(void *a, Unk0209b118B *b, Unk0209b118 *c) {
    return func_0209b150(a, b, c, 0);
}

#pragma thumb on

Unk0209b118 *func_0209b0fc(void *a, Unk0209b118B *b) {
    return func_0209b118(a, b, b->mUnk_04);
}
