#include "main/code_0201b854.h"
#include "main/code_0201b174.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020346f0.h"
#include "main/code_020878ac.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b126c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "code_020cbe2c.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0201a654.h"
#include "main/code_02012ef4.h"
#include "main/code_0201c424.h"
#include "main/code_02007bc4.h"
#include "main/code_02001418.h"
#include "main/code_02003e88.h"
#include "main/code_0201bf74.h"
#include "main/code_0204fef8.h"
#include "main/code_02056854.h"
#include "main/code_02057214.h"
#include "main/code_020b44a0.h"

BOOL func_0201bf2c(void *a, Unk0201b854D *b) {
    if (func_0201c184(a, &b->mUnk_28) && func_0201c184(a, &b->mUnk_34) && func_0201c184(a, &b->mUnk_40) &&
        func_0201c184(a, &b->mUnk_4c)) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: the 12-byte copy from the member at +0x19ec is three ldr/str pairs, where the disassembly
// has ldmia/stmia through r3 and r2; the locals at sp+20..sp+44 sit at other offsets; 12 bytes larger
s32 func_0201bd74(Unk02003260A *a, s32 b, Unk02040018E *c, Vec3 *d, Vec3 *e, s32 f) {
    s32 n;
    s32 i;
    Vec3 *k;
    Vec3 g;
    Vec3 j;
    Vec3 h;
    Unk0201b854D *p;

    if (a->mUnk_2c > 0) {
        g = *(Vec3 *) &a->mUnk_34;
        h = *e;
        func_020b141c(&g, &h);
        if (a->mUnk_30 == 0) {
            if (d->x != e->x || d->z != e->z) {
                if (f != 0) {
                    data_020f18c8->vfunc_112(b, a->mUnk_2c, 0, 0);
                }
                return 1;
            }
        } else if (func_020b126c(&g) >> 9 > a->mUnk_30) {
            if (f != 0) {
                data_020f18c8->vfunc_112(b, a->mUnk_2c, 0, 0);
            }
            return 1;
        }
    }
    if (a->mUnk_10 != 0 && a->mUnk_10->mUnk_28 != 0) {
        n = c->mUnk_08;
        j = c->mUnk_19ec;
        k = &j;
        p = a->mUnk_10->mUnk_18;
        for (i = 0; i < a->mUnk_10->mUnk_28; i++, p++) {
            if (p->mUnk_00 != 0 && p->mUnk_04 == n && func_0201bf2c(a, p)) {
                if (p->mUnk_06 == 0) {
                    if (func_0201bf74(a, p, k, d) == 0 && func_0201bf74(a, p, k, e) != 0) {
                        if (f != 0) {
                            data_020f18c8->vfunc_112(b, p->mUnk_00, 0, 0);
                        }
                        return 1;
                    }
                } else if (p->mUnk_06 == 1) {
                    if (func_0201bf74(a, p, k, e) != 0) {
                        if (f != 0) {
                            data_020f18c8->vfunc_112(b, p->mUnk_00, 0, 0);
                            return 0;
                        }
                        return 1;
                    }
                } else if (p->mUnk_06 == 2) {
                    if (func_0201bf74(a, p, k, d) != 0 && func_0201bf74(a, p, k, e) == 0) {
                        if (f != 0) {
                            data_020f18c8->vfunc_112(b, p->mUnk_00, 0, 0);
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// non-matching: size, frame: the 12-byte copy from the member at +0x19ec is three ldr/str pairs, where the disassembly
// has ldmia/stmia through r3 and r2 and a pointer spilled to [sp, #16]; sub sp is #28 (#36 in the disassembly); 8 bytes
// larger
s32 func_0201bc7c(Unk02003260A *a, s32 b, Unk02040018E *c, Vec3 *d) {
    s32 n;
    s32 i;
    s32 m;
    Vec3 *k;
    Vec3 g;
    Unk0201b854D *p;

    n = c->mUnk_08;
    g = c->mUnk_19ec;
    k = &g;
    if (a->mUnk_10 != 0 && a->mUnk_10->mUnk_28 != 0) {
        p = a->mUnk_10->mUnk_18;
        for (i = 0; i < a->mUnk_10->mUnk_28; i++, p++) {
            if (p->mUnk_04 == n && func_0201bf2c(a, p) && p->mUnk_06 == 3 && p->mUnk_00 != 0 &&
                func_0201bf74(a, p, k, d) != 0) {
                data_020f18c8->vfunc_112(b, p->mUnk_00, 0, 1);
                return 1;
            }
        }
    }
    m = c->mUnk_1a6c;
    if (m > 0) {
        p = c->mUnk_1a70;
        for (i = 0; i < m; i++, p++) {
            if (func_0201bf2c(a, p) && p->mUnk_06 == 3 && p->mUnk_00 != 0 && func_0201bf74(a, p, &g, d) != 0) {
                data_020f18c8->vfunc_30(b, p->mUnk_00, 0);
                return 1;
            }
        }
    }
    return 0;
}

Vec3 func_0201bac8(Unk02040018E *a) {
    Vec3 v;
    s32 o1;
    s32 o2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 z3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 m1;
    s32 v7;
    s32 v8;
    s32 m2;
    s32 i;
    s32 j;
    s32 n;

    n = a->mUnk_354 != 0 ? a->mUnk_354->mUnk_18 : 0;
    while (n > 1) {
        v = func_02050244(a, func_0205687c(a->mUnk_04, 1));
        return v;
    }
    Vec3 p = a->mUnk_19ec;
    Vec3 q = a->mUnk_19f8;
    Vec3 w1;
    Vec3 w2;
    o1 = 0;
    o2 = 0;
    if ((a->mUnk_328 & 1) == 0) {
        o1 = 0x800;
    }
    if ((a->mUnk_32a & 1) == 0) {
        o2 = 0x800;
    }
    v.x = p.x + (q.x >> 1) + o1;
    v.y = 0;
    v2 = q.z;
    v1 = p.z;
    v.z = v1 + (v2 >> 1) + o2;
    if (func_02057d9c(&v, -7) == 0) {
        return v;
    }
    i = q.x / 3;
    z3 = v2 / 3;
    v4 = z3 * 2;
    v5 = i * 2;
    m1 = -7;
    for (; i < v5; i += 0x1000) {
        j = z3;
        v6 = p.x + i + o1;
        for (; j < v4; j += 0x1000) {
            w1.x = v6;
            w1.y = 0;
            w1.z = v1 + j + o2;
            if (func_02057d9c(&w1, m1) == 0) {
                return w1;
            }
        }
    }
    v7 = 0;
    v8 = 0;
    m2 = -7;
    for (i = 0; i < q.x; i += 0x1000) {
        j = v7;
        v3 = p.x + i + o1;
        for (; j < v2; j += 0x1000) {
            w2.x = v3;
            w2.y = v8;
            w2.z = v1 + j + o2;
            if (func_02057d9c(&w2, m2) == 0) {
                return w2;
            }
        }
    }
    return v;
}

void func_0201baa4(Unk0201b174 *a) {
    s32 i;
    for (i = 0; i < 32; i++) {
        a->mUnk_004[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        a->mUnk_084[i] = 0;
    }
}

void func_0201ba6c(Unk0201b174 *a, Unk0201b854A *b) {
    s32 i;
    for (i = 0; i < 32; i++) {
        a->mUnk_004[i] = b->mUnk_1544[i];
    }
    for (i = 0; i < 32; i++) {
        a->mUnk_084[i] = b->mUnk_15c4[i];
    }
}

static inline s32 func_0201b944_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0201b944_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

Unk0201b174 *func_0201b944(Unk0201b174 *a) {
    FSFile f;
    Unk020b4f84 g;
    u32 e;
    u8 *d;
    u32 *q;

    a->mUnk_000 = -1;
    a->mUnk_138 = 0;
    a->mUnk_13c = 0;
    a->mUnk_140 = 0;
    a->mUnk_144 = 0;
    a->mUnk_148 = 0x41;
    a->mUnk_14c = 0;
    a->mUnk_150 = 0;
    a->mUnk_154 = 0;
    a->mUnk_158 = 0;
    a->mUnk_15c = 0;
    a->mUnk_160 = 0;
    data_020f18b4 = (Unk020f18b4 *) a;
    func_020cbe2c(&f);
    if (func_020b45b8(&f, data_020e5310) != 0) {
        a->mUnk_140 = (u8 *) func_020b20e8(func_0201b944_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_140, 0);
        DC_FlushRange(a->mUnk_140, func_020b4554(&f));
        e = func_020b4554(&f);
        d = a->mUnk_140;
        func_020b5124(&g);
        func_020b5148(&g, d, e);
        a->mUnk_144 = func_020b4fb0(&g, data_020e532c);
        q = (u32 *) func_020b4fb0(&g, data_020e533c);
        if (q != 0) {
            a->mUnk_148 = *q - 0x1000;
        }
    }
    func_0201b8c0(a);
    func_0201baa4(a);
    if (func_0201b944_inline(&f)) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk0201b174 *func_0201b900(Unk0201b174 *a) {
    if (a->mUnk_138 != 0) {
        func_020b20b0(a->mUnk_138);
    }
    if (a->mUnk_13c != 0) {
        func_020b20b0(a->mUnk_13c);
    }
    if (a->mUnk_140 != 0) {
        func_020b20b0(a->mUnk_140);
    }
    data_020f18b4 = 0;
    return a;
}

void func_0201b8c0(Unk0201b174 *a) {
    if (a->mUnk_138 != 0) {
        func_020b20b0(a->mUnk_138);
        a->mUnk_138 = 0;
        if (a->mUnk_13c != 0) {
            func_020b20b0(a->mUnk_13c);
            a->mUnk_13c = 0;
        }
    }
    a->mUnk_000 = -1;
    a->mUnk_134 = 0;
}

void func_0201b854(Unk0201b174 *a) {
    u8 b[48];
    u8 *c;

    if (a->mUnk_000 >= 0x1039 && a->mUnk_000 <= 0x103f) {
        c = func_020d579c(a->mUnk_164, 0x2f);
        func_020d59ac(b, c != 0 ? c + 1 : a->mUnk_164);
        func_02001fd4(data_020f187c, (const char *) b);
        func_02015588(data_020f18ac, a->mUnk_000);
        func_020154bc(data_020f18ac, a->mUnk_000, 0);
    }
}
