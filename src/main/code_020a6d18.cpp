#include "main/code_020a6d18.h"
#include "main/code_020a8684.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020194b0.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02001650.h"
#include "main/code_02047210.h"
#include "main/code_02088c34.h"
#include "main/code_02007818.h"
#include "main/code_02003260G.h"
#include "main/code_02048acc.h"
#include "main/code_0201dba4.h"
#include "main/code_02074ad4.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"
#include "main/code_0209abc0.h"
#include "main/code_020a604c.h"

#pragma thumb on

void func_020a77a8(UnkStruct_020a7828 *a) {
    Unk020a7828C *p = a->mUnk_014;
    while (p->mUnk_00 != 6) {
        if (p->mUnk_00 == 1) {
            break;
        }
        p++;
    }
    if (p->mUnk_02 == 1) {
        if (func_0201e7cc(&data_020f18c8->mUnk_08, 6) == 0) {
            func_0201e6f0(&data_020f18c8->mUnk_08);
            func_0201e584(&data_020f18c8->mUnk_08, 6);
        }
        func_020a8684(a);
    } else if (p->mUnk_02 == 2) {
        if (func_0201e7cc(&data_020f18c8->mUnk_08, 10) == 0) {
            func_0201e6f0(&data_020f18c8->mUnk_08);
            func_0201e584(&data_020f18c8->mUnk_08, 10);
        }
        func_020a7828(a);
    }
}

void func_020a7714(UnkStruct_020a7828 *a) {
    if (a->mUnk_318 != 0) {
        func_020476d4(data_020f44bc, (Unk02003260C *) a->mUnk_318);
        a->mUnk_318 = 0;
    }
    a->mUnk_018 = a->mUnk_014;
    a->mUnk_2eb = 0;
    a->mUnk_2ec = 0;
    a->mUnk_2ed = 0;
    a->mUnk_2ee = 0;
    a->mUnk_2ef = 0;
    a->mUnk_2f0 = 0;
    a->mUnk_2f1 = 0;
    a->mUnk_2f4 = 0;
    a->mUnk_324 = 0;
    a->mUnk_328 = 0;
    a->mUnk_330 = 0;
    a->mUnk_332 = 0;
    a->mUnk_336 = 0;
}

s32 func_020a7638(UnkStruct_020a7828 *a, Unk020f4fbcC *b, Unk020a7828D *c, s32 d) {
    u8 f[32];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    if (d >= b->mUnk_06) {
        for (i = 0; i < b->mUnk_06; i++) {
            c[i].mUnk_00 = b->mUnk_00[i].mUnk_02;
            c[i].mUnk_04 = b->mUnk_00[i].mUnk_0a;
            c[i].mUnk_08 = b->mUnk_00[i].mUnk_08;
        }
        func_020a7638(a, b, c + b->mUnk_06, d - b->mUnk_06);
    } else {
        for (i = 0; i < 32; i++) {
            f[i] = 0;
        }
        n = b->mUnk_04;
        for (m = 0; m < d; m++) {
            Unk020f4fbcD *e;
            k = func_020b2bd4(&a->mUnk_004, n);
            e = b->mUnk_00;
            for (j = 0; k > 0; j++) {
                if (f[j] == 0) {
                    k -= e[j].mUnk_06;
                    if (k <= 0) {
                        break;
                    }
                }
            }
            c[m].mUnk_00 = e[j].mUnk_02;
            c[m].mUnk_04 = e[j].mUnk_0a;
            c[m].mUnk_08 = e[j].mUnk_08;
            f[j] = 1;
            n -= e[j].mUnk_06;
        }
    }
    return d;
}

