#include "main/code_020222a8.h"
#include "main/code_02023760.h"
#include "main/code_020207ac.h"
#include "main/code_02021460.h"
#include "main/code_02035760.h"
#include "main/code_02044000.h"
#include "main/code_02043000.h"
#include "main/code_020441fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02028000.h"
#include "main/code_02007010.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b6714.h"
#include "main/code_02070000.h"
#include "fixed_vector_math.h"
#include "main/code_02026444.h"
#include "main/code_02026f58.h"

#pragma thumb off

// non-matching: regs: in the second copy loop the value r4 - 1 is in r9 and the element address from the mla in r8; r8
// and r9 are the other way round (+0x18c, +0x1a0, +0x1b4, +0x1c0, +0x1e0, +0x1f0); 7 words
void func_020225a0(Unk02022808 *a) {
    s32 r4;
    s32 r8;
    s32 i;
    s32 j;
    s32 k;
    s32 d;
    s32 m;
    if (a->mUnk_1000 < 0) {
        return;
    }
    r4 = FX_DivS32(a->mUnk_1008, a->mUnk_100c);
    r8 = func_02026f58(a);
    d = r8 - r4;
    if (d >= 0) {
        if (a->mUnk_1000 < 127) {
            return;
        }
        s32 t = a->mUnk_0400[0].mUnk_14;
        a->mUnk_1008 -= t;
        a->mUnk_e2b4 += t;
        FX_DivS32(a->mUnk_1008, a->mUnk_100c);
        for (i = 1; i <= a->mUnk_1000; i++) {
            a->mUnk_0400[i - 1].mUnk_00 = a->mUnk_0400[i].mUnk_00;
            a->mUnk_0400[i - 1].mUnk_02 = a->mUnk_0400[i].mUnk_02;
            *(Unk02003260W *) &a->mUnk_0400[i - 1].mUnk_04 = *(Unk02003260W *) &a->mUnk_0400[i].mUnk_04;
            a->mUnk_0400[i - 1].mUnk_14 = a->mUnk_0400[i].mUnk_14;
        }
        a->mUnk_0400[0].mUnk_14 = 0;
        a->mUnk_55c0.x = ((s16) a->mUnk_0400[0].mUnk_00 - 128) << 5;
        a->mUnk_55c0.y = ((s16) a->mUnk_0400[0].mUnk_02 - 96) << 5;
        func_0200702c(&a->mUnk_5888, &a->mUnk_55c0);
        a->mUnk_1000--;
    } else {
        k = 0;
        while (d < 0) {
            k++;
            s32 t = a->mUnk_0400[k].mUnk_14;
            a->mUnk_1008 -= t;
            a->mUnk_e2b4 += t;
            d = r8 - FX_DivS32(a->mUnk_1008, a->mUnk_100c);
        }
        m = k - 1;
        for (j = 1; j <= a->mUnk_1000 - m; j++) {
            a->mUnk_0400[j - 1].mUnk_00 = a->mUnk_0400[j + m].mUnk_00;
            a->mUnk_0400[j - 1].mUnk_02 = a->mUnk_0400[j + m].mUnk_02;
            *(Unk02003260W *) &a->mUnk_0400[j - 1].mUnk_04 = *(Unk02003260W *) &a->mUnk_0400[j + m].mUnk_04;
            a->mUnk_0400[j - 1].mUnk_14 = a->mUnk_0400[j + m].mUnk_14;
        }
        a->mUnk_0400[0].mUnk_14 = 0;
        a->mUnk_55c0.x = ((s16) a->mUnk_0400[0].mUnk_00 - 128) << 5;
        a->mUnk_55c0.y = ((s16) a->mUnk_0400[0].mUnk_02 - 96) << 5;
        func_0200702c(&a->mUnk_5888, &a->mUnk_55c0);
        a->mUnk_1000 -= k;
    }
}

// non-matching: regs, order: from +0x18c the second loop keeps its count in r9, the flag set at +0x194 in fp, the loop
// index in r6 and the array element in r5; there the count is in r6, the flag in r9, the loop index in r5 and the array
// element in r4; the mov r0, #255 and the moveq/movne pair at +0x18c..+0x198 are in the other order; 29 words
void func_020222a8(Unk02022808 *a) {
    UnkStruct_020346f0 *v1[10];
    s32 w;
    s32 n = 0;
    s32 f = 0;
    s32 i = 0;
    UnkStruct_020346f0 *t = 0;
    Unk02003260A *u = 0;
    s32 o = 1;
    s32 h = 100;
    s32 c;
    s32 g;
    s32 g2;
    s32 v2;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 m = 255;
    UnkStruct_020346f0 *q;
    UnkStruct_020346f0 *e;
    for (i = 0; i < 10; i++) {
        Unk02026ff0B *p = &a->mUnk_4cb8[i];
        if (func_02007818(p) != 0) {
            if (func_02007818(p) != 0) {
                e = (UnkStruct_020346f0 *) p->mUnk_00.mUnk_00;
            } else {
                e = t;
            }
            if ((e->mUnk_418 & 0x10) && (e->mUnk_2bf & 1) && e->mUnk_636 == 0 && e->mUnk_639 == 0 && e->mUnk_63d != 0 &&
                func_02044064(e) == 0) {
                v1[n] = e;
                n++;
                func_02044148(e, func_020b2bd4(&data_020f44bc->mUnk_04, h));
                if (a->mUnk_4da8 != 0) {
                    if (func_02043f8c(e) == 0) {
                        f = o;
                    }
                }
                func_02007830(&p->mUnk_00, u);
            } else {
                func_020441fc(e);
            }
        }
    }
    if (a->mUnk_4da8 != 0) {
        c = 0;
        q = data_020f44bc->mUnk_6f2c->vfunc_10()->mUnk_00;
        while (q != 0) {
            if ((q->mUnk_418 & 0x10) && q->mUnk_4a0 == 2) {
                c++;
            }
            q = q->mUnk_490;
        }
        if (n < c) {
            f = 1;
        }
    }
    w = 0;
    g2 = a->mUnk_e1f8 == 14;
    for (v2 = 0; v2 < n; v2++) {
        g = z1;
        e = v1[v2];
        if (f != 0) {
            func_02044148(e, m);
        } else if (func_02043f8c(e) != 0) {
            g = o;
            w++;
        }
        s32 k = z2;
        if (g == 0 && g2 != 0) {
            func_020431a4(e);
            g2 = z3;
            k = o;
            func_02026444(a);
        }
        if (k == 0) {
            e->mUnk_639 = v2 + 1;
            if (func_02043f8c(e) != 0) {
                func_02028814(&a->mUnk_5b48, e);
            }
        }
    }
    if (f == 0) {
        for (v2 = 0; v2 < n; v2++) {
            e = v1[v2];
            if (func_02043f8c(e) != 0) {
                e->mUnk_72c = w;
                data_020f44bc->mUnk_6f2c->vfunc_50(e, w);
            }
        }
    }
    if (a->mUnk_4dac < w) {
        a->mUnk_4dac = w;
    }
    if (w >= 2) {
        a->mUnk_4db0++;
    }
}
