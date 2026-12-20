#include "main/code_0205ed84.h"
#include "main/code_0205f2c4.h"
#include "code_020c1734.h"
#include "code_020c1750.h"
#include "main/code_020b187c.h"
#include "main/code_0204efa8.h"
#include "main/code_020346f0.h"

#pragma thumb off

void func_0205ed84(Unk0205ed84 *a, s32 b) {
    a->mUnk_28++;
    a->mUnk_1c = a->mUnk_1c + b - a->mUnk_20;
}

// non-matching: size: 4 bytes larger (0x84 vs 0x80); the node pointer is in lr and the running minimum in r4, the other
// way round in r4 and lr; 23 words differ
Unk0205ed84C *func_0205eda8(Unk0205ed84 *a) {
    Unk0205ed84C *n = a->mUnk_04->mUnk_08;
    s32 d;
    s32 e;
    s32 f;
    s32 g;

    if (n == 0) {
        return n;
    }
    e = n->mUnk_00[4].mUnk_08 - a->mUnk_34;
    if (e < 0) {
        e = -e;
    }
    f = n->mUnk_00[4].mUnk_04 - a->mUnk_30;
    if (f < 0) {
        f = -f;
    }
    d = f + e;
    while (n->mUnk_04 != 0) {
        Unk0205ed84C *m = n->mUnk_04;
        g = m->mUnk_00[4].mUnk_08 - a->mUnk_34;
        if (g < 0) {
            g = -g;
        }
        e = m->mUnk_00[4].mUnk_04 - a->mUnk_30;
        if (e < 0) {
            e = -e;
        }
        e = e + g;
        if (e < d) {
            d = e;
        }
        n = m;
    }
    return n;
}

Vec3 *func_0205ee28(Unk0205ed84 *a) {
    Unk0205ed84G g;
    s32 t = func_020c1734(a->mUnk_1c, a->mUnk_20);
    Vec3 v = a->mUnk_38;

    g.mUnk_00 = a->mUnk_08;
    func_0205f058(&g, a->mUnk_28, t, &a->mUnk_38);
    VEC_Distance(&v, &a->mUnk_38);
    return &a->mUnk_38;
}

void func_0205ee84(Unk0205ed84 *a, s32 b) {
    Unk0205ed84C *n;
    s32 d = b - a->mUnk_18;
    s32 t;

    a->mUnk_20 = func_020c1734(0x40000, a->mUnk_08->mUnk_00);
    t = a->mUnk_1c + d;
    if (t > a->mUnk_20) {
        if ((a->mUnk_2c & 2) != 0) {
            if ((a->mUnk_08 + a->mUnk_28)[1].mUnk_00 == 0) {
                a->mUnk_1c = a->mUnk_20;
                a->mUnk_2c |= 1;
            } else {
                func_0205ed84(a, d);
            }
        } else if ((a->mUnk_08 + a->mUnk_28)[4].mUnk_00 != 0) {
            func_0205ed84(a, d);
        } else {
            n = func_0205eda8(a);
            if (n != 0) {
                a->mUnk_04 = n;
                a->mUnk_28 = 0;
                a->mUnk_1c = a->mUnk_1c + d - a->mUnk_20;
                a->mUnk_08 = a->mUnk_04->mUnk_00;
            } else {
                func_0205ed84(a, d);
                a->mUnk_2c |= 2;
            }
        }
    } else {
        a->mUnk_1c = t;
    }
    a->mUnk_18 = b;
}

void func_0205ef9c(Unk0205ed84 *a, Vec3 *b) {
    a->mUnk_30 = b->x;
    a->mUnk_34 = b->z;
}

Unk0205ed84 *func_0205efb0(Unk0205ed84 *a, UnkStruct_020519cc *b) {
    a->mUnk_08 = 0;
    a->mUnk_0c = b;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_30 = 0;
    a->mUnk_34 = 0;
    a->mUnk_00 = func_0205f2c4();
    if (a->mUnk_00 != 0) {
        func_0205f170(a->mUnk_00, a->mUnk_0c);
        a->mUnk_10 = 0;
        a->mUnk_04 = a->mUnk_00->mUnk_00[a->mUnk_10];
        a->mUnk_08 = a->mUnk_04->mUnk_00;
        a->mUnk_2c = 0;
        a->mUnk_38.x = a->mUnk_08->mUnk_04;
        a->mUnk_38.y = a->mUnk_08->mUnk_08;
        a->mUnk_38.z = 0;
    }
    return a;
}

void func_0205f058(Unk0205ed84G *a, s32 b, s32 c, Vec3 *d) {
    Unk0205ed84B v1[4];
    Unk0205ed84B *r = a->mUnk_00 + b;

    if (r[1].mUnk_00 == 0) {
        func_0205f118(a, b - 3, v1);
        func_020b187c(d, v1, c);
    } else if (r[2].mUnk_00 == 0) {
        func_0205f118(a, b - 2, v1);
        func_020b1b08(d, v1, c);
    } else if (r[3].mUnk_00 == 0) {
        func_0205f118(a, b - 1, v1);
        func_020b1dd8(d, v1, c);
    } else {
        func_0205f118(a, b, v1);
        func_020b1dd8(d, v1, c);
    }
}

void func_0205f118(Unk0205ed84G *a, s32 b, Unk0205ed84B *c) {
    u32 i;

    for (i = 0; i < 4; i++) {
        c[i].mUnk_00 = (a->mUnk_00 + b)[i].mUnk_04;
        c[i].mUnk_04 = (a->mUnk_00 + b)[i].mUnk_08;
        c[i].mUnk_08 = 0;
    }
}

void func_0205f170(Unk0205ed84H *a, UnkStruct_020519cc *b) {
    s32 i;
    Unk0205ed84C **l;
    s32 z;

    if (a->mUnk_04 == b) {
        return;
    }
    l = a->mUnk_00;
    Vec3 v = b->mUnk_19ec;
    z = v.y;
    for (i = 0; l[i] != 0; i++) {
        func_0205f1f0(l[i], a->mUnk_08, a->mUnk_0c, v.x, z);
    }
    a->mUnk_04 = b;
    a->mUnk_08 = v.x;
    a->mUnk_0c = z;
}

void func_0205f1f0(Unk0205ed84C *a, s32 b, s32 c, s32 d, s32 e) {
    if (a == 0) {
        return;
    }
    func_0205f26c(a->mUnk_00, b, c, d, e);
    if (a->mUnk_04 != 0) {
        func_0205f1f0(a->mUnk_04, b, c, d, e);
    }
    if (a->mUnk_08 != 0) {
        func_0205f1f0(a->mUnk_08, b, c, d, e);
    }
}

void func_0205f26c(Unk0205ed84B *a, s32 b, s32 c, s32 d, s32 e) {
    s32 i;

    if (a == 0) {
        return;
    }
    for (i = 0; a[i].mUnk_00 != 0; i++) {
        a[i].mUnk_04 = d + a[i].mUnk_04 - b;
        a[i].mUnk_08 = e + a[i].mUnk_08 - c;
    }
}