s32 func_020a74f0(UnkStruct_020a7828 *a, Unk020f4fbcC *b, Unk020a7828D *c, s32 d) {
    s32 g[16];
    Unk020f4fbcD *e;
    s32 k;
    s32 i;
    s32 j;
    s32 m;
    s32 n;
    s32 h;
    if (a->mUnk_418 != b) {
        a->mUnk_418 = b;
        for (h = 0; h < 16; h++) {
            a->mUnk_41c[h] = 0;
        }
    }
    e = b->mUnk_00;
    k = 0;
    m = 0;
    i = 0;
    n = b->mUnk_06;
    for (; i < n; i++) {
        if (a->mUnk_41c[i] == 0) {
            g[k] = i;
            m += e[i].mUnk_06;
            k++;
        }
    }

    if (d > k) {
        d = k;
    }
    if (d >= n) {
        d = 0;
        for (j = 0; j < b->mUnk_06; j++) {
            if (a->mUnk_41c[g[j]] == 0) {
                a->mUnk_41c[g[j]] = 1;
                c[d].mUnk_00 = e[j].mUnk_02;
                c[d].mUnk_04 = e[j].mUnk_0a;
                c[d].mUnk_08 = e[j].mUnk_08;
                d++;
            }
        }

    } else {
        for (i = 0; i < d; i++) {
            Unk020f4fbcD *f;
            k = func_020b2bd4(&a->mUnk_004, m);
            for (j = 0; k > 0; j++) {
                k -= e[g[j]].mUnk_06;
                if (k <= 0) {
                    break;
                }
            }

            n = g[j];
            f = &e[n];
            c[i].mUnk_00 = f->mUnk_02;
            c[i].mUnk_04 = f->mUnk_0a;
            c[i].mUnk_08 = f->mUnk_08;
            m -= f->mUnk_06;
            a->mUnk_41c[n] = 1;
        }
    }
    return d;
}

s32 func_020a7420(UnkStruct_020a7828 *a, u16 b, s32 c, Unk020a7828D *d, s32 e) {
    s32 i;
    if (e > 32) {
        e = 32;
    }
    if (c == 236) {
        for (i = 0; i < e; i++) {
            d[i].mUnk_00 = func_020194f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_000]);
            d[i].mUnk_04 = 0;
            d[i].mUnk_08 = 0;
        }
    } else if (c < 1000) {
        for (i = 0; i < e; i++) {
            d[i].mUnk_00 = c;
            d[i].mUnk_04 = 0;
            d[i].mUnk_08 = 0;
        }
    } else if (b == 35) {
        func_020a74f0(a, data_020f4fbc->mUnk_14 + (c - 1000), d, e);
    } else {
        func_020a7638(a, data_020f4fbc->mUnk_14 + (c - 1000), d, e);
    }
    return e;
}

void func_020a7268(UnkStruct_020a7828 *a) {
    Unk020a7828D d;
    Unk020a7828B s;
    s32 r;
    s32 n;
    if (a->mUnk_33c == 0) {
        return;
    }
    if (a->mUnk_318->func_v77() == 0) {
        return;
    }
    r = a->mUnk_318->func_v41();
    if (r == 0) {
        a->mUnk_340 = 0;
    }
    if (r < a->mUnk_338) {
        if (a->mUnk_340 != 0) {
            a->mUnk_340--;
        } else {
            Unk020f4fbcC *p;
            a->mUnk_340 = a->mUnk_342;
            p = a->mUnk_360;
            if (p != 0 && a->mUnk_366 != 0 && (a->mUnk_368 + 1) % a->mUnk_364 == 0) {
                r = func_020a7638(a, p, &d, 1);
                if (r > 0) {
                    a->mUnk_366--;
                }
            } else {
                r = func_020a7638(a, a->mUnk_33c, &d, 1);
            }
            if (r > 0) {
                s.mUnk_02e = 0;
                s.mUnk_030 = 0;
                s.mUnk_020[8] = 0;
                s.mUnk_020[7] = 0;
                s.mUnk_020[9] = 0;
                s.mUnk_020[10] = 0;
                s.mUnk_034[s.mUnk_02e].mUnk_00 = d.mUnk_00;
                s.mUnk_034[s.mUnk_02e].mUnk_18 = d.mUnk_04;
                s.mUnk_034[s.mUnk_02e].mUnk_1a = d.mUnk_08 * 60;
                s.mUnk_034[s.mUnk_02e].mUnk_04 = 0;
                s.mUnk_034[s.mUnk_02e].mUnk_08 = func_020b2bb8(&a->mUnk_004, 96) << 9;
                s.mUnk_034[s.mUnk_02e].mUnk_0c = 0;
                s.mUnk_034[s.mUnk_02e].mUnk_10 = func_020b2bb8(&a->mUnk_004, 64) << 9;
                s.mUnk_034[s.mUnk_02e].mUnk_14 = 0x3244;
                s.mUnk_02e++;
                a->mUnk_318->func_v43(&s);
                a->mUnk_368 += s.mUnk_02e;
            }
        }
    }
    if (a->mUnk_344 != 0) {
        if (a->mUnk_370 >= a->mUnk_344) {
            a->mUnk_370 -= a->mUnk_344;
            a->mUnk_342 -= a->mUnk_346;
            if (a->mUnk_342 < a->mUnk_348) {
                a->mUnk_342 = a->mUnk_348;
            }
        }
    }
}

