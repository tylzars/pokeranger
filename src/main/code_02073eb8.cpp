#include "main/code_02073eb8.h"
#include "main/code_0208d6bc.h"
#include "main/code_0201a104.h"
#include "main/code_0201a2ec.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201a654.h"
#include "main/code_02019218.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_02096568.h"
#include "main/code_020b46d8.h"
#include "code_020c5034.h"
#include "main/code_020b6714.h"
#include "main/code_0207dae0.h"
#include "main/code_020717f8.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208e140.h"
#include "main/code_0208e074.h"
#include "main/code_0208e114.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0201d5c4.h"
#include "main/code_020c4000.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0207208c.h"
#include "main/code_0208cca4.h"
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02073eb8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02073eb8_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02073eb8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline u32 func_02073eb8_inline3(u32 x) {
    x = x * 0x980;
    return x;
}

// non-matching: frame, regs: the second compare constant after the switch on the masked value is loaded into r1, not
// r3; the stack slots of the two inlined locals, the two products and the saved pointer are permuted; 15 words differ
void func_02073eb8(UnkStruct_02074ad4 *a, int b, signed char c) {
    u32 v;
    u32 t;
    u32 m;
    u32 n;
    u32 n2;
    if (c == 9) {
        if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
            data_020f474c->mUnk_08 = 180;
        } else {
            data_020f474c->mUnk_08 = 179;
        }
    }
    v = 0;
    t = data_020ea6e0[c].mUnk_00;
    if (t != 0) {
        u32 k = t & 0x0f000000;
        switch (k) {
            case 0x01000000:
                v = func_0201a62c(data_020f18b0, t);
                break;
            case 0x02000000:
                v = func_0201a2ec(data_020f18b0);
                break;
        }
    } else {
        switch (c) {
            case 0:
                v = func_0201a7b0(func_0201a180(data_020f18b0, 0x14000000)) +
                    func_0201a788(func_0201a180(data_020f18b0, 0x14000002));
                break;
            case 6:
                v = func_0201a764(func_0201a180(data_020f18b0, 0x14000003)) * 33 / 10 / 100;
                break;
            case 9:
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 18);
                } else {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 17);
                }
                break;
            case 12:
                v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_9d4;
                break;
        }
    }
    m = data_020ea6dc[c].mUnk_00;
    if (v > m) {
        v = m;
    }
    data_020f474c->mUnk_18 = v;
    n = func_02073eb8_inline3(b);
    func_02096610(&a->mUnk_6f24, 24, 2, (u32 *) ((u8 *) &a->mUnk_4924 + (n & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d4[c].mUnk_00));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
    b = b * 0x4c + 0x30;
    n2 = b << 5;
    func_02096610(&a->mUnk_6f24, 14, 2, (u32 *) ((u8 *) &a->mUnk_4924 + (n2 & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096568(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d8[c].mUnk_00));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n2 + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
}

void func_02074308(UnkStruct_02074ad4 *a) {
    Unk020f4fd0 *g;
    func_02096610(&a->mUnk_6f24, 4, 2, &a->mUnk_4824);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40013));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  a->mUnk_a2c8->mUnk_20->mUnk_00->mUnk_00 + 0x480, a->mUnk_6f24.mUnk_08);
}

void func_02074480(UnkStruct_02074ad4 *a) {
    Unk020f4fd0 *g;
    u32 *p;
    func_02096610(&a->mUnk_6f24, 12, 2, &a->mUnk_4524);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 14, 13);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40012));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    p = a->mUnk_6f24.mUnk_04;
    func_020c4b5c(p, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_8750)) + 0xb20,
                  a->mUnk_6f24.mUnk_08);
}

static inline u32 func_020745ec_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_020745ec(UnkStruct_02074ad4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eaf30);
    if (a->mUnk_8748 == 0) {
        a->mUnk_8748 = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_8748, 0);
    DC_FlushRange(a->mUnk_8748, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_8748, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    b->mUnk_04->mUnk_04 = 0xb20;
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_8750, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_8750, &a->mUnk_6f48);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_8750, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_8750, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 0);
    func_02074480(a);
    func_0201d5c4(&(UnkStruct_0201d69c &) *a);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020746f8(UnkStruct_02074ad4 *a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *t;
    Unk0208fc40 *p;
    Unk0208fc40 *q;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_a2c0 == 0) {
        func_020b45b8(&f, data_020eaf4c);
        a->mUnk_a2c0 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c0, 0);
        DC_FlushRange(a->mUnk_a2c0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c0, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2c8 = p;
        func_0208e074(a->mUnk_a2c8, (s32) t, 0, 1, 2, 1, 1);
        func_0208e140(a->mUnk_a2c8, 204, 24);
        func_0208e160(a->mUnk_a2c8, 0);
        func_0208fdb4(a->mUnk_a2c8, 1, -32, -12, 32, 8);
        a->mUnk_a2c8->mUnk_69 = 1;
    }
    if (a->mUnk_a2c4 == 0) {
        func_020b45b8(&f, data_020eaf64);
        a->mUnk_a2c4 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c4, 0);
        DC_FlushRange(a->mUnk_a2c4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c4, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2cc[0] = p;
        func_0208e074(a->mUnk_a2cc[0], (s32) t, 0, 0, 2, 1, 0);
        func_0208e140(a->mUnk_a2cc[0], 112, 64);
        func_0208e160(a->mUnk_a2cc[0], 0);
        func_0208e114(a->mUnk_a2cc[0], 1, 1);
        func_02073eb8(a, 0, 0);
        for (i = 1; i < 4; i++) {
            q = (Unk0208fc40 *) func_020b2118(0xa4);
            if (q != 0) {
                func_0208e5cc(q, a->mUnk_a2cc[0]);
                q->mUnk_80 = 0;
            }
            a->mUnk_a2cc[i] = q;
            func_0208e140(a->mUnk_a2cc[i], 112, i * 48 + 64);
            func_0208e160(a->mUnk_a2cc[i], i);
            func_02073eb8(a, i, i);
        }
    }
    func_02074308(a);
    a->mUnk_a2dc.mUnk_00[0](&a->mUnk_a2dc);
    func_0208dc04(OFFSET_PTR(UnkStruct_0208d59c, a, 0xa2dc), 16, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02074948() {
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
}

void func_020749a4(UnkStruct_02074ad4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, data_020eaf7c);
    if (a->mUnk_874c == 0) {
        a->mUnk_874c = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_874c, 0);
    DC_FlushRange(a->mUnk_874c, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_874c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_8778, 0x800);
    func_0202b688((Unk0202ba08 *) &a->mUnk_8778, &a->mUnk_6f48[0x800]);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_8778, 2, 0x2c00, 0x20, 0x800);
    func_0202b708((Unk0202ba08 *) &a->mUnk_8778, b, 2, 0, 0);
    func_020b66c8(data_020f5008, 97, 0, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off
