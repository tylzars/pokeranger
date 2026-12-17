#include "main/code_0207208c.h"
#include "main/code_0207dae0.h"
#include "main/code_02001af4.h"
#include "main/code_020878ac.h"
#include "main/code_02074ad4.h"
#include "main/code_0208e140.h"
#include "main/code_0208fc40.h"
#include "main/code_0208fcd0.h"
#include "main/code_020965c8.h"
#include "main/code_020c4000.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_02096248.h"
#include "main/code_020b6714.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c5034.h"

#pragma thumb on

s32 func_0207208c(UnkStruct_020737c8 *a, u16 b, u16 c) {
    s32 d = -1;
    s32 i;
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        for (i = 0; i < 2; i++) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_75a4[i], b, c)) {
                    d = i;
                }
            }
        }
    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x10) {
        d = 0;
    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x20) {
        d = 1;
    }
    return d;
}

s32 func_0207211c(UnkStruct_020737c8 *a, u16 b, u16 c) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(a->mUnk_75a0, b, c)) {
            return 1;
        }
    } else {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
            return 1;
        }
        if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
            a->mUnk_0036 = 1;
            return 1;
        }
    }
    return 0;
}

s32 func_0207218c(UnkStruct_020737c8 *a, u16 b, u16 c) {
    s32 d = -1;
    s32 i;
    for (i = 0; i < 5; i++) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            if (func_0208fd3c(a->mUnk_7570[(a->mUnk_764d + i) % 6], b, c)) {
                d = i;
            }
        }
    }
    return d;
}

static inline s32 func_020721ec_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: regs, sched: the shift left by 5 of the multiplied value (lsls r1, r6, #5) comes before the load of the
// pointer word from the pool and the three dependent loads; here those loads come first and the shift after them (3
// words)
void func_020721ec(UnkStruct_020737c8 *a, s32 b, u16 *c) {
    FSFile f;
    u32 n;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    s32 e2;
    Unk02096248B *r;
    func_02096610(((Unk02096248 *) a->mUnk_4460), 23, 2, OFFSET_PTR(u32, a, 0x21e0) + b * 0x170);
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
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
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
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(((Unk02096248 *) a->mUnk_4460), g->mUnk_00);
    if ((b & 1) != 0) {
        func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 3);
    } else {
        func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 2);
    }
    ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8(((Unk02096248 *) a->mUnk_4460), 0, 0);
    func_02096524(((Unk02096248 *) a->mUnk_4460));
    func_020965c8(((Unk02096248 *) a->mUnk_4460), c);
    DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
    if (b != 0) {
        b = b * 46 + 88;
        e2 = b * 32 + **(u32 **) a->mUnk_7570[0]->mUnk_20;
    } else {
        e2 = **(u32 **) a->mUnk_7570[0]->mUnk_20 + 0x580;
    }
    func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) ((Unk02096248 *) a->mUnk_4460)->mUnk_04, e2,
                  ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
}

void func_02072390(UnkStruct_020737c8 *a) {
    FSFile f;
    u32 n;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    func_02096610(((Unk02096248 *) a->mUnk_4460), 4, 2, OFFSET_PTR(u32, a, 0x20e0));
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
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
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
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(((Unk02096248 *) a->mUnk_4460), g->mUnk_00);
    func_02096608(((Unk02096248 *) a->mUnk_4460), 2, 3, 0);
    ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8(((Unk02096248 *) a->mUnk_4460), 0, 0);
    func_02096524(((Unk02096248 *) a->mUnk_4460));
    func_020965c8(((Unk02096248 *) a->mUnk_4460), func_02097f74(data_020f474c, 18, 0x00d80002));
    DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
    func_020b6618(data_020f5008, 0x96, (s32) GX_LoadOBJ, (s32) ((Unk02096248 *) a->mUnk_4460)->mUnk_04,
                  **(u32 **) a->mUnk_75a0->mUnk_20 + 0x400, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
}

void func_02072500(UnkStruct_020737c8 *a, u16 *b) {
    FSFile f;
    u32 n;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    void *w;
    func_02096610(((Unk02096248 *) a->mUnk_4460), 26, 4, OFFSET_PTR(u32, a, 0x60));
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
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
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
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(((Unk02096248 *) a->mUnk_4460), g->mUnk_00);
    func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 2, 0);
    ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8(((Unk02096248 *) a->mUnk_4460), 2, 0);
    func_020965e8(((Unk02096248 *) a->mUnk_4460), 0, 3);
    func_02096524(((Unk02096248 *) a->mUnk_4460));
    func_020965c8(((Unk02096248 *) a->mUnk_4460), b);
    DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
    w = ((Unk02096248 *) a->mUnk_4460)->mUnk_04;
    func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74e8));
    func_020c4af4(w, func_0201cf50() + 32, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
}