// non-matching: size, frame: each compare reloads the block field (ldrh r7, [r3, #8] / ldrh r6, [r1, #8] /
// cmp r7, r6) vs the values held in r5, r2, r3, r7 across the loop; the 16-byte copy as ldrh, strh, ldr, str pairs
// vs two ldmia/stmia pairs; 12 bytes larger; 42 words differ (first +0x4)
void func_020a71a4(UnkStruct_020a7828 *a, u16 b, u16 c, s32 d, s32 e, s32 f) {
    Unk020a7828H h;
    Unk020a7828H *g = &h;
    s32 i;
    g->mUnk_04 = 0;
    g->mUnk_08.mUnk_00 = b;
    g->mUnk_08.mUnk_02 = c;
    g->mUnk_08.mUnk_04 = d;
    g->mUnk_08.mUnk_08 = e;
    g->mUnk_08.mUnk_0c = f;
    u16 j = g->mUnk_08.mUnk_00;
    u16 k = g->mUnk_08.mUnk_02;
    for (i = 0; i < 16; i++) {
        Unk020a7828H *q = &a->mUnk_42c[i];
        if (q->mUnk_00 == 1 && j == q->mUnk_08.mUnk_00 && k == q->mUnk_08.mUnk_02 &&
            g->mUnk_08.mUnk_04 == q->mUnk_08.mUnk_04 && g->mUnk_08.mUnk_08 == q->mUnk_08.mUnk_08 &&
            f == q->mUnk_08.mUnk_0c) {
            return;
        }
    }
    for (i = 0; i < 16; i++) {
        if (a->mUnk_42c[i].mUnk_00 == 0) {
            a->mUnk_42c[i].mUnk_00 = 1;
            a->mUnk_42c[i].mUnk_01 = 0;
            a->mUnk_42c[i].mUnk_04 = g->mUnk_04;
            a->mUnk_42c[i].mUnk_08 = g->mUnk_08;
            return;
        }
    }
}

enum Unk020a6d18E { Unk020a6d18E_0, Unk020a6d18E_1, Unk020a6d18E_2 };

static inline Unk020f398cB *func_020a6d18_inline(Unk020a6d18E i) {
    return &data_020f398c->mUnk_00[i];
}

