#include "main/code_0201950c.h"
#include "main/code_020147d4.h"
#include "main/code_0201800c.h"
#include "main/code_02018000.h"
#include "main/code_02019000.h"
#include "main/code_02019218.h"
#include "main/code_0201a000.h"
#include "main/code_0201a0ac.h"
#include "main/code_0201a564.h"
#include "main/code_0201a5c8.h"
#include "main/code_020878ac.h"
#include "main/code_020555a8.h"
#include "main/code_02074ad4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_02001650.h"
#include "cpu_copy_fill_2.h"
#include "code_020c7d94.h"
#include "code_020cbe2c.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0201a654.h"
#include "main/code_02019288.h"
#include "main/code_020b0820.h"
#include "main/code_020af688.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02019ff8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02019ff8_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

void func_0201a08c(Unk0201a5c8 *a) {
    func_0201a0ac(a, 0x21000000, 0);
    func_0201a0ac(a, 0x13000000, 0);
}

void func_02019ff8() {
    Unk020dd264 t = data_020dd264;
    s32 i;
    for (i = 0; i < 8; i++) {
        FSFile f;
        func_020cbe2c(&f);
        if (func_020b45b8(&f, t.mUnk_00[i])) {
            u8 *d = (u8 *) func_020b20e8(func_02019ff8_inline2(&f, 1));
            func_020b44a0(&f, d, 0);
            DC_FlushRange(d, func_020b4554(&f));
            func_020155c8(data_020f18ac, (Unk020155c8 *) d);
            func_020b20b0(d);
        }
        if (func_02019ff8_inline(&f)) {
            FS_CloseFile(&f);
        }
    }
}

void func_02019fcc(Unk020f18ac *a) {
    MI_CpuFill8(a, 0, 0x260c);
    a->mUnk_0000 = 1;
    a->mUnk_0001 = 1;
    a->mUnk_0002 = 1;
    a->mUnk_0003 = 2;
    a->mUnk_0008 = 0;
    a->mUnk_000a = 0;
    a->mUnk_0010 = func_02001650();
}

// non-matching: regs, order: in the loops over 0x25 and 0xd6 bytes the zero value is in r0 and the counter in r0/r1 (r1
// and r0 in the other order); same size
void func_02019e10(Unk02014c24 *a) {
    s32 i;
    s32 j;
    s32 k;
    MI_CpuFill8(a, 0, 0x30d4);
    a->mUnk_0001 = 0;
    a->mUnk_0003 = 0;
    a->mUnk_000e.mUnk_00[0] = 0;
    a->mUnk_000c = data_020f18a8;
    for (i = 0; i < 0x100; i++) {
        a->mUnk_0030.mUnk_00[i] = 0;
    }
    for (j = 0; j < 0x7b; j++) {
        Unk020f4fc8 *d = data_020f4fc8;
        a->mUnk_0430.mUnk_00[j] = j != 0 ? d->mUnk_0c[j & 0xffff].mUnk_04 : 0;
    }
    for (k = 0; k < 0x25; k++) {
        a->mUnk_061c.mUnk_00[k] = 0;
    }
    a->mUnk_0030.mUnk_00[0x65] = 1;
    a->mUnk_0030.mUnk_00[0xcd] = 0xdac;
    a->mUnk_0030.mUnk_00[0xcf] = 0x1388;
    a->mUnk_0030.mUnk_00[0x7e] = 0xc350;
    for (j = 0; j < 0xd6; j++) {
        a->mUnk_0654.mUnk_00[j] = 0;
    }
    for (i = 0; i < 0x90; i++) {
        if (i > 18) {
            a->mUnk_072a.mUnk_00[i] = 0;
        } else {
            a->mUnk_072a.mUnk_00[i] = 1;
        }
    }
    func_0201a74c(&a->mUnk_07bc);
    a->mUnk_0641 = data_020e50d8;
    a->mUnk_0642 = data_020e50dc;
    a->mUnk_0644 = 999;
    a->mUnk_0646 = 999;
    a->mUnk_0648 = 0;
    a->mUnk_0649 = 0;
    a->mUnk_064a = 0;
    a->mUnk_064b = 0;
    a->mUnk_064c = 0;
    a->mUnk_0cb8 = OS_GetTick() | 1;
    for (j = 0; j < 0x41; j++) {
        a->mUnk_0cbc.mUnk_000[j].mUnk_00 = 0;
        a->mUnk_0cbc.mUnk_000[j].mUnk_01 = 0;
        a->mUnk_0cbc.mUnk_000[j].mUnk_04 = 0x14996ff;
    }
    a->mUnk_0ec4.mUnk_000 = 0;
    a->mUnk_14e0.mUnk_00 = 0;
    a->mUnk_151c.mUnk_00 = 0;
    a->mUnk_1644.mUnk_000 = 0;
    a->mUnk_1e48.mUnk_0000 = 0;
}

