#include "main/code_0206d4e8.h"
#include "main/code_0206cb2c.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_02090a4c.h"
#include "main/code_02090bd4.h"
#include "main/code_0206c2fc.h"
#include "fixed_vector_math.h"
#include "main/code_020519cc.h"
#include "main/code_02090a0c.h"

#pragma thumb off

void func_0206d4e8(Unk020655e0B *a) {
    u32 i;
    s32 r;
    Unk020f4730 *p;
    Unk02090a0c *q;
    s32 k;
    func_0206df10(a);
    if (a->mUnk_33a_7 != 0 && data_020f4730 != 0) {
        Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
        r = a->mUnk_2cc >> 4;
        if (a->mUnk_2e8 != 0x1000) {
            r = MUL_FIXED12_ROUNDED(r, a->mUnk_2e8);
        }
        v.y = 0;
        p = data_020f4730;
        for (i = 0; i < 12; i++) {
            if (p->mUnk_98[i] == 0) {
                k = i * 0x34;
                p->mUnk_98[i] = 1;
                ((Unk02090a0c *) (p->mUnk_94 + k))->mUnk_33 = 0;
                func_02090a4c((Unk02090a0c *) (p->mUnk_94 + k), r);
                func_02090bd4((Unk02090bd4 *) (p->mUnk_94 + k), 0x20);
                q = (Unk02090a0c *) (p->mUnk_94 + k);
                q->mUnk_04.x = v.x;
                q->mUnk_04.y = v.y;
                q->mUnk_04.z = v.z;
                break;
            }
        }
    }
    switch (a->mUnk_337_4) {
        case 1:
            func_0206dc88(a);
            break;
        case 2:
            func_0206dbec(a);
            break;
        case 3:
            func_0206dbd0(a);
            break;
        case 5:
            func_0206da70(a);
            break;
        case 6:
            func_0206d93c(a);
            break;
        case 7:
            func_0206d8dc(a);
            break;
        case 8:
            func_0206d874(a);
            break;
        case 9:
            func_0206d768(a);
            break;
        case 10:
            func_0206d6ac(a);
            break;
    }
}

void func_0206d6ac(Unk020655e0B *a) {
    UnkStruct_020346f0 *p = (UnkStruct_020346f0 *) (func_02007818(&a->mUnk_34c) != 0 ? a->mUnk_34c : 0);
    if (p != 0) {
        Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
        Vec3 w = *p->vfunc_76();
        w.x += a->mUnk_2d8.x;
        w.y = v.y;
        w.z += a->mUnk_2d8.z;
        func_0206d810(a, 0, &w);
        func_0200702c((Unk02007010 *) a, &w);
        func_0206c2fc(a, p->mUnk_2a8[1], p->mUnk_404);
    }
}

void func_0206d768(Unk020655e0B *a) {
    UnkStruct_020346f0 *p = (UnkStruct_020346f0 *) (func_02007818(&a->mUnk_34c) != 0 ? a->mUnk_34c : 0);
    if (p != 0) {
        Vec3 v = *p->vfunc_76();
        v.x += a->mUnk_2d8.x;
        v.y += a->mUnk_2d8.y;
        v.z += a->mUnk_2d8.z;
        func_0206d810(a, p, &v);
        func_0200702c((Unk02007010 *) a, &v);
        func_0206c2fc(a, p->mUnk_2a8[1], p->mUnk_404);
    }
}

void func_0206d810(Unk020655e0B *a, UnkStruct_020346f0 *b, Vec3 *c) {
    if (a->mUnk_33b_7 == 0) {
        return;
    }
    c->x += (a->mUnk_2a0.mUnk_0a >> 8) << 9;
    c->y += (a->mUnk_2a0.mUnk_0c >> 8) << 9;
    if (b != 0) {
        c->y -= (b->mUnk_2b4 >> 8) << 9;
    }
}

void func_0206d874(Unk020655e0B *a) {
    func_0206dc88(a);
    a->mUnk_2c0 -= FX_DivS32(a->mUnk_2c0, a->mUnk_340);
    a->mUnk_2c4 -= FX_DivS32(a->mUnk_2c4, a->mUnk_340);
    a->mUnk_2c8 -= FX_DivS32(a->mUnk_2c8, a->mUnk_340);
    if ((u32) a->mUnk_340 > 1) {
        a->mUnk_340--;
    }
}

void func_0206d8dc(Unk020655e0B *a) {
    func_0206dc08(a, 1);
    a->mUnk_348 += a->mUnk_340;
    if (a->mUnk_348 > 0 || a->mUnk_50 > 0) {
        a->mUnk_340 -= a->mUnk_344;
    } else {
        a->mUnk_339_3 = 2;
    }
}

