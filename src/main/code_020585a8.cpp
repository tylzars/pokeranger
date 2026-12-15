#include "main/code_020585a8.h"

#pragma thumb off

s32 func_020585a8(Unk02058450E *a, Unk02058450D *b) {
    Unk02058450A *p = a->mUnk_44;
    s32 v;
    if (p != 0) {
        Unk02058450M *m = p->mUnk_0354;
        s32 y = b->mUnk_04;
        s32 x = b->mUnk_00;
        Unk02058450D *d;
        if (m != 0 && x >= 0 && (u32) x < m->mUnk_04 && y >= 0 && (u32) y < m->mUnk_08) {
            u16 *r = m->mUnk_00 + m->mUnk_04 * y;
            u16 e = r[x];
            if ((e & 0x8000) > 0) {
                d = p->mUnk_1ae8[e & 0x7fff].mUnk_0c;
            } else {
                d = &m->mUnk_0c[e & 0xff];
            }
        } else {
            d = &p->mUnk_000c;
        }
        if (d != 0) {
            v = d->mUnk_00;
        } else {
            v = p->mUnk_000c.mUnk_00;
        }
    } else {
        v = 0;
    }
    return v;
}

// non-matching: size: the and with -0x1000 is computed once; the Abs result uses r3, not r0; 12 bytes smaller
s32 func_02058668(s32 a, s32 b) {
    s32 t = b - (b & -0x1000);
    if ((t < 0 ? -t : t) < 0x200) {
        if (t > 0) {
            b = (b & -0x1000) + 0x200;
        } else {
            b = (b & -0x1000) - 0x200;
        }
    }
    return b;
}
