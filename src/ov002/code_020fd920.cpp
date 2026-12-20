#include "ov002/code_020fd920.h"
#include "main/code_02002e6c.h"
#include "main/code_020029a8.h"
#include "main/code_02008c90.h"
#include "main/code_020586a8.h"
#include "main/code_020585a8.h"
#include "main/code_02056854.h"
#include "main/code_0204fef8.h"
#include "main/code_020b132c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b126c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_0201b854.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0204efa8.h"
#include "main/code_02002398.h"

// non-matching: size, frame: the three 12-byte member copies at +0x114..+0x13c load and store each word through r1; the
// other form is ldmia/stmia of two words plus one ldr/str through r3 and r4; 36 bytes larger
void func_ov002_020fdcb4(void *a, Unk02003260A *b, Unk02003260A *c) {
    Vec3 o;
    Vec3 w;
    Vec3 v;
    Vec3 u;
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    Unk020fd920B s;
    s32 n;
    s32 i;
    w = *b->vfunc_130();
    t1 = *c->vfunc_130();
    func_020b141c(&w, &t1);
    if (func_020b126c(&w) < 0x4000) {
        o = *b->vfunc_130();
    } else {
        func_020b12fc(&w, 0x4000);
        t2 = *c->vfunc_130();
        func_020b1434(&w, &t2);
        o = w;
        t3 = *b->vfunc_130();
        func_020b141c(&w, &t3);
        n = func_020b126c(&w) / 0x2000 + 1;
        func_020b1344(&w, n << 12);
        v = *b->vfunc_130();
        u = v;
        func_020b1434(&u, &w);
        s.mUnk_00 = b->mUnk_2fc;
        s.mUnk_04 = b->mUnk_300;
        s.mUnk_08 = b->mUnk_304;
        s.mUnk_0c = b->mUnk_308;
        s.mUnk_10 = b->mUnk_30c;
        s.mUnk_14 = b->mUnk_310;
        s.mUnk_15 = b->mUnk_311;
        s.mUnk_18 = b->mUnk_314;
        s.mUnk_24 = *(Vec3 *) b->mUnk_320;
        s.mUnk_30 = b->mUnk_32c;
        s.mUnk_3c = b->mUnk_338;
        s.mUnk_40 = b->mUnk_33c;
        s.mUnk_44 = b->mUnk_340;
        if (func_0205880c((Unk02058450E *) &s, (Unk02003260C *) b->mUnk_2f8) != 0) {
            for (i = 0; i < n; i++) {
                if (func_01ffc51c(&s, &v, &u) != 0) {
                    Vec3 t4 = s.mUnk_18;
                    o = t4;
                    break;
                } else {
                    func_020b144c(&v, &u);
                    func_020b1434(&u, &w);
                }
            }
            func_020587e8(&s);
        }
    }
    func_02002af4(data_020f1884, b, &o);
}

void func_ov002_020fdc80(void *a, Unk02003260A *b, Unk02003260A *c) {
    UnkStruct_02003b30 *d;
    b->mUnk_2fc = 1;
    d = data_020f1884;
    func_02002af4(d, b, c->vfunc_130());
}

// non-matching: size, frame: 0xac bytes vs 0xb0; at +0x6c the sub order of ldr r0 [r0, #8] then ldr r1 [sp, #28] then
// subs r0, r0, r1 vs ldr r1 [r0, #8] then ldr r0 [sp, #28] then subs r0, r1, r0; the load of [sp, #4] at +0x76 into r2
// vs r1; 24 words differ
Vec3 func_ov002_020fdbd0(Unk02040018E *a, Vec3 *b) {
    Vec3 v1 = *b;
    s32 v2;
    s32 n;
    s32 i;
    s32 d;
    s32 e;
    v1.z -= 0x10000;
    v2 = 0x7fffffff;
    if (a->mUnk_354 != 0) {
        n = a->mUnk_354->mUnk_18;
    } else {
        n = 0;
    }
    for (i = 1; i < n; i++) {
        s32 r = func_0205687c((u8 *) a + 4, i);
        if (((Unk02048accK *) r)->mUnk_0d != 0) {
            Vec3 p = func_02050244(a, r);
            d = p.x - b->x;
            if (d < 0) {
                d = -d;
            }
            if (d < 0x4000) {
                e = b->z;
                e -= p.z;
                if (e > 0 && v2 > e) {
                    v1.x = p.x;
                    v1.y = p.y;
                    v1.z = p.z;
                    v2 = e;
                }
            }
        }
    }
    return v1;
}

