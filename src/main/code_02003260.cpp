#include "main/code_02003260.h"
#include "main/code_02002398.h"
#include "main/code_020058f0.h"
#include "main/code_02012ef4.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020075cc.h"
#include "main/code_0201c21c.h"
#include "main/code_020021e8.h"
#include "main/code_0200568c.h"

s32 func_02003e48(Unk02003260A *a) {
    if (data_020f18b8 != 0) {
        if (func_0201c21c(data_020f18b8, 0x1000d6) == 1) {
            return 0;
        }
    }
    if ((a->mUnk_418 & 0x200000) == 0) {
        return 1;
    }
    return 0;
}

s32 func_02003d78(Unk02003260A *a) {
    u32 f;
    if (func_02003e48(a) != 0) {
        if ((a->mUnk_418 & 0x400000) != 0) {
            return 7;
        }
        if (a->vfunc_dc() != 0) {
            f = a->mUnk_418;
            if ((f & 0x4000000) != 0) {
                return 2;
            }
            if ((f & 0x8000000) != 0) {
                return 4;
            }
            if ((f & 0x10000000) != 0) {
                return 3;
            }
            if ((f & 0x20000000) != 0) {
                return 5;
            }
            if (a->vfunc_08() == 1) {
                return 1;
            }
            if (a->vfunc_08() == 2) {
                return 2;
            }
            if (a->vfunc_08() == 4) {
                return 4;
            }
            if (a->vfunc_08() == 3) {
                return 3;
            }
            if (a->vfunc_08() == 5) {
                return 5;
            }
        }
    }
    return 0;
}

void func_02003d4c(Unk02003260A *a, s32 b) {
    if (b != 0) {
        a->mUnk_418 &= ~0x400;
    } else {
        a->mUnk_418 |= 0x400;
    }
}

s32 func_02003d04(Unk02003260A *a, u32 b, s32 c) {
    if ((a->mUnk_418 & 0x800) != 0 || c != 0) {
        func_020021e8(a->mUnk_2a8, (u32) a->mUnk_38, b);
        a->mUnk_3f4 = b;
        a->mUnk_3f0 = 1;
    }
    return 1;
}

s32 func_02003d00(void) {
    return 0;
}

s32 func_02003ce0(Unk02003260A *a) {
    if (a->mUnk_468 != 0) {
        return a->mUnk_468->vfunc_1c();
    }
    return 0;
}

Unk02003260A *func_02003ca8(Unk02003260A *a) {
    *(const void **) a = data_020e45c4;
    a->mUnk_08 = (u32) data_020e4768;
    a->mUnk_2b8 = (u32) data_020e4780;
    a->mUnk_344 = (u32) data_020e47a8;
    func_0200568c(a);
    return a;
}

void func_02003ca0(u32 *a) {
    *a = 0;
}

void func_02003c88(Unk02003260B *a) {
    *(const void **) a = data_020e4554;
    *(const void **) a = data_020e48a8;
    a->mUnk_04 = 0;
}

UnkStruct_02003b30 *func_02003b30(UnkStruct_02003b30 *a, u32 b) {
    u32 i;
    u32 j;
    Unk02003260A *p;
    Unk02003260A *q;
    Unk02003260B *r;
    Unk02003260B *s;
    s32 k;

    a->mUnk_00 = data_020e42d0;
    a->mUnk_04 = b;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = -1;
    func_020dab14((u8 *) a->mUnk_30, 5, 20, (void (*)(void *)) func_020075fc, func_02003a78);
    func_020dab14((u8 *) a->mUnk_94, 5, 12, (void (*)(void *)) func_020b6494, (void (*)(void *)) func_020b6480);
    data_020f1884 = a;
    a->mUnk_08 = (Unk02003260A *) func_020b20e8(a->mUnk_04 * 0x920);
    q = a->mUnk_08;
    k = 0;
    for (i = 0; i < a->mUnk_04; i++) {
        p = q + i;
        if (p != 0) {
            func_020058f0(p, k);
            *(const void **) p = data_020e45c4;
            p->mUnk_08 = (u32) data_020e4768;
            p->mUnk_2b8 = (u32) data_020e4780;
            p->mUnk_344 = (u32) data_020e47a8;
        }
        if (p != 0) {
            p->vfunc_04();
        }
    }
    a->mUnk_10 = (Unk02003260G *) func_020dac8c(a->mUnk_04, 8, 0, (void (*)(void *)) func_02003ca0, 0);
    a->mUnk_14 = (Unk02003260G *) func_020dac8c(8, 8, 0, (void (*)(void *)) func_02003ca0, 0);
    a->mUnk_18 = 0;
    a->mUnk_0c = (Unk02003260B *) func_020b20e8(a->mUnk_04 * 0x74);
    s = a->mUnk_0c;
    for (j = 0; j < a->mUnk_04; j++) {
        r = s + j;
        if (r != 0) {
            *(const void **) r = data_020e48a8;
            r->mUnk_04 = 1;
            *(const void **) r = data_020e4554;
        }
        if (r != 0) {
            r->vfunc_04();
        }
    }
    for (k = 0; k < 5; k++) {
        func_02007590(&a->mUnk_30[k], data_020dc6ac[k].mUnk_00, 31);
    }
    return a;
}

