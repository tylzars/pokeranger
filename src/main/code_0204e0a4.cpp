#include "main/code_0204e0a4.h"
#include "main/code_020b2bb8.h"
#include "code_020c1504.h"
#include "main/code_0204efa8.h"
#include "main/code_020346f0.h"

#pragma thumb off

struct Unk0204e0a4C {
    Vec3 m;
};

// non-matching: frame, regs, order: the ldrb of byte 6 before byte 7 at +0x29c vs byte 7 before byte 6; the sum in r3
// at +0x43c vs r4; add fp, sl, r0 and ldr r5, [fp, r6] at +0x484 vs mla r1 and ldr r5, [r2, #3260]; 200 words differ
// (first +0x298)
void func_0204e0a4(MapSnatch *a) {
    Unk020b2bfc x;
    Vec3 d;
    Vec3 e;
    Unk0204e0a4A b[32];
    Unk0204e0a4B c[19];
    s32 f = 18;
    s32 g = -18;
    s32 h = 0;
    s32 k = 1;
    s32 i;
    s32 j;
    s32 l;
    s32 m;
    s32 r;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 s;
    s32 v9;
    s32 l0;
    s32 m0;
    s32 m2;
    s32 t2;
    s32 z;
    s32 t;
    x.mUnk_00 = 1;
    x.mUnk_04 = 1;
    if (a->mUnk_1cb8 == 0) {
        return;
    }
    n = 0;
    i = 0;
    q = 0;
    r = -1;
    for (; i < a->mUnk_1cb8; i++) {
        if (a->mUnk_1cbc[i].mUnk_00 == 0) {
            continue;
        }
        if (a->mUnk_1cbc[i].mUnk_12 != 0) {
            r = i;
            continue;
        }
        for (j = q; j < n; j++) {
            UnkStruct_020346f0 *v = b[j].mUnk_00;
            u32 w = v->vfunc_33();
            u32 w2 = a->mUnk_1cbc[i].mUnk_00->vfunc_33();
            if (w > w2) {
                break;
            }
            w = v->vfunc_33();
            w2 = a->mUnk_1cbc[i].mUnk_00->vfunc_33();
            if (w == w2) {
                s32 y = v->vfunc_5();
                s32 y2 = a->mUnk_1cbc[i].mUnk_00->vfunc_5();
                if (y > y2) {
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
    for (j = 0; j < v9; j++) {
        l0 = c[j].mUnk_07 - c[j].mUnk_06 + 1;
        if (l0 == 1) {
            Unk0204e0a4A *u = &b[c[j].mUnk_06];
            u->mUnk_08 = u->mUnk_04;
            u->mUnk_0a = func_020b2bb8(&x, f);
        } else {
            for (m0 = h; m0 < l0; m0++) {
                if (m0 & 1) {
                    b[m0 + c[j].mUnk_06].mUnk_0a = f;
                } else {
                    b[m0 + c[j].mUnk_06].mUnk_0a = g;
                }
            }
            b[c[j].mUnk_06].mUnk_08 = b[c[j].mUnk_06].mUnk_04;
            for (m0 = k; m0 < l0; m0++) {
                s32 y = b[m0 + c[j].mUnk_06].mUnk_04;
                z = b[m0 + c[j].mUnk_06 - 1].mUnk_04;
                s32 w = z + y;
                if (z < y) {
                    z = y;
                }
                s32 t;
                if (w > 36) {
                    t = FX_Sqrt((w * w << 12) - 0x510000) >> 12;
                    if (t < z) {
                        t = z;
                    }
                } else {
                    t = z;
                }
                b[m0 + c[j].mUnk_06].mUnk_08 = t + b[m0 + c[j].mUnk_06 - 1].mUnk_08;
            }
        }
        c[j].mUnk_04 =
            (b[c[j].mUnk_07].mUnk_08 + b[c[j].mUnk_07].mUnk_04) - (b[c[j].mUnk_06].mUnk_08 - b[c[j].mUnk_06].mUnk_04);
    }
    s = 0;
    for (j = 0; j < v9; j++) {
        s += c[j].mUnk_04;
    }
    if (r != -1) {
        b[n].mUnk_00 = a->mUnk_1cbc[r].mUnk_00;
        b[n].mUnk_06 = r;
        b[n].mUnk_04 = a->mUnk_1cbc[r].mUnk_00->mUnk_368 + 4;
        b[n].mUnk_08 = b[n].mUnk_04;
        b[n].mUnk_0a = 0;
        p = s >> 1;
        l = 0;
        o = 0;
        for (; l < v9; l++) {
            o += c[l].mUnk_04;
            if (o > p) {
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
        m2 = c[j].mUnk_06;
        t2 = c[j].mUnk_07;
        for (; m2 <= t2; m2++) {
            b[m2].mUnk_08 += 2;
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
    for (j = 0; j < v9; j++) {
        m = c[j].mUnk_06;
        t = c[j].mUnk_07;
        for (; m <= t; m++) {
            s32 v1 = 24;
            s32 v2;
            e = d;
            v2 = e.z;
            e.x += (s32) (((s64) (b[m].mUnk_08 << 9) * o + 0x800) >> 12);
            e.z = v2 - (b[m].mUnk_0a << 9);
            q = b[m].mUnk_06 * v1;
            a->mUnk_1cbc[b[m].mUnk_06].mUnk_00->vfunc_74(&e);
            *(Unk0204e0a4C *) &a->mUnk_1cbc[b[m].mUnk_06].mUnk_04 = *(Unk0204e0a4C *) &e;
        }
        d.x += (s32) (((s64) (c[j].mUnk_04 << 9) * o + 0x800) >> 12);
    }
}