Vec3 func_ov002_020fdb98(UnkStruct_020346f0 *a, Unk02092d04 *b) {
    a->vfunc_51();
    Vec3 t = func_02090f98(b, a);
    return t;
}

void func_ov002_020fdb90(Unk02092d04 *a, UnkStruct_0200568c *b) {
    func_02090f38(a, b);
}

s32 func_ov002_020fdb88(Unk02092d04 *a) {
    return func_02090f2c(a);
}

void func_ov002_020fdb80(Unk02092d04 *a, UnkStruct_0200568c *b) {
    func_02090eb8(a, b);
}

void func_ov002_020fdb6c(UnkStruct_020346f0 *a, Unk02092d04 *b) {
    a->vfunc_52();
    func_02090e88(b);
}

Vec3 func_ov002_020fd94c(Unk02003260C *a, Vec3 *b, Vec3 *c) {
    Unk020fd920B s;
    Vec3 v;
    Vec3 r;
    Vec3 w;
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    Vec3 t4;
    Vec3 t5;
    Vec3 t6;
    Vec3 t7;
    Vec3 t8;
    Vec3 t9;
    s32 v1;
    s32 v2;
    s.mUnk_00 = 0;
    s.mUnk_44 = 0;
    s.mUnk_04 = 0x800;
    s.mUnk_08 = func_02058668((s32) &s, 0x800);
    s.mUnk_0c = 6;
    s.mUnk_10 = 0;
    s.mUnk_14 = 0;
    s.mUnk_15 = 0;
    s.mUnk_3c = 0;
    s.mUnk_40 = 0;
    v.x = c->x;
    v.y = c->y;
    v.z = c->z;
    w.x = b->x;
    w.y = b->y;
    w.z = b->z;
    func_020b141c(&v, &w);
    v.y = 0;
    if (func_020b126c(&v) > 0) {
        func_020b132c(&v);
    }
    r.z = 0;
    r.y = 0;
    r.x = 0;
    func_0205880c((Unk02058450E *) &s, a);
    v2 = v.z < 0 ? -v.z : v.z;
    v1 = v.x < 0 ? -v.x : v.x;
    if (v1 > v2) {
        if (v.x > 0) {
            t1 = *c;
            func_020b144c(&r, &t1);
            r.x += 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        } else {
            t2 = *c;
            func_020b144c(&r, &t2);
            r.x -= 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        }
        if (v.z > 0) {
            t3 = *c;
            func_020b144c(&r, &t3);
            r.z += 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        } else {
            t4 = *c;
            func_020b144c(&r, &t4);
            r.z -= 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        }
    } else {
        if (v.z > 0) {
            t5 = *c;
            func_020b144c(&r, &t5);
            r.z += 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        } else {
            t6 = *c;
            func_020b144c(&r, &t6);
            r.z -= 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        }
        if (v.x > 0) {
            t7 = *c;
            func_020b144c(&r, &t7);
            r.x += 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        } else {
            t8 = *c;
            func_020b144c(&r, &t8);
            r.x -= 0x2000;
            if (func_020587c8(&s, &r) != 0) {
                goto done;
            }
        }
    }
    t9 = *c;
    func_020b144c(&r, &t9);
done:
    func_020587e8(&s);
    return r;
}

s32 func_ov002_020fd938(Unk020fb90c *a) {
    if (a->mUnk_4d4 != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_020fd924(Unk020fb90c *a) {
    if (a->mUnk_4d4 == 0) {
        return 1;
    }
    return 0;
}

s32 func_ov002_020fd920(Unk020fb90c *a) {
    return 0;
}