UnkStruct_02003b30 *func_02003ad8(UnkStruct_02003b30 *a) {
    a->mUnk_00 = data_020e42d0;
    data_020f1884 = 0;
    func_020b20b0(a->mUnk_08);
    func_020b20b0(a->mUnk_14);
    func_020b20b0(a->mUnk_10);
    func_020b20b0(a->mUnk_0c);
    func_020daa10((u8 *) a->mUnk_94, 5, 12, (void (*)(void *)) func_020b6480);
    func_020daa10((u8 *) a->mUnk_30, 5, 20, func_02003a78);
    return a;
}

UnkStruct_02003b30 *func_02003a7c(UnkStruct_02003b30 *a) {
    a->mUnk_00 = data_020e42d0;
    data_020f1884 = 0;
    func_020b20b0(a->mUnk_08);
    func_020b20b0(a->mUnk_14);
    func_020b20b0(a->mUnk_10);
    func_020b20b0(a->mUnk_0c);
    func_020daa10((u8 *) a->mUnk_94, 5, 12, (void (*)(void *)) func_020b6480);
    func_020daa10((u8 *) a->mUnk_30, 5, 20, func_02003a78);
    func_020b20cc(a);
    return a;
}

void func_02003a78(void *a) {}

void func_02003a4c(UnkStruct_02003b30 *a, Unk02003260A *b) {
    b->mUnk_380 = 0;
    if (a->mUnk_1c == 0) {
        b->mUnk_37c = 0;
    } else {
        b->mUnk_37c = a->mUnk_1c;
        a->mUnk_1c->mUnk_380 = b;
    }
    a->mUnk_1c = b;
}

void func_02003a20(UnkStruct_02003b30 *a, Unk02003260A *b) {
    b->mUnk_380 = 0;
    if (a->mUnk_20 == 0) {
        b->mUnk_37c = 0;
    } else {
        b->mUnk_37c = a->mUnk_20;
        a->mUnk_20->mUnk_380 = b;
    }
    a->mUnk_20 = b;
}

void func_020039e0(UnkStruct_02003b30 *a, Unk02003260A *b) {
    if (a->mUnk_1c == b) {
        a->mUnk_1c = b->mUnk_37c;
    }
    if (a->mUnk_20 == b) {
        a->mUnk_20 = b->mUnk_37c;
    }
    if (b->mUnk_380 != 0) {
        b->mUnk_380->mUnk_37c = b->mUnk_37c;
    }
    if (b->mUnk_37c != 0) {
        b->mUnk_37c->mUnk_380 = b->mUnk_380;
    }
}

static inline s32 func_020038c8_inline(Unk02003260A *a, u8 *b) {
    Vec3 v;
    Vec3 w;
    Vec3 t;
    Vec3 *p;

    p = a->vfunc_130();
    v = *p;
    if (b[0x60] == 0) {
        return 0;
    }
    v.y = 0;
    t = func_02053e88(b);
    w = t;
    func_020b141c(&v, &w);
    if ((v.x < 0 ? -v.x : v.x) < 0x1f400 && (v.z < 0 ? -v.z : v.z) < 0x1f400) {
        return 1;
    }
    return 0;
}

