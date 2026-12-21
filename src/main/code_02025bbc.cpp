#include "main/code_02025bbc.h"
#include "main/code_02026570.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_0206a390.h"
#include "main/code_02007048.h"
#include "main/code_020441fc.h"
#include "main/code_02044160.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "main/code_02007818.h"

#pragma thumb off

void func_020261d0(CaptureLine *a) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C p;
    Unk0206a318C q;
    Vec3 v;
    Unk02026ff0B *r;
    Unk02026ff0B *u;
    func_0202601c(a);
    if (a->mUnk_4c94 != 0) {
        v = a->mUnk_4cac;
        func_0206f048(&p, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbb, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        func_0206f048(&q, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        for (i = 0; i < a->mUnk_4c94; i++) {
            data_020f44bc->mUnk_6f2c->vfunc_61();
        }
        if (data_020f44bc->mUnk_6f2c != 0) {
            data_020f44bc->mUnk_6f2c->vfunc_70(2);
        }
    } else {
        data_020f44bc->mUnk_6f2c->vfunc_60();
    }
    func_02025bbc(a);
    for (j = 0; j < 10; j++) {
        r = &a->mUnk_4cb8[j];
        if (func_02007818(r) != 0) {
            UnkStruct_020346f0 *x;
            if (func_02007818(r) != 0) {
                x = (UnkStruct_020346f0 *) r->mUnk_00.mUnk_00;
            } else {
                x = 0;
            }
            func_02044160(x);
            func_020441fc(x);
            func_02007830(&r->mUnk_00, 0);
        }
    }
    for (k = 0; k < 10; k++) {
        u = &a->mUnk_4d30[k];
        if (func_02007818(u) != 0) {
            func_02007830(&u->mUnk_00, 0);
        }
    }
    func_02020478(a);
    a->mUnk_55cc.mUnk_84 |= 1;
    a->mUnk_5888.mUnk_84 |= 1;
    a->mUnk_1008 = 0;
    a->mUnk_1000 = -1;
}

// non-matching: frame, pool, regs, order: sub sp, #20 vs sub sp, #28; r8 holds the constant 20 and r5 the first stored
// value vs r4 holds 20 and r8 the first value; no word at [sp+0xc] stored after the first call vs the address
// data_020f44bc+4 formed again and stored to [sp+0xc]; the parameter and the pointer in r7 and sl vs sl and r9: 74
// words differ (first +0x4)
void func_0202601c(CaptureLine *a) {
    s32 q = 20;
    s32 m;
    s32 i;
    s32 j;
    s16 y;
    s16 x;
    s32 k;
    s32 l;
    s32 n;
    u8 z = 0;
    j = 4;
    if (a->mUnk_4c94 > 0) {
        if (a->mUnk_4c94 <= 4) {
            j = 5;
        } else {
            j = 6;
        }
    }
    x = (s16) ((a->mUnk_4ca0.x - 128) << 5);
    y = (s16) ((a->mUnk_4ca0.z - 96) << 5);
    for (i = 0; i < 32; i++) {
        Unk020b2bfc *r = &data_020f44bc->mUnk_04;
        k = func_020b2bd4(r, 0x6488);
        if (k >= 0) {
            m = data_020df688[(((k << 16) / 0x6488) & 0xffff) >> 4 << 1];
        } else {
            m = -data_020df688[(((-k << 16) / 0x6488) & 0xffff) >> 4 << 1];
        }
        m = (s16) (m * (func_020b2bd4(r, q) + 20) >> 12);
        l = func_020b2bd4(r, 0x6488);
        if (l < 0) {
            l = -l;
        }
        n = func_020b2bd4(r, q) + 20;
        n = (s16) (data_020df688[((((l << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1] * n >> 12);
        if (func_02026608(a, j, x, y, m, n, z) == -1) {
            break;
        }
    }
}

// non-matching: frame, regs, order: add r0, sl, r0 and str r0, [sp, #28] at +0x4c vs add fp, sl, r0 and cmp fp,
// #16384; ldr fp, [sp, #52] at +0x98 vs no ldr fp; ldrsh r3, ldrsh r2 at +0x68 vs ldrsh r5, ldrsh r3; the i element
// loads at +0x90 vs +0x80; str sl, [sp, #16] at +0x70 vs +0x5c; 104 words differ (first +0x4c)
void func_02025bbc(CaptureLine *a) {
    s32 z;
    s32 u;
    s32 t;
    s32 q;
    s32 c3;
    s32 p;
    s32 k;
    s32 v;
    s32 c0;
    s32 j;
    s32 i;
    s32 c1;
    s32 c2;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 w;
    s32 x;
    s32 y;
    s32 r;
    s32 s;
    s32 b;
    s32 c;
    j = 0;
    z = 0;
    for (i = 1; i <= a->mUnk_1000; i++) {
        k = j + a->mUnk_0400[i].mUnk_14;
        if (k >= 0x4000) {
            t = j;
            u = 0x4000;
            l = (s16) ((s16) a->mUnk_0400[i - 1].mUnk_00 - 128 << 5);
            m = (s16) ((s16) a->mUnk_0400[i - 1].mUnk_02 - 96 << 5);
            j = k;
            n = func_020c1b28(l - (s16) ((s16) a->mUnk_0400[i].mUnk_00 - 128 << 5),
                              m - (s16) ((s16) a->mUnk_0400[i].mUnk_02 - 96 << 5));
            if (n >= 0) {
                o = data_020df688[(((n << 16) / 0x6488) & 0xffff) >> 4 << 1];
            } else {
                o = -data_020df688[(((-n << 16) / 0x6488) & 0xffff) >> 4 << 1];
            }
            p = -(o << 5);
            if (n < 0) {
                q = -n;
            } else {
                q = n;
            }
            q = -(data_020df688[((((q << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1] << 5);
            x = l << 12;
            y = m << 12;
            n += 0x1922;
            if ((n < 0 ? -n : n) >= 0x6488) {
                n = n % 0x6488;
            }
            if (n > 0x3244) {
                n -= 0x6488;
            }
            if (n <= -0x3244) {
                n += 0x6488;
            }
            if (n >= 0) {
                o = data_020df688[(((n << 16) / 0x6488) & 0xffff) >> 4 << 1];
            } else {
                o = -data_020df688[(((-n << 16) / 0x6488) & 0xffff) >> 4 << 1];
            }
            r = -(o << 14) >> 12;
            if (n < 0) {
                n = -n;
            }
            s = -(data_020df688[((((n << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1] << 14) >> 12;
            v = 1;
            if (a->mUnk_4c94 > 0) {
                if (a->mUnk_4c94 <= 4) {
                    v = 2;
                } else {
                    v = 3;
                }
            }
            c0 = s << 3 >> 12;
            c1 = r << 3 >> 12;
            c2 = -s << 3 >> 12;
            c3 = -r << 3 >> 12;
            while (t <= k) {
                t += 0x1000;
                x += p;
                y += q;
                if (t >= u) {
                    u += 0x4000;
                    j -= 0x4000;
                    w = a->mUnk_4ca0.x - ((x >> 17) + 128);
                    b = a->mUnk_4ca0.z - ((y >> 17) + 96);
                    c = (u16) (FX_Sqrt((b * b + w * w) << 12) << 4) >> 3 & 0xff;
                    if (z != 0) {
                        if (func_02026608(a, v, (s16) (x + r >> 12), (s16) (y + s >> 12), (s16) c1, (s16) c0, c) ==
                            -1) {
                            break;
                        }
                    } else {
                        if (func_02026608(a, v, (s16) (x - r >> 12), (s16) (y - s >> 12), (s16) c3, (s16) c2, c) ==
                            -1) {
                            break;
                        }
                    }
                    if (z == 0) {
                        z = 1;
                    } else {
                        z = 0;
                    }
                }
            }
        } else {
            j = k;
        }
    }
}