// non-matching: frame: spill slots at sp+20 and sp+8 vs sp+8 and sp+20 (+0xe6, +0x106, +0x304, +0x328, +0x32c, +0x36c);
// 6 words differ (first +0xe4)
s32 func_020a6d18(UnkStruct_020a7828 *a) {
    s32 r = 0;
    Unk020a7828H *p = a->mUnk_42c;
    s32 i;
    for (i = 0; i < 16; p++, i++) {
        s32 e;
        s32 v;
        s32 j;
        s32 k = 0;
        s32 x;
        UnkStruct_020346f0 *q;
        if (p->mUnk_00 == 0 || p->mUnk_01 != 0) {
            continue;
        }
        e = p->mUnk_08.mUnk_00 == 8 ? 1 : 0;
        switch (p->mUnk_08.mUnk_02 - 39) {
            case 0:
                for (v = func_020a6d18_inline((Unk020a6d18E) p->mUnk_08.mUnk_04)->mUnk_00->mUnk_22, j = 0; j < 32;
                     j++) {
                    if (v == a->mUnk_5b0[j].mUnk_04 && (e ^ a->mUnk_5b0[j].mUnk_08) != 0) {
                        r = 1;
                        p->mUnk_01 = 1;
                        p->mUnk_04 = p->mUnk_08.mUnk_08;
                        break;
                    }
                }
                break;
            case 1:
                v = data_020f398c->mUnk_00[func_020a8bb4(a, p->mUnk_08.mUnk_04)].mUnk_00->mUnk_22;
                q = (UnkStruct_020346f0 *) *a->mUnk_318->func_v10();
                for (; q != 0; q = q->mUnk_490) {
                    if (q->mUnk_4a0 != 3 && v == q->vfunc_7()) {
                        x = (q->mUnk_418 & 0x10) == 0 && q->mUnk_636 != 0 ? 1 : 0;
                        if ((e ^ x) != 0) {
                            r = 1;
                            p->mUnk_01 = 1;
                            p->mUnk_04 = p->mUnk_08.mUnk_08;
                            break;
                        }
                    }
                }
                break;
            case 2:
                x = a->mUnk_36c >= p->mUnk_08.mUnk_04 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_08;
                }
                break;
            case 3:
                k = 0;
                q = (UnkStruct_020346f0 *) *a->mUnk_318->func_v10();
                for (; q != 0; q = q->mUnk_490) {
                    if (q->mUnk_4a0 != 3 && q->mUnk_636 != 0) {
                        k++;
                    }
                }
                x = k >= p->mUnk_08.mUnk_04 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_08;
                }
                break;
            case 4:
                k = 0;
                v = func_020a6d18_inline((Unk020a6d18E) p->mUnk_08.mUnk_04)->mUnk_00->mUnk_22;
                for (j = 0; j < 32; j++) {
                    if (v == a->mUnk_5b0[j].mUnk_04 && a->mUnk_5b0[j].mUnk_08 != 0) {
                        k++;
                    }
                }
                x = k >= p->mUnk_08.mUnk_08 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_0c;
                }
                break;
            case 8:
                k = 0;
                q = (UnkStruct_020346f0 *) *a->mUnk_318->func_v10();
                for (; q != 0; q = q->mUnk_490) {
                    if (q->mUnk_4a0 != 3 && (q->mUnk_418 & 0x10) != 0) {
                        k++;
                    }
                }
                x = k >= p->mUnk_08.mUnk_04 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_08;
                }
                break;
            case 9:
                k = 0;
                v = data_020f398c->mUnk_00[func_020a8bb4(a, p->mUnk_08.mUnk_04)].mUnk_00->mUnk_22;
                q = (UnkStruct_020346f0 *) *a->mUnk_318->func_v10();
                for (; q != 0; q = q->mUnk_490) {
                    if (q->mUnk_4a0 != 3 && (q->mUnk_418 & 0x10) != 0 && v == q->vfunc_7()) {
                        k++;
                    }
                }
                x = k >= p->mUnk_08.mUnk_08 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_0c;
                }
                break;
            case 11:
                k = 0;
                for (q = a->mUnk_318->mUnk_19a0; q != 0; q = q->mUnk_488) {
                    k++;
                }
                x = k >= p->mUnk_08.mUnk_04 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_08;
                }
                break;
            case 12:
                k = 0;
                for (q = a->mUnk_318->mUnk_19a0; q != 0; q = q->mUnk_488) {
                    j = q->vfunc_4();
                    if (j == func_020a8bb4(a, p->mUnk_08.mUnk_04)) {
                        k++;
                    }
                }
                x = k >= p->mUnk_08.mUnk_08 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_08;
                }
                break;
            case 13:
                if (a->mUnk_318->func_v40() == 0) {
                    if (e == 0) {
                        if (func_020a696c(a) >= p->mUnk_08.mUnk_04 * 60) {
                            r = 1;
                            p->mUnk_01 = 1;
                            p->mUnk_04 = p->mUnk_08.mUnk_08;
                        }
                    } else {
                        if (func_020a696c(a) <= p->mUnk_08.mUnk_04 * 60) {
                            r = 1;
                            p->mUnk_01 = 1;
                            p->mUnk_04 = p->mUnk_08.mUnk_08;
                        }
                    }
                }
                break;
            case 14:
                k = a->mUnk_34a + data_020f4724->mUnk_204;
                if (e == 0) {
                    if (k >= p->mUnk_08.mUnk_04) {
                        r = 1;
                        p->mUnk_01 = 1;
                        p->mUnk_04 = p->mUnk_08.mUnk_08;
                    }
                } else {
                    if (k <= p->mUnk_08.mUnk_04) {
                        r = 1;
                        p->mUnk_01 = 1;
                        p->mUnk_04 = p->mUnk_08.mUnk_08;
                    }
                }
                break;
            case 19:
                x = func_02001850(data_020f1878);
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_04;
                }
                break;
            case 20:
                x = func_0209ac08(6) == 0 ? 1 : 0;
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_04;
                }
                break;
            case 10:
                x = func_020a8c6c(a, a->mUnk_318);
                if ((e ^ x) != 0) {
                    r = 1;
                    p->mUnk_01 = 1;
                    p->mUnk_04 = p->mUnk_08.mUnk_04;
                }
                break;
        }
    }
    return r;
}