void func_020038c8(UnkStruct_02003b30 *a, u8 *b, s32 c) {
    Unk02003260A *p;
    Unk02003260A *q;
    s32 i;
    s32 f;

    data_020f1880++;
    if (data_020f1880 > 0x9b) {
        data_020f1880 = 0;
    }
    func_020025a0(a);
    p = a->mUnk_1c;
    while (p != 0) {
        Unk02003260A *n = p->mUnk_37c;
        if ((p->mUnk_418 & 4) != 0 && p != 0) {
            p->vfunc_04();
        }
        p = n;
    }
    q = a->mUnk_1c;
    while (q != 0) {
        Unk02003260A *n = q->mUnk_37c;
        f = 0;
        for (i = 0; i < c; i++) {
            if ((b + i * 0xbc)[0x60] != 0) {
                if (func_020038c8_inline(q, b + i * 0xbc) != 0) {
                    f = 1;
                    break;
                }
            }
        }
        if (f != 0) {
            q->mUnk_418 |= 1;
        } else {
            q->mUnk_418 &= ~1;
        }
        q = n;
    }
}

Unk02003260A *func_020038b0(UnkStruct_02003b30 *a) {
    Unk02003260A *p;

    p = a->mUnk_20;
    if (p != 0) {
        func_020039e0(a, p);
        return p;
    }
    return 0;
}

u8 func_020038ac(Unk02003260B *a) {
    return a->mUnk_04;
}

Unk02003260B *func_02003878(UnkStruct_02003b30 *a) {
    Unk02003260B *p;
    u32 i;
    Unk02003260B *q;

    p = a->mUnk_0c;
    for (i = 0; i < a->mUnk_04; i++) {
        q = p + i;
        if (q->vfunc_18() == 0) {
            return q;
        }
    }
    return 0;
}

s32 func_02003810(UnkStruct_02003b30 *a, s32 b) {
    Unk02003260G *p;
    u32 i;
    s32 r;
    s32 t;
    s32 u;

    p = a->mUnk_10;
    i = 0;
    r = -1;
    t = 0;
    u = 0;
    for (; i < a->mUnk_04; i++, p++) {
        if (func_02007818(p) != 0) {
            s32 v;
            if (func_02007818(p) != 0) {
                v = (s32) p->mUnk_00;
            } else {
                v = t;
            }
            if (v == b) {
                return i;
            }
        } else if (r == ~u) {
            r = i;
        }
    }
    if (r != -1) {
        func_02007830(a->mUnk_10 + r, (Unk02003260A *) b);
        return r;
    }
    return -1;
}

// non-matching: size: the first argument copy uses r4 and the loop pointer r5, with r4 and r5 exchanged in the other
// code; 4 bytes larger
Unk02003260A *func_02003758(UnkStruct_02003b30 *a, s32 b) {
    Unk02003260G *p;
    s32 i;
    Unk02003260A *q;
    u32 o;

    if (b == -1) {
        return 0;
    }
    if ((u32) b >= 0x4000) {
        p = a->mUnk_14;
        for (i = 0; i < 8; i++, p++) {
            if (func_02007818(p) != 0 && (u32) b == func_020077e0(p)) {
                if (func_02007818(p) != 0) {
                    return p->mUnk_00;
                }
                return 0;
            }
        }
        q = a->mUnk_1c;
        while (q != 0 && (u32) b != q->mUnk_478) {
            q = q->mUnk_37c;
        }
        if (q != 0) {
            func_02007830(a->mUnk_14 + a->mUnk_18, q);
            a->mUnk_18++;
            if (a->mUnk_18 >= 8) {
                a->mUnk_18 = 0;
            }
        }
        return q;
    }
    o = b * 8;
    if (func_02007818((Unk02003260G *) ((u8 *) a->mUnk_10 + o)) != 0) {
        p = (Unk02003260G *) ((u8 *) a->mUnk_10 + o);
        if (func_02007818(p) != 0) {
            return p->mUnk_00;
        }
        return 0;
    }
    return 0;
}

static inline Unk02003260C *func_02003674_inline(Vec3 *c) {
    Unk02003260F *m;
    Unk02003260C **v1;
    s32 i;

    m = data_020f44bc;
    for (i = 0; i < 4; i++) {
        u8 *q = (u8 *) m + i * 4;
        v1 = (Unk02003260C **) (q + 0x6f1c);
        if (*(Unk02003260C **) (q + 0x6f1c) != 0) {
            if ((*(Unk02003260C **) (q + 0x6f1c))->vfunc_34(c) != 0) {
                return *v1;
            }
        }
    }
    return 0;
}

