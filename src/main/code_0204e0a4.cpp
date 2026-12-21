#include "main/code_0204e0a4.h"
#include "main/code_020b2bb8.h"
#include "code_020c1504.h"
#include "main/code_0204efa8.h"
#include "main/code_020346f0.h"

#pragma thumb off

struct Unk0204e0a4C {
    Vec3 m;
};

void func_0204e0a4(MapSnatch *a) {
    Unk020b2bfc x;
    Vec3 d;
    Vec3 e;
    Unk0204e0a4A b[32];
    Unk0204e0a4B c[19];
    s32 i;
    s32 o;
    s32 j4;
    s32 m2;
    s32 j;
    s32 l;
    s32 m;
    s32 r;
    s32 n;
    s32 p;
    s32 s;
    s32 o1;
    s32 v9;
    s32 l0;
    s32 z;
    s32 t2;
    s32 j1;
    s32 m1;
    x.mUnk_00 = 1;
    x.mUnk_04 = 1;
    if (a->mUnk_1cb8 == 0) {
        return;
    }
    n = 0;
    r = -1;
    for (i = 0; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_00 == 0) {
            continue;
        }
        if (a->mUnk_1cbc[i].mUnk_12 != 0) {
            r = i;
            continue;
        }
        for (j = 0; j < n; j++) {
            UnkStruct_020346f0 *v = b[j].mUnk_00;
            if (v->vfunc_33() > a->mUnk_1cbc[i].mUnk_00->vfunc_33()) {
                break;
            }
            if (v->vfunc_33() == a->mUnk_1cbc[i].mUnk_00->vfunc_33()) {
                if (v->vfunc_5() > a->mUnk_1cbc[i].mUnk_00->vfunc_5()) {
                    break;
                }
            }
        }
        for (l = n; l > j; l--) {
            b[l].mUnk_00 = b[l - 1].mUnk_00;
            b[l].mUnk_04 = b[l - 1].mUnk_04;
            b[l].mUnk_06 = b[l - 1].mUnk_06;
            b[l].mUnk_08 = b[l - 1].mUnk_08;
            b[l].mUnk_0a = b[l - 1].mUnk_0a;
        }
        b[j].mUnk_00 = a->mUnk_1cbc[i].mUnk_00;
        b[j].mUnk_06 = i;
        b[j].mUnk_04 = b[j].mUnk_00->mUnk_368 + 4;
        n++;
    }
    v9 = 0;
    if (n > 0) {
        c[0].mUnk_06 = 0;
        c[0].mUnk_00 = b[0].mUnk_00->vfunc_33();
        for (j = 1; j < n; j++) {
            UnkStruct_020346f0 *v = b[j].mUnk_00;
            if (c[v9].mUnk_00 != v->vfunc_33()) {
                c[v9].mUnk_07 = j - 1;
                v9++;
                c[v9].mUnk_06 = j;
                c[v9].mUnk_00 = v->vfunc_33();
            }
        }
        c[v9].mUnk_07 = n - 1;
        v9++;
    }
    for (j1 = 0; j1 < v9; j1++) {
        s32 q = c[j1].mUnk_07;
        q -= c[j1].mUnk_06;
        l0 = q + 1;
        if (l0 == 1) {
            Unk0204e0a4A *u = &b[c[j1].mUnk_06];
            u->mUnk_08 = u->mUnk_04;
            u->mUnk_0a = func_020b2bb8(&x, 18);
        } else {
            for (s32 m0 = 0; m0 < l0; m0++) {
                if (m0 & 1) {
                    b[m0 + c[j1].mUnk_06].mUnk_0a = 18;
                } else {
                    b[m0 + c[j1].mUnk_06].mUnk_0a = -18;
                }
            }
            b[c[j1].mUnk_06].mUnk_08 = ((Unk0204e0a4A *) b)[c[j1].mUnk_06].mUnk_04;
            for (s32 m0 = 1; m0 < l0; m0++) {
                Unk0204e0a4A *v;
                Unk0204e0a4A *u;
                u = &b[m0 + c[j1].mUnk_06];
                v = &b[m0 + c[j1].mUnk_06 - 1];
                s32 y = u->mUnk_04;
                z = v->mUnk_04;
                s32 w = z + y;
                s32 t;
                if (z < y) {
                    z = y;
                }
                if (w > 36) {
                    t = FX_Sqrt((w * w << 12) - 0x510000) >> 12;
                    if (t < z) {
                        t = z;
                    }
                } else {
                    t = z;
                }
                u->mUnk_08 = t + v->mUnk_08;
            }
        }
        c[j1].mUnk_04 = (b[c[j1].mUnk_07].mUnk_08 + b[c[j1].mUnk_07].mUnk_04) -
                        (b[c[j1].mUnk_06].mUnk_08 - b[c[j1].mUnk_06].mUnk_04);
    }
    s = 0;
    for (j = 0; j < v9; j++) {
        s += c[j].mUnk_04;
    }
    if (r != -1) {
        UnkStruct_020346f0 *v = a->mUnk_1cbc[r].mUnk_00;
        b[n].mUnk_00 = v;
        b[n].mUnk_06 = r;
        b[n].mUnk_04 = v->mUnk_368 + 4;
        b[n].mUnk_08 = b[n].mUnk_04;
        b[n].mUnk_0a = 0;
        p = s >> 1;
        o1 = 0;
        for (l = 0; l < v9; l++) {
            o1 += c[l].mUnk_04;
            if (o1 > p) {
                break;
            }
        }
        for (m = v9; m > l; m--) {
            c[m].mUnk_00 = c[m - 1].mUnk_00;
            c[m].mUnk_04 = c[m - 1].mUnk_04;
            c[m].mUnk_06 = c[m - 1].mUnk_06;
            c[m].mUnk_07 = c[m - 1].mUnk_07;
        }
        c[l].mUnk_00 = 0;
        c[l].mUnk_04 = b[n].mUnk_04 << 1;
        c[l].mUnk_06 = n;
        c[l].mUnk_07 = n;
        v9++;
    }
    s = 0;
    for (j = 0; j < v9; j++) {
        m1 = c[j].mUnk_06;
        s32 t = c[j].mUnk_07;
        for (; m1 <= t; m1++) {
            b[m1].mUnk_08 += 2;
        }
        c[j].mUnk_04 += 4;
        s += c[j].mUnk_04;
    }
    if (s > 224) {
        o = 0xe0000 / s;
        p = 0x2000;
    } else if (s >= 128) {
        p = ((256 - s) >> 1) << 9;
        o = 0x1000;
    } else {
        o = 0x80000 / s;
        p = 0x8000;
    }
    *(Unk0204e0a4C *) &d = *(Unk0204e0a4C *) &a->mUnk_19ec;
    d.x += 0x1000;
    d.z += 0x60800;
    d.x += p;
    d.z += 0xb400;
    for (j4 = 0; j4 < v9; j4++) {
        m2 = c[j4].mUnk_06;
        t2 = c[j4].mUnk_07;
        for (; m2 <= t2; m2++) {
            *(Unk0204e0a4C *) &e = *(Unk0204e0a4C *) &d;
            s32 g = b[m2].mUnk_08 << 9;
            e.x += MUL_FIXED12_ROUNDED(g, o);
            e.z -= b[m2].mUnk_0a << 9;
            s32 q = b[m2].mUnk_06;
            a->mUnk_1cbc[q].mUnk_00->vfunc_74(&e);
            Vec3 *w = &a->mUnk_1cbc[q].mUnk_04;
            *w = e;
        }
        s32 g = c[j4].mUnk_04 << 9;
        d.x += MUL_FIXED12_ROUNDED(g, o);
    }
}
