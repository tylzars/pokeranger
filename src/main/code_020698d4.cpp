#include "main/code_020698d4.h"
#include "main/code_02067a20.h"
#include "main/code_02066ef0.h"
#include "main/code_0206e734.h"
#include "main/code_02007818.h"

#pragma thumb off

BOOL func_020698d4(Unk020698d4 *p, u32 q) {
    Unk020698d4_N *n = p->mUnk_0c;

    while (n != 0) {
        if (n->mUnk_339_0 == 1 && n->mUnk_33d >= q) {
            func_0206e29c(n);
            return 1;
        }
        n = n->mUnk_360;
    }
    return 0;
}

void func_02069928(Unk020698d4 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    Unk020698d4_N *n = p->mUnk_0c;

    while (n != 0) {
        if (n->mUnk_339_0 == 1) {
            s32 v = func_02007818(&n->mUnk_34c) ? n->mUnk_34c : 0;
            if (v == f) {
                s32 h = n->mUnk_2b6;
                if (h == a || h == b || h == c || h == d || h == e) {
                    func_0206e29c(n);
                }
            }
        }
        n = n->mUnk_360;
    }
}

// non-matching: size, frame: 12 bytes larger; the incoming r0, r2 and r3 are kept in fp, r8, r7; the 12-byte copy to
// the stack at +0x2c is three ldr/str pairs placed before the call setup, not an ldm/stm after the last call; the pool
// address loads come in another order
BOOL func_020699d0(s32 a, s32 b, Unk02003260A *c, Vec3 *d, Vec3 *e, s32 f, u16 g, Unk020698d4_Q *h, Unk020698d4_P *i) {
    Unk020f46b4B *t = func_020697ec(data_020f46b4, b);
    s32 m;
    s32 k;
    Unk020698d4_R r;

    func_020b11e8(t->mUnk_c_11 << 12, 100);
    switch (b) {
        case 1:
            k = 0x1000;
            m = 2;
            break;
        case 2:
            k = 0x800;
            m = 3;
            break;
        case 3:
            k = 0x1000;
            m = 3;
            break;
        case 4:
            k = 0x1000;
            m = 0;
            break;
        case 5:
            k = 0x2000;
            m = 2;
            break;
        case 6:
            k = 0x1000;
            m = 4;
            break;
        case 7:
            k = 0x1000;
            m = 1;
            break;
        case 8:
            k = 0x2000;
            m = 1;
            break;
        case 12:
            k = 0x1000;
            m = 5;
            break;
        case 14:
            k = 0x1000;
            m = 7;
            break;
        default:
            k = func_02069bec(t->mUnk_13_4);
            m = 4;
            break;
    }
    r.mUnk_08 = *d;
    func_02067214(&r, data_020f46b0, &r.mUnk_08, e, m, k, c, i->mUnk_04, g, t->mUnk_8_0, func_020b11c4(), f, h->mUnk_3a);
    if (r.mUnk_04 != 0) {
        h->mUnk_04 = r.mUnk_08.x;
        h->mUnk_08 = r.mUnk_08.y;
        h->mUnk_0c = r.mUnk_08.z;
        h->mUnk_10 = r.mUnk_04;
        h->mUnk_58 = a;
        func_02007830(&h->mUnk_50, c);
        h->mUnk_3a = i->mUnk_2c;
        h->mUnk_44 = i->mUnk_3e;
        h->mUnk_48 = 0;
        if (i->mUnk_3c != 0xffff) {
            func_0206e734(h, i);
        }
        return 1;
    }
    return 0;
}

s32 func_02069bec(s32 a) {
    switch (a) {
        case 4:
            return 0x800;
        case 5:
            return 0xc00;
        case 6:
            return 0x1000;
        case 7:
            return 0x1800;
        case 8:
            return 0x2000;
        default:
            return 0x1000;
    }
}