s32 func_02003674(UnkStruct_02003b30 *a, u32 b, Vec3 *c) {
    Unk02003260C *o;
    Unk02003260D s;
    u16 h;
    Unk02003260A *r;

    o = func_02003674_inline(c);
    if (o != 0) {
        h = 0;
        if (b >= 0x4000) {
            h = (u16) b;
            b = func_0204ff5c(o, b);
        }
        if (b != 0) {
            s.mUnk_04 = 2;
            s.mUnk_08 = 0;
            func_020d93b4(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_28 = b;
            s.mUnk_2a = -1;
            s.mUnk_2c = -1;
            s.mUnk_18 = *c;
            s.mUnk_24 = 0;
            r = func_020038b0(data_020f1884);
            if (r != 0) {
                r = func_02012ef4(r, &s, o);
            }
            if (h != 0) {
                r->mUnk_478 = h;
            }
            return func_02003810(a, (s32) r);
        }
    }
    return -1;
}

s32 func_02003568(UnkStruct_02003b30 *a, u32 b) {
    Unk02003260G *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    u8 *v1;

    if (b >= 0x4000) {
        u32 v2 = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 2 && v2 == func_020077e0(p)) {
                return i;
            }
        }
        v1 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v1 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 2 && v2 == q->mUnk_478) {
                return func_02003810(a, (s32) q);
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 2 && b == func_020077ec(p)) {
                return i;
            }
        }
        v1 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v1 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 2 && b == (u32) q->vfunc_10()) {
                return func_02003810(a, (s32) q);
            }
        }
    }
    return -1;
}

s32 func_0200345c(UnkStruct_02003b30 *a, u32 b) {
    Unk02003260G *p;
    u32 i;
    Unk02003260A *q;
    u32 j;
    u8 *v1;

    if (b >= 0x4000) {
        u32 v2 = (u16) b;
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 5 && v2 == func_020077e0(p)) {
                return i;
            }
        }
        v1 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v1 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && v2 == q->mUnk_478) {
                return func_02003810(a, (s32) q);
            }
        }
    } else {
        p = a->mUnk_10;
        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 5 && b == func_020077ec(p)) {
                return i;
            }
        }
        v1 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v1 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && b == (u32) q->vfunc_10()) {
                return func_02003810(a, (s32) q);
            }
        }
    }
    return -1;
}

s32 func_02003260(UnkStruct_02003b30 *a, u32 b, Vec3 *c, s32 d) {
    if (b >= 0x4000) {
        u32 v1 = (u16) b;
        s32 v2 = d << 9;
        Unk02003260G *p = a->mUnk_10;
        u32 i;
        u8 *v3;
        u32 j;
        Unk02003260A *q;

        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 5 && v1 == func_020077e0(p)) {
                Vec3 v;
                Vec3 w;
                v = *func_020077c8(p);
                w = *c;
                func_020b141c(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return i;
                }
            }
        }
        v3 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v3 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && v1 == q->mUnk_478) {
                Vec3 v;
                Vec3 w;
                v = *q->vfunc_130();
                w = *c;
                func_020b141c(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return func_02003810(a, (s32) q);
                }
            }
        }
    } else {
        s32 v2 = d << 9;
        Unk02003260G *p = a->mUnk_10;
        u32 i;
        u8 *v3;
        u32 j;
        Unk02003260A *q;

        for (i = 0; i < a->mUnk_04; i++, p++) {
            if (func_02007818(p) != 0 && func_020077fc(p) == 5 && b == func_020077ec(p)) {
                Vec3 v;
                Vec3 w;
                v = *func_020077c8(p);
                w = *c;
                func_020b141c(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return i;
                }
            }
        }
        v3 = (u8 *) a->mUnk_08;
        for (j = 0; j < a->mUnk_04; j++) {
            q = (Unk02003260A *) (v3 + j * 0x920);
            if (q->mUnk_04 != 0 && q->vfunc_08() == 5 && b == (u32) q->vfunc_10()) {
                Vec3 v;
                Vec3 w;
                v = *q->vfunc_130();
                w = *c;
                func_020b141c(&v, &w);
                if (VEC_Mag(&v) < v2) {
                    return func_02003810(a, (s32) q);
                }
            }
        }
    }
    return -1;
}