void func_02072650(UnkStruct_020737c8 *a, u16 *b) {
    u16 *t;
    s32 i;
    s32 j;
    s32 k;
    void *w;
    FSFile f;
    FSFile f2;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *e2;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *h2;
    s32 m;
    s32 m2;
    s32 s;
    s32 s2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    u32 n;
    u32 n2;
    const u8 *u;
    const u8 *u2;
    Unk02096248B *r;
    Unk02096248B *r2;
    t = (u16 *) func_020b20e8(0x5c);
    i = 0;
    j = 0;
    k = 0;
    while (b[i] != 0 && k < 8) {
        t[j++] = b[i++];
        if (j == 45 || b[i] == 10 || b[i] == 0) {
            t[j] = 0;
            func_02096610(((Unk02096248 *) a->mUnk_4460), 30, 2, OFFSET_PTR(u32, a, 0x60));
            g = data_020f4fd0;
            if (g->mUnk_00 == 0) {
                e = data_020e89dc;
                for (m = 0; m < 1; m++) {
                    h = &data_020e89dc[m];
                    if (h->mUnk_00 == 0) {
                        e = h;
                        break;
                    }
                }
                r = func_020b2118(12);
                if (r != 0) {
                    u8 d = e->mUnk_0d;
                    s = e->mUnk_08;
                    u = e->mUnk_04;
                    r->mUnk_08 = e->mUnk_0c;
                    r->mUnk_09 = d;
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
                    if (func_020721ec_inline(&f) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mUnk_00 = r;
            }
            func_02096468(((Unk02096248 *) a->mUnk_4460), g->mUnk_00);
            if ((k & 1) != 0) {
                func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 3);
            } else {
                func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 2);
            }
            ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
            func_020965f8(((Unk02096248 *) a->mUnk_4460), 14, 0);
            func_020965e8(((Unk02096248 *) a->mUnk_4460), 0, 3);
            func_02096524(((Unk02096248 *) a->mUnk_4460));
            func_020965c8(((Unk02096248 *) a->mUnk_4460), t);
            DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
            w = ((Unk02096248 *) a->mUnk_4460)->mUnk_04;
            func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74c0));
            func_020c4a8c(w, k * 0x780 + func_0201cf50(), ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
            j = 0;
            k++;
            if (b[i] == 10) {
                i++;
            }
        }
    }
    t[0] = 0;
    for (; k < 8; k++) {
        func_02096610(((Unk02096248 *) a->mUnk_4460), 30, 2, OFFSET_PTR(u32, a, 0x60));
        g2 = data_020f4fd0;
        if (g2->mUnk_00 == 0) {
            e2 = data_020e89dc;
            for (m2 = 0; m2 < 1; m2++) {
                h2 = &data_020e89dc[m2];
                if (h2->mUnk_00 == 0) {
                    e2 = h2;
                    break;
                }
            }
            r2 = func_020b2118(12);
            if (r2 != 0) {
                u8 d = e2->mUnk_0d;
                s2 = e2->mUnk_08;
                u2 = e2->mUnk_04;
                r2->mUnk_08 = e2->mUnk_0c;
                r2->mUnk_09 = d;
                func_020b46d8(&f2, u2);
                n2 = func_020b4554(&f2);
                r2->mUnk_00 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_00, 0);
                DC_FlushRange(r2->mUnk_00, n2);
                func_020b45b8(&f2, (u8 *) s2);
                n2 = func_020b4554(&f2);
                r2->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f2, r2->mUnk_04, 0);
                DC_FlushRange(r2->mUnk_04, n2);
                if (func_020721ec_inline(&f2) != 0) {
                    FS_CloseFile(&f2);
                }
            }
            g2->mUnk_00 = r2;
        }
        func_02096468(((Unk02096248 *) a->mUnk_4460), g2->mUnk_00);
        if ((k & 1) != 0) {
            func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 3);
        } else {
            func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 4, 2);
        }
        ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
        func_020965f8(((Unk02096248 *) a->mUnk_4460), 0, 0);
        func_020965e8(((Unk02096248 *) a->mUnk_4460), 0, 3);
        func_02096524(((Unk02096248 *) a->mUnk_4460));
        func_020965c8(((Unk02096248 *) a->mUnk_4460), t);
        DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
        w = ((Unk02096248 *) a->mUnk_4460)->mUnk_04;
        func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x74c0));
        func_020c4a8c(w, k * 0x780 + func_0201cf50(), ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
    }
    func_020b20b0(t);
}