void func_0206d93c(Unk020655e0B *a) {
    s32 v;
    s32 r;
    s32 t;
    if (a->mUnk_2b6 != 0x127) {
        t = a->mUnk_348;
        if (t < 0) {
            t = -t;
        }
        v = data_020df688[((((t << 16) / 0x6488) & 0xffff) >> 4) * 2 + 1];
    } else if (a->mUnk_348 >= 0) {
        v = data_020df688[((((a->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    } else {
        v = -data_020df688[((((-a->mUnk_348 << 16) / 0x6488) & 0xffff) >> 4) * 2];
    }
    r = MUL_FIXED12_ROUNDED(v, a->mUnk_340);
    a->mUnk_348 = a->mUnk_348 + a->mUnk_344;
    t = a->mUnk_348;
    if (t > 0x6488) {
        func_0206c598(a);
        a->mUnk_348 = t - 0x6488;
    }
    func_0206dc88(a);
    a->mUnk_50 += r;
}

void func_0206da70(Unk020655e0B *a) {
    Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
    v.x += a->mUnk_2c0;
    v.y += a->mUnk_2c4;
    v.z += a->mUnk_2c8;
    func_0200702c((Unk02007010 *) a, &v);
    if (a->mUnk_2b8 == a->mUnk_2ba) {
        a->mUnk_2c0 = a->mUnk_340;
        a->mUnk_2c4 = a->mUnk_344;
        a->mUnk_2c8 = a->mUnk_348;
    } else if (a->mUnk_2b8 > a->mUnk_2ba) {
        a->mUnk_340 = -a->mUnk_2c0;
        a->mUnk_344 = -a->mUnk_2c4;
        a->mUnk_348 = -a->mUnk_2c8;
        a->mUnk_2c0 -= FX_DivS32(a->mUnk_2c0, a->mUnk_2b8 - a->mUnk_2ba);
        a->mUnk_2c4 -= FX_DivS32(a->mUnk_2c4, a->mUnk_2b8 - a->mUnk_2ba);
        a->mUnk_2c8 -= FX_DivS32(a->mUnk_2c8, a->mUnk_2b8 - a->mUnk_2ba);
    } else {
        a->mUnk_2c0 += a->mUnk_340;
        a->mUnk_2c4 += a->mUnk_344;
        a->mUnk_2c8 += a->mUnk_348;
    }
}

void func_0206dbd0(Unk020655e0B *a) {
    func_0206dc08(a, 0);
    func_0206dcf0(a);
}

void func_0206dbec(Unk020655e0B *a) {
    func_0206dc08(a, 1);
    func_0206dcf0(a);
}

void func_0206dc08(Unk020655e0B *a, s32 b) {
    Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
    v.x += a->mUnk_2c0 >> 1;
    v.z += a->mUnk_2c8 >> 1;
    if (b != 0) {
        v.y += a->mUnk_340;
    } else {
        v.y -= a->mUnk_340;
    }
    func_0200702c((Unk02007010 *) a, &v);
}

void func_0206dc88(Unk020655e0B *a) {
    Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
    v.x += a->mUnk_2c0;
    v.y += a->mUnk_2c4;
    v.z += a->mUnk_2c8;
    func_0200702c((Unk02007010 *) a, &v);
}

void func_0206dcf0(Unk020655e0B *a) {
    a->mUnk_348 += a->mUnk_340;
    if (a->mUnk_348 > 0) {
        a->mUnk_340 -= a->mUnk_344;
    } else {
        a->mUnk_339_3 = 2;
    }
}

void func_0206dd2c(Unk020655e0B *a) {
    switch (a->mUnk_339_0) {
        case 0:
            return;
        case 1:
            func_0206d4e8(a);
            func_0206dd74(a);
            a->mUnk_334++;
            break;
        case 2:
            break;
    }
}

// non-matching: size: 4 bytes larger; the loads at +0x2c4 and +0x2c8 of the argument go through r4 (ldr #708, #712),
// the other has them through r2 set by add r2, r4, #704 before the last smull
void func_0206dd74(Unk020655e0B *a) {
    Unk0206e45c *p;
    s32 f;
    s32 e;
    s32 g;
    if (a->mUnk_302 != 0) {
        Vec3 v = *((UnkStruct_0206cb2c *) a)->func_v2();
        p = func_0206e45c(a);
        if (p != 0) {
            p->mUnk_48 = a->mUnk_2f8;
            p->mUnk_45 = a->mUnk_302;
            v.x += a->mUnk_308;
            v.z += a->mUnk_30a;
            p->mUnk_00.x = v.x;
            p->mUnk_00.y = v.y;
            p->mUnk_00.z = v.z;
            e = a->mUnk_2cc >> 4;
            f = e;
            if (a->mUnk_30c != 0x1000) {
                f = MUL_FIXED12_ROUNDED(f, a->mUnk_30c);
            }
            g = a->mUnk_2e8;
            if (g != 0x1000) {
                f = MUL_FIXED12_ROUNDED(f, g);
            }
            if (a->mUnk_310 != 0x1000) {
                e = MUL_FIXED12_ROUNDED(e, a->mUnk_310);
            }
            if (g != 0x1000) {
                e = MUL_FIXED12_ROUNDED(e, g);
            }
            p->mUnk_18 = f;
            p->mUnk_1c = e;
            p->mUnk_24 = MUL_FIXED12_ROUNDED(p->mUnk_20, p->mUnk_18);
            p->mUnk_28 = MUL_FIXED12_ROUNDED(p->mUnk_20, p->mUnk_1c);
            p->mUnk_0c.x = a->mUnk_2c0;
            p->mUnk_0c.y = a->mUnk_2c4;
            p->mUnk_0c.z = a->mUnk_2c8;
            p->mUnk_34 = a;
        }
    }
}
