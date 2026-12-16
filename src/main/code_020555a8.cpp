#include "main/code_020555a8.h"
#include "main/code_020b20e8.h"
#include "main/code_02006e80.h"
#include "main/code_0201d69c.h"
#include "main/code_020878ac.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"

#pragma thumb on

// non-matching: size, frame: sub sp is #100 against #92; cmp r5, #0 / beq.n precedes the constructor call; the
// halfwords at +0xe4 and +0xe6 are loaded into r7 and a stack slot before the branch, where the loads are from memory
// through adds and ldrh; 16 bytes smaller
Unk02096248B *func_020555a8(Unk02096248B *a, Unk02096248C *b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    Unk02096248D t;
    new (a) UnkStruct_0201d69c();
    a->mUnk_00 = data_020e6fe4;
    a->mUnk_0c = 0;
    a->mUnk_10 = *b;
    a->mUnk_40 = 0;
    a->mUnk_41 = 1;
    a->mUnk_42 = 1;
    a->mUnk_43 = 1;
    a->mUnk_44 = 0;
    a->mUnk_58 = 0;
    a->mUnk_5a = 0;
    a->mUnk_60 = 0;
    a->mUnk_64 = 0;
    a->mUnk_68 = 0;
    a->mUnk_74 = 0;
    a->mUnk_78 = 0;
    a->mUnk_7c = 0;
    a->mUnk_80 = 0;
    a->mUnk_8c = 0;
    a->mUnk_90 = 0;
    a->mUnk_94 = 0;
    a->mUnk_d8 = 0x7fff;
    a->mUnk_dc = 0;
    a->mUnk_e0 = 0x1000;
    Unk02096248E *p = a->mUnk_f8;
    do {
        p->mUnk_34 = 0;
        p->mUnk_30 = p->mUnk_34;
        p->mUnk_38 = 0;
        p++;
    } while (p != &a->mUnk_f8[16]);
    func_0205539c(a, b->mUnk_02, 0x40, 0x40, 0x10000);
    if (a->mUnk_10.mUnk_01 != 0) {
        a->mUnk_64 = func_020b20e8(2);
        *(s16 *) a->mUnk_64 = 0;
        DC_FlushRange(a->mUnk_64, 1);
        a->mUnk_68 = func_020b20e8(0x80);
        for (c = 0; c < 32; c++) {
            ((s16 *) a->mUnk_68)[c] = 0;
        }
        DC_FlushRange(a->mUnk_68, 32);
        a->mUnk_88 = a->mUnk_64;
        a->mUnk_70 = a->mUnk_68;
    } else if (a->mUnk_10.mUnk_28 == 0) {
        a->mUnk_e4.mUnk_00 = 0;
        a->mUnk_e4.mUnk_02 = 0xff;
        a->mUnk_e4.mUnk_0c[1] = 0;
        a->mUnk_e4.mUnk_0c[0] = a->mUnk_e4.mUnk_0c[1];
        a->mUnk_e4.mUnk_0c[2] = 15;
        a->mUnk_e4.mUnk_0c[3] = 31;
        a->mUnk_e4.mUnk_04[1] = 0;
        a->mUnk_e4.mUnk_04[0] = a->mUnk_e4.mUnk_04[1];
        a->mUnk_e4.mUnk_04[2] = a->mUnk_10.mUnk_20 - 1;
        a->mUnk_e4.mUnk_04[3] = a->mUnk_10.mUnk_22 - 1;
        if (a->mUnk_10.mUnk_00 != 0) {
            t = a->mUnk_e4;
        } else {
            t = func_02055b20(a->mUnk_10.mUnk_2c, a->mUnk_10.mUnk_20, a->mUnk_10.mUnk_10);
        }
        if (t.mUnk_0c[0] != -1) {
            a->mUnk_e4.mUnk_0c[0] = t.mUnk_0c[0];
            a->mUnk_e4.mUnk_0c[1] = t.mUnk_0c[1];
            a->mUnk_e4.mUnk_0c[2] = t.mUnk_0c[2];
            a->mUnk_e4.mUnk_0c[3] = t.mUnk_0c[3];
            d = a->mUnk_e4.mUnk_0c[2] - a->mUnk_e4.mUnk_0c[0] + 1;
            e = a->mUnk_e4.mUnk_0c[3] - a->mUnk_e4.mUnk_0c[1] + 1;
            f = a->mUnk_10.mUnk_10;
            f = f * (d * e);
            a->mUnk_60 = func_020b20e8(f);
            if (d == 16) {
                MI_CpuCopy8((u8 *) a->mUnk_10.mUnk_08 +
                                a->mUnk_10.mUnk_10 * (a->mUnk_e4.mUnk_0c[0] + a->mUnk_e4.mUnk_0c[1] * 16),
                            a->mUnk_60, f);
            } else {
                for (c = 0; c < e; c++) {
                    MI_CpuCopy8((u8 *) a->mUnk_10.mUnk_08 +
                                    a->mUnk_10.mUnk_10 * (a->mUnk_e4.mUnk_0c[0] + (a->mUnk_e4.mUnk_0c[1] + c) * 16),
                                (u8 *) a->mUnk_60 + a->mUnk_10.mUnk_10 * (c * d), d * a->mUnk_10.mUnk_10);
                }
            }
            DC_FlushRange(a->mUnk_60, f);
        } else {
            a->mUnk_60 = 0;
        }
        if (t.mUnk_00 != -1) {
            a->mUnk_e4.mUnk_00 = t.mUnk_00;
            a->mUnk_e4.mUnk_02 = t.mUnk_02;
            g = (a->mUnk_e4.mUnk_02 - a->mUnk_e4.mUnk_00 + 1) * 2;
            a->mUnk_64 = func_020b20e8(g * 2);
            MI_CpuCopy8((u8 *) a->mUnk_10.mUnk_14 + a->mUnk_e4.mUnk_00, a->mUnk_64, g);
            DC_FlushRange(a->mUnk_64, g);
        } else {
            a->mUnk_64 = 0;
        }
        if (t.mUnk_04[0] != -1) {
            a->mUnk_e4.mUnk_04[0] = t.mUnk_04[0];
            a->mUnk_e4.mUnk_04[1] = t.mUnk_04[1];
            a->mUnk_e4.mUnk_04[2] = t.mUnk_04[2];
            a->mUnk_e4.mUnk_04[3] = t.mUnk_04[3];
            h = a->mUnk_e4.mUnk_04[2] - a->mUnk_e4.mUnk_04[0] + 1;
            i = a->mUnk_e4.mUnk_04[3] - a->mUnk_e4.mUnk_04[1] + 1;
            j = h * i * 2;
            a->mUnk_68 = func_020b20e8(j * 2);
            if (h == a->mUnk_10.mUnk_20) {
                MI_CpuCopy8((u8 *) a->mUnk_10.mUnk_1c +
                                (a->mUnk_e4.mUnk_04[0] + a->mUnk_e4.mUnk_04[1] * a->mUnk_10.mUnk_20) * 2,
                            a->mUnk_68, j);
            } else {
                for (c = 0; c < i; c++) {
                    MI_CpuCopy8((u8 *) a->mUnk_10.mUnk_1c +
                                    (a->mUnk_e4.mUnk_04[0] + a->mUnk_10.mUnk_20 * (a->mUnk_e4.mUnk_04[1] + c)) * 2,
                                (u8 *) a->mUnk_68 + c * h * 2, h * 2);
                }
            }
            DC_FlushRange(a->mUnk_68, j);
        } else {
            a->mUnk_68 = 0;
        }
        if (a->mUnk_10.mUnk_00 != 0) {
            a->mUnk_6c = a->mUnk_60;
            a->mUnk_88 = a->mUnk_64;
            a->mUnk_70 = a->mUnk_68;
        } else {
            a->mUnk_6c = (void *) a->mUnk_10.mUnk_08;
            a->mUnk_88 = (void *) a->mUnk_10.mUnk_14;
            a->mUnk_70 = (void *) a->mUnk_10.mUnk_1c;
        }
    } else {
        c = a->mUnk_10.mUnk_28 * 8;
        a->mUnk_84 = 256 / c;
        a->mUnk_86 = 192 / c;
        while (a->mUnk_10.mUnk_28 * (a->mUnk_10.mUnk_28 * ((a->mUnk_84 + 1) * (a->mUnk_86 + 1))) < 0x400) {
            a->mUnk_84 = a->mUnk_84 + 1;
            a->mUnk_86 = a->mUnk_86 + 1;
        }
        c = (a->mUnk_84 * a->mUnk_86) * 2;
        a->mUnk_78 = func_020b20e8(c);
        a->mUnk_7c = func_020b20e8(c);
        c = a->mUnk_10.mUnk_24 * a->mUnk_10.mUnk_26;
        a->mUnk_80 = (s16 *) func_020b20e8(c * 2);
        for (d = 0; d < c; d++) {
            a->mUnk_80[d] = -1;
        }
        c = c * a->mUnk_10.mUnk_28;
        a->mUnk_74 = func_020b20e8(a->mUnk_10.mUnk_28 * c * 2);
        a->mUnk_88 = (void *) a->mUnk_10.mUnk_14;
    }
    k = 0;
    if (a->mUnk_10.mUnk_01 == 0) {
        if (a->mUnk_10.mUnk_28 == 0 || a->mUnk_10.mUnk_28 > 0) {
            s32 m = 31;
            u16 *q = (u16 *) ((u8 *) a->mUnk_10.mUnk_14 + 2);
            s32 n = a->mUnk_10.mUnk_18 >> 1;
            s32 x = 31;
            s32 y = 31;
            s32 z = 31;
            for (c = 1; c < n; c++) {
                s32 u = *q;
                s32 v = u & x;
                s32 w = (u >> 5) & y;
                s32 r = (u >> 10) & z;
                if (v > w) {
                    if (v <= r) {
                        v = r;
                    }
                } else {
                    if (w <= r) {
                        w = r;
                    }
                    v = w;
                }
                if (m > v) {
                    m = v;
                    k = c;
                }
                q++;
            }
        }
    }
    u8 *o = a->mUnk_98;
    for (u32 l = 0; l < 0x40; l++) {
        *o = k;
        o++;
    }
    a->mUnk_dc = func_020b20e8(a->mUnk_10.mUnk_18 & ~1);
    MIi_CpuCopy16((u8 *) a->mUnk_10.mUnk_14, a->mUnk_dc, a->mUnk_10.mUnk_18);
    return a;
}