void func_02019de8(Unk020f18ac *a) {
    Unk02014c24 *t = (Unk02014c24 *) func_020b2118(0x30d4);
    func_02019e10(t);
    func_02019d14(a, t);
    func_020b20cc(t);
}

void func_02019d14(Unk020f18ac *a, Unk02014c24 *b) {
    func_0201a654(data_020f18b0, b);
    MI_CpuCopy8(b, a->pad_260c, 0x30d4);
    a->mUnk_56e4 = 0;
    func_0201800c(a);
    a->mUnk_56e8 = 0;
    a->mUnk_56e2 = 1;
    func_02019af4(a->mUnk_56ec, b);
    if (b->mUnk_151c.mUnk_00 != 0) {
        data_020f18b4->mUnk_002 = b->mUnk_151c.mUnk_04;
        a->mUnk_741c = b->mUnk_151c.mUnk_04;
        a->mUnk_7420 = b->mUnk_151c.mUnk_08;
        a->mUnk_7424 = b->mUnk_151c.mUnk_0c;
        a->mUnk_7428 = b->mUnk_151c.mUnk_10;
        a->mUnk_7429 = b->mUnk_151c.mUnk_11;
    }
    func_02014be4(data_020f18ac);
}

Unk02014c24 *func_02019d08(Unk020f18ac *a) {
    return (Unk02014c24 *) a->pad_260c;
}

void func_02019cf8(Unk020f18ac *a) {
    func_02019e10((Unk02014c24 *) a->pad_260c);
}

u32 func_02019ce8(Unk020194b0 *a) {
    if (a->mUnk_000 == 0) {
        return 1;
    }
    return 2;
}

