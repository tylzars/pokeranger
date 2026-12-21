#include "main/code_0208eb20.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eac8.h"
#include "main/code_0208f0e8.h"
#include "main/code_0208f5ec.h"
#include "main/code_0208f724.h"
#include "main/code_0208f75c.h"
#include "main/code_0208f7d4.h"
#include "main/code_0208f7e8.h"
#include "main/code_0208f830.h"
#include "main/code_0208f878.h"
#include "main/code_0208fbcc.h"
#include "main/code_0208fbf8.h"
#include "main/code_020878ac.h"
#include "main/code_020d93b4.h"

#pragma thumb on

static inline Unk0208eb20B *func_0208eb20_inline(s32 i) {
    return (Unk0208eb20B *) &data_020ea804[i];
}

// non-matching: frame, regs, order: the element address of data_020ea804 loaded from the pool vs formed with movs #12,
// movs #32, muls and adds and kept in r6; the lsls and asrs by 24 of the first loop counter vs none; 18 words differ
// (first +0x4)
void func_0208eb20(UnkStruct_0208eebc *a, s32 b) {
    u8 c[3];
    u8 d = 0;
    s8 i;
    s32 f;
    s32 g;
    s32 h;
    u8 j;
    Unk0208eb20B *k;
    s32 l;
    u8 m;
    func_020d93b4(c, 3);
    for (i = 0; i < 4; i++) {
        if (b != data_020e85c0[i * 2]) {
            c[d++] = *(data_020e85c0 + i * 2 + 1);
        }
    }

    k = func_0208eb20_inline(32);
    if (k != 0) {
        f = 0;
        g = 0;
        h = 0;
        l = 0;
        if (l < k->mUnk_08) {
            do {
                b = func_0208eaf4(a);
                if (b != ~h) {
                    if (k->mUnk_04[l] == 32) {
                        j = 32;
                    } else {
                        j = c[l];
                    }
                    func_0208edf8(a, b, j, 1, k->mUnk_09);
                    if (a->mUnk_48[b] != 0) {
                        func_0208f5ec(a->mUnk_48[b], 128, 96);
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f878((Unk0208f878 *) a->mUnk_48[b], f);
                    }
                    if (a->mUnk_48[b] != 0) {
                        a->mUnk_48[b]->mUnk_c98 = 32;
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f7e8((Unk0208f7e8 *) a->mUnk_48[b], j);
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208fbcc(a->mUnk_48[b], 128, 96);
                    }
                    m = k->mUnk_00[l * 2];
                    if (a->mUnk_48[b] != 0) {
                        func_0208f600(a->mUnk_48[b], m, *(k->mUnk_00 + l * 2 + 1));
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[b], 1);
                    }
                    if (a->mUnk_48[b] != 0 && a->mUnk_48[b]->mUnk_cc1 == 1) {
                        a->mUnk_48[b]->mUnk_ca0 = 1;
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f7d4(a->mUnk_48[b], 8, g);
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f724(a->mUnk_48[b], 0x100);
                    }
                    if (a->mUnk_48[b] != 0) {
                        func_0208f75c((Unk0208f75c *) a->mUnk_48[b], 0x5000, 0x1000, -0x800);
                    }
                }
                l++;
            } while (l < k->mUnk_08);
        }
    }
}

void func_0208ec74(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, s32 f) {
    s32 g;
    s32 h;
    u8 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    u8 n;
    s32 t;
    Unk0208eb20B *o;
    o = (Unk0208eb20B *) &data_020ea804[b];
    if (o != 0) {
        h = 0;
        i = 0;
        j = 0;
        k = 0;
        l = 0;
        for (g = 0; g < o->mUnk_08; g++) {
            m = func_0208eaf4(a);
            if (m != ~l) {
                if (f == o->mUnk_04[g] || f == 0) {
                    n = 1;
                } else {
                    n = i;
                }
                func_0208edf8(a, m, o->mUnk_04[g], n, o->mUnk_09);
                if (a->mUnk_48[m] != 0) {
                    func_0208f5ec(a->mUnk_48[m], c, d);
                }
                if (a->mUnk_48[m] != 0) {
                    func_0208f878((Unk0208f878 *) a->mUnk_48[m], j);
                }
                if (a->mUnk_48[m] != 0) {
                    a->mUnk_48[m]->mUnk_c98 = b;
                }
                u8 p = o->mUnk_04[g];
                if (a->mUnk_48[m] != 0) {
                    func_0208f7e8((Unk0208f7e8 *) a->mUnk_48[m], p);
                }
                if (e != 0) {
                    if (a->mUnk_48[m] != 0) {
                        func_0208fbcc(a->mUnk_48[m], c, d);
                    }
                    u8 r = *(o->mUnk_00 + g * 2 + 1);
                    u8 q = o->mUnk_00[g * 2];
                    if (a->mUnk_48[m] != 0) {
                        func_0208f600(a->mUnk_48[m], q, r);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[m], 1);
                    }
                    if (a->mUnk_48[m] != 0 && a->mUnk_48[m]->mUnk_cc1 == 1) {
                        a->mUnk_48[m]->mUnk_ca0 = 1;
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f7d4(a->mUnk_48[m], 8, h);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f724(a->mUnk_48[m], 0x100);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f75c((Unk0208f75c *) a->mUnk_48[m], 0x5000, 0x1000, -0x800);
                    }
                } else {
                    t = g * 2;
                    u8 r2 = *(o->mUnk_00 + t + 1);
                    u8 q2 = o->mUnk_00[t];
                    if (a->mUnk_48[m] != 0) {
                        func_0208fbcc(a->mUnk_48[m], q2, r2);
                    }
                    u8 r3 = *(o->mUnk_00 + t + 1);
                    u8 q3 = o->mUnk_00[t];
                    if (a->mUnk_48[m] != 0) {
                        func_0208f600(a->mUnk_48[m], q3, r3);
                    }
                    if (a->mUnk_48[m] != 0) {
                        func_0208f848((Unk0208f830 *) a->mUnk_48[m], k);
                    }
                    if (a->mUnk_48[m] != 0 && a->mUnk_48[m]->mUnk_cc1 == 1) {
                        a->mUnk_48[m]->mUnk_ca0 = 2;
                    }
                }
            }
        }
    }
}

void func_0208edf8(UnkStruct_0208eebc *a, s32 b, s32 c, u8 d, u8 e) {
    s32 f;
    UnkStruct_0208802cD *p = a->mUnk_48[b];
    if (p != 0) {
        if (a->mUnk_40 != 0) {
            f = a->mUnk_40->mUnk_04->mUnk_00->mUnk_00 / (((u8 *) a->mUnk_40->mUnk_04)[5] * 2);
        } else {
            f = 0;
        }
        ((UnkStruct_0208fbf8 *) p)->func_0208f8c8(c, (signed char) f, 1, d, e);
    }
}

void func_0208ee40(UnkStruct_0208eebc *a, s32 b, s32 c) {
    a->mUnk_6c = c;
    func_0208ec74(a, b, 0, 0, 0, 0);
}

void func_0208ee58(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, u8 f) {
    a->mUnk_6c = e;
    func_0208ec74(a, b, c, d, 1, f);
}
