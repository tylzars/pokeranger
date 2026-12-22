#include "main/code_020586a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"

#pragma thumb off

s32 func_0205880c(Unk02058450E *a, Unk02003260C *b) {
    a->mUnk_44 = b;
    return a->mUnk_44->mUnk_354 != 0;
}

s32 func_020587ec(void *p) {
    Unk02058450E *a = (Unk02058450E *) p;
    return func_0205880c(a, (Unk02003260C *) data_020f44bc->mUnk_6f2c);
}

void func_020587e8(void *a) {}

s32 func_020587d8(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    return func_01ffc280(a, b, 0);
}

s32 func_020587c8(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    return func_01ffc280(a, b, a->mUnk_08);
}

Unk02058450D func_02058774(Unk02058450E *a, Unk02058450D b) {
    Unk02058450D r;
    s32 c = b.mUnk_00;
    if ((c & 0x80000000) != 0) {
        c = 0;
    }
    r.mUnk_00 = c & a->mUnk_0c;
    r.mUnk_04 = b.mUnk_04 & a->mUnk_10;
    if (r.mUnk_04 != 0) {
        r.mUnk_00 = r.mUnk_00 | 0x94;
    }
    return r;
}

Unk02058450D func_020586a8(Unk02058450E *a, s32 b, s32 c) {
    Unk02058450D r;
    Unk02003260C *p = a->mUnk_44;
    if (p != 0) {
        Unk02058450M *m = p->mUnk_354;
        Unk02058450D *d;
        if (m != 0 && b >= 0 && (u32) b < m->mUnk_04 && c >= 0 && (u32) c < m->mUnk_08) {
            u16 *w = m->mUnk_00 + m->mUnk_04 * c;
            u16 e = w[b];
            if ((e & 0x8000) > 0) {
                d = p->mUnk_1ae8[e & 0x7fff].mUnk_0c;
            } else {
                d = &m->mUnk_0c[e & 0xff];
            }
        } else {
            d = &p->mUnk_0c;
        }
        if (d != 0) {
            return func_02058774(a, *d);
        }
    }
    r.mUnk_00 = 0;
    r.mUnk_04 = 0;
    return r;
}