void func_02019af4(Unk020194b0 *a, Unk02014c24 *b) {
    u16 *p = b->mUnk_000e.mUnk_00;
    s32 i;
    for (i = 0; i < 16; i++) {
        (&a->mUnk_002)[i] = *p++;
    }
    a->mUnk_004[14] = 0;
    a->mUnk_000 = b->mUnk_000c;
    for (i = 0; i < 0x100; i++) {
        a->mUnk_024[i] = b->mUnk_0030.mUnk_00[i];
    }
    for (i = 0; i < 0x7b; i++) {
        a->mUnk_424[i] = b->mUnk_0430.mUnk_00[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (b->mUnk_0654.mUnk_00[i] == 1) {
            a->mUnk_635[i] = 1;
        } else if (b->mUnk_0654.mUnk_00[i] == 2) {
            a->mUnk_635[i] = 2;
        } else {
            a->mUnk_635[i] = 0;
        }
    }
    for (i = 0; i < 0x90; i++) {
        a->mUnk_73c[i] = b->mUnk_072a.mUnk_00[i];
    }
    for (i = 0; i < 0x41; i++) {
        a->mUnk_7cc[i].mUnk_00 = b->mUnk_0cbc.mUnk_000[i].mUnk_00;
        a->mUnk_7cc[i].mUnk_01 = b->mUnk_0cbc.mUnk_000[i].mUnk_01;
        a->mUnk_7cc[i].mUnk_04 = b->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    a->mUnk_9d8 = b->mUnk_0641;
    a->mUnk_9da = b->mUnk_0642;
    a->mUnk_9d4 = b->mUnk_0650;
    a->mUnk_9e2 = b->mUnk_0644;
    a->mUnk_9e4 = b->mUnk_0646;
    a->mUnk_9dc = b->mUnk_0648;
    a->mUnk_9dd = b->mUnk_0649;
    a->mUnk_9de = b->mUnk_064a;
    a->mUnk_9df = b->mUnk_064b;
    a->mUnk_9e0 = b->mUnk_064c;
    func_02019550(a);
    func_02019520(a);
    func_0201950c(a);
    if (func_020148d4(data_020f18ac) != 0) {
        a->mUnk_024[0xd7] = 1;
    } else {
        a->mUnk_024[0xd7] = 0;
    }
    if (a->mUnk_7cc[0x3a].mUnk_00 == 5) {
        func_0201544c(data_020f18ac, 0x103b);
    }
    if (a->mUnk_7cc[0x3b].mUnk_00 == 5) {
        func_0201544c(data_020f18ac, 0x103c);
    }
}

void func_02019960(Unk020194b0 *a, Unk02014c24 *b) {
    u16 *p = &a->mUnk_002;
    s32 i;
    for (i = 0; i < 16; i++) {
        b->mUnk_000e.mUnk_00[i] = p[i];
    }
    b->mUnk_000c = a->mUnk_000;
    for (i = 0; i < 0x100; i++) {
        b->mUnk_0030.mUnk_00[i] = a->mUnk_024[i];
    }
    for (i = 0; i < 0x7b; i++) {
        b->mUnk_0430.mUnk_00[i] = a->mUnk_424[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (func_02019250(a, i) != 0) {
            b->mUnk_0654.mUnk_00[i] = 1;
        } else if (func_02019218(a, i) != 0) {
            b->mUnk_0654.mUnk_00[i] = 2;
        } else {
            b->mUnk_0654.mUnk_00[i] = 0;
        }
    }
    for (i = 0; i < 0x90; i++) {
        b->mUnk_072a.mUnk_00[i] = a->mUnk_73c[i];
    }
    for (i = 0; i < 0x41; i++) {
        b->mUnk_0cbc.mUnk_000[i].mUnk_00 = a->mUnk_7cc[i].mUnk_00;
        b->mUnk_0cbc.mUnk_000[i].mUnk_01 = a->mUnk_7cc[i].mUnk_01;
        b->mUnk_0cbc.mUnk_000[i].mUnk_04 = a->mUnk_7cc[i].mUnk_04;
    }
    b->mUnk_0641 = a->mUnk_9d8;
    b->mUnk_0642 = a->mUnk_9da;
    b->mUnk_0650 = a->mUnk_9d4;
    b->mUnk_0644 = a->mUnk_9e2;
    b->mUnk_0646 = a->mUnk_9e4;
    b->mUnk_0648 = a->mUnk_9dc;
    b->mUnk_0649 = a->mUnk_9dd;
    b->mUnk_064a = a->mUnk_9de;
    b->mUnk_064b = a->mUnk_9df;
    b->mUnk_064c = a->mUnk_9e0;
}

void func_02019940(Unk020194b0 *a, s32 b) {
    if (b < 0) {
        b = 0;
    } else if (b > a->mUnk_9ea) {
        b = a->mUnk_9ea;
    }
    a->mUnk_9e2 = b;
}

void func_02019920(Unk020194b0 *a, s32 b) {
    if (b < 0) {
        b = 0;
    } else if (b > a->mUnk_9ec) {
        b = a->mUnk_9ec;
    }
    a->mUnk_9e4 = b;
}

void func_020198ec(Unk020194b0 *a, s32 b) {
    if (b <= 0) {
        a->mUnk_9dc = 0;
        return;
    }
    a->mUnk_9dc = b;
    if (a->mUnk_9dc >= a->mUnk_9e1) {
        a->mUnk_9dc = a->mUnk_9e1;
        a->mUnk_9dd = 0;
    }
}

void func_020198a0(Unk020194b0 *a, s32 b) {
    if (b >= 100) {
        s32 q = b / 100;
        a->mUnk_9dc += q;
        b -= q * 100;
    }
    if (a->mUnk_9dc >= a->mUnk_9e1) {
        a->mUnk_9dc = a->mUnk_9e1;
        b = 0;
    }
    a->mUnk_9dd = b;
}

// non-matching: size: the element address is kept in r2 for both loads; the other loads the pool address again and
// indexes by r2; 4 bytes smaller
u32 func_0201984c(Unk020194b0 *a) {
    u32 r = 0;
    s32 i;
    for (i = 0; i < 13; i++) {
        s32 x = data_020dd284[i].mUnk_04;
        s32 f = x > 0x1000 ? (a->mUnk_7cc[x - 0x1000].mUnk_00 != 0 ? 1 : 0) : 0;
        if (f != 0) {
            r = data_020dd284[i].mUnk_00;
            break;
        }
    }
    return r;
}

u32 func_02019824(Unk020194b0 *a) {
    u32 r = a->mUnk_024[0x67];
    if (r != func_0201a62c(data_020f18b0, 0x1100001c)) {
        r = 0;
    }
    return r;
}

u8 func_020197e8(Unk020194b0 *a) {
    Unk020f18ac *d = data_020f18ac;
    s32 e = a->mUnk_9d8;
    if (e < 1) {
        e = 1;
    } else if (e > d->mUnk_7434) {
        e = d->mUnk_7434;
    }
    return (d->mUnk_7430 + e * 12 - 12)[5];
}

// non-matching: regs: the pointer loaded from the data symbol is in r2 and the clamped value in r3 (r3 and r2 in the
// other order); same size
u32 func_0201979c(Unk020194b0 *a) {
    s32 e = a->mUnk_9da;
    if (e <= 0) {
        return 0;
    }
    if (e < data_020f18ac->mUnk_743c) {
        s32 g = e + 1;
        if (g < 1) {
            g = 1;
        } else if (g > data_020f18ac->mUnk_743c) {
            g = data_020f18ac->mUnk_743c;
        }
        return (data_020f18ac->mUnk_7438 + g)[-1].mUnk_0c;
    }
    return 0;
}

u32 func_02019754(Unk020194b0 *a) {
    s32 e = a->mUnk_9da;
    Unk020f18ac *d;
    if (e <= 0) {
        return 0;
    }
    d = data_020f18ac;
    if (e < d->mUnk_743c) {
        if (e < 1) {
            e = 1;
        } else if (e > d->mUnk_743c) {
            e = d->mUnk_743c;
        }
        return (d->mUnk_7438 + e)[-1].mUnk_0c;
    }
    return 0;
}

void func_020196dc(Unk020194b0 *a, u32 b) {
    u64 s = (u64) ((u32) a->mUnk_9d4) + b;
    s32 n;
    Unk020f18ac *d;
    if (s > 0x7fffffff) {
        a->mUnk_9d4 = 0x7fffffff;
    } else {
        a->mUnk_9d4 = s;
    }
    n = func_020197e8(a);
    d = data_020f18ac;
    if (n < d->mUnk_743c) {
        s32 e = n + 1;
        u32 v;
        if (e < 1) {
            e = 1;
        } else {
            d = data_020f18ac;
            if (e > d->mUnk_743c) {
                e = d->mUnk_743c;
            }
        }
        v = (d->mUnk_7438 + e)[-1].mUnk_0c;
        if (a->mUnk_9d4 >= v) {
            a->mUnk_9d4 = v - 1;
        }
    }
}

Unk020f18acB *func_02019664(Unk020194b0 *a) {
    Unk020f18ac *d = data_020f18ac;
    s32 e = 1;
    Unk020f18acB *q;
    s32 n;
    u32 t;
    s32 i;
    if (e < 1) {
        e = 1;
    } else if (e > d->mUnk_743c) {
        e = d->mUnk_743c;
    }
    q = d->mUnk_7438 + e - 1;
    n = func_020197e8(a);
    t = a->mUnk_9d4;
    i = 0;
    while (i <= n) {
        if (t < q->mUnk_0c) {
            break;
        }
        i++;
        q++;
    }
    if (i > n) {
        i = n;
    }
    d = data_020f18ac;
    if (i < 1) {
        i = 1;
    } else if (i > d->mUnk_743c) {
        i = d->mUnk_743c;
    }
    return d->mUnk_7438 + i - 1;
}

void func_02019550(Unk020194b0 *a) {
    u8 *p;
    Unk020f18acB *q;
    s32 f;
    s32 e;
    Unk020f18ac *d = data_020f18ac;
    e = a->mUnk_9d8;
    if (e < 1) {
        e = 1;
    } else if (e > d->mUnk_7434) {
        e = d->mUnk_7434;
    }
    p = d->mUnk_7430 + e * 12 - 12;
    f = a->mUnk_9da;
    if (f < 1) {
        f = 1;
    } else if (f > d->mUnk_743c) {
        f = d->mUnk_743c;
    }
    q = d->mUnk_7438 + f - 1;
    a->mUnk_9ea = data_020f18a4 + (p[2] + a->mUnk_9de);
    a->mUnk_9ee = data_020f18a0 + (p[3] + a->mUnk_9e0);
    a->mUnk_9e1 = p[4];
    a->mUnk_9ec = data_020f189c + (q->mUnk_02 + a->mUnk_9df);
    a->mUnk_9e8 = func_02014908(q);
    a->mUnk_9e6 = q->mUnk_08;
    func_02019940(a, a->mUnk_9e2);
    func_02019920(a, a->mUnk_9e4);
    func_020198a0(a, a->mUnk_9dd);
}

void func_02019520(Unk020194b0 *a) {
    a->mUnk_024[4] = a->mUnk_9d8;
    a->mUnk_024[0x68] = a->mUnk_9da;
    a->mUnk_024[0xc8] = a->mUnk_000 == 0 ? 1 : 0;
}

void func_0201950c(Unk020194b0 *a) {
    a->mUnk_024[0xc9] = func_0201984c(a);
}