void func_020729b8(UnkStruct_020737c8 *a, u16 *b) {
    FSFile f;
    u32 n;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    s32 s;
    Unk02096248B *r;
    void *w;
    func_02096610(((Unk02096248 *) a->mUnk_4460), 20, 3, OFFSET_PTR(u32, a, 0x60));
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
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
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
            if (func_020721ec_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(((Unk02096248 *) a->mUnk_4460), g->mUnk_00);
    func_02096608(((Unk02096248 *) a->mUnk_4460), 1, 3, 2);
    ((Unk02096248 *) a->mUnk_4460)->mUnk_00 &= ~2;
    func_020965f8(((Unk02096248 *) a->mUnk_4460), 0, 3);
    func_020965e8(((Unk02096248 *) a->mUnk_4460), 0, 3);
    func_02096524(((Unk02096248 *) a->mUnk_4460));
    func_02096594(((Unk02096248 *) a->mUnk_4460), b);
    DC_FlushRange(((Unk02096248 *) a->mUnk_4460)->mUnk_04, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
    w = ((Unk02096248 *) a->mUnk_4460)->mUnk_04;
    func_0202b680(OFFSET_PTR(Unk0202b680, a, 0x7498));
    func_020c4b5c(w, func_0201cf50() + 0x400, ((Unk02096248 *) a->mUnk_4460)->mUnk_08);
}

void func_02072b10(UnkStruct_020737c8 *a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        Unk0208fc40 *p = a->mUnk_75a4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            a->mUnk_75a4[i] = 0;
        }
    }
}

void func_02072b4c(UnkStruct_020737c8 *a) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (a->mUnk_7570[i] != 0) {
            func_0208e448(a->mUnk_7570[i], 0, 0, 0);
            Unk0208fc40 *p = a->mUnk_7570[i];
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
            }
            a->mUnk_7570[i] = 0;
        }
        if (a->mUnk_7588[i] != 0) {
            if (a->mUnk_7588[i] != 0) {
                a->mUnk_7588[i]->vfunc_04();
            }
            a->mUnk_7588[i] = 0;
        }
    }
}

void func_02072bb8(UnkStruct_020737c8 *a) {
    Unk020b4f84 g;
    FSFile f;
    void *p;
    func_020b5124(&g);
    func_020cbe2c(&f);
    if (a->mUnk_75a4[0] == 0) {
        p = func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            ((Unk0208fc40 *) p)->mUnk_80 = 0;
        }
        a->mUnk_75a4[0] = (Unk0208fc40 *) p;
        func_0208e074(a->mUnk_75a4[0], a->mUnk_7564, 0, 2, 2, 1, 0);
        func_0208df64(a->mUnk_75a4[0], 0, 2, 1);
        func_0208e140(a->mUnk_75a4[0], 234, 176);
        func_0208e160(a->mUnk_75a4[0], 0);
        func_0208e114(a->mUnk_75a4[0], 0, 1);
        func_0208fdb4(a->mUnk_75a4[0], 1, -12, -8, 16, 8);
        a->mUnk_75a4[0]->mUnk_69 = 1;
    }
    if (a->mUnk_75a4[1] == 0) {
        p = func_020b2118(0xa4);
        if (p != 0) {
            func_0208e5cc(p, a->mUnk_75a4[0]);
            ((Unk0208fc40 *) p)->mUnk_80 = 0;
        }
        a->mUnk_75a4[1] = (Unk0208fc40 *) p;
        func_0208df64(a->mUnk_75a4[1], 0, 2, 3);
        func_0208e140(a->mUnk_75a4[1], 22, 176);
        func_0208e160(a->mUnk_75a4[1], 2);
        func_0208e114(a->mUnk_75a4[1], 0, 1);
        func_0208fdb4(a->mUnk_75a4[1], 1, -12, -8, 16, 8);
        a->mUnk_75a4[1]->mUnk_69 = 1;
    }
    if (a->mUnk_764c == 0) {
        func_0208e140(a->mUnk_75a4[0], 234, 176);
        func_0208e140(a->mUnk_75a4[1], 22, 200);
    } else if (a->mUnk_764c >= a->mUnk_7640 - 1) {
        func_0208e140(a->mUnk_75a4[0], 234, 200);
        func_0208e140(a->mUnk_75a4[1], 22, 176);
    }
    if (func_020721ec_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off
