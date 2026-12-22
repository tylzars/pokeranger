#include "main/code_0201ca90.h"
#include "main/code_020b51f8.h"

#pragma thumb on

void func_0201ce14(Unk0201c9c4 *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) {
    func_0201ca90(a, b, c, d, e, f, g, h, i, 0, 0, 0, 0, 0, 0, 0, 0);
}

// non-matching: frame, regs, order: x in r5 and the second counter of the first loop in r6 vs r3 and r2; 32 held in r1
// at +0x70 vs movs r5, #32 at +0xa0; 114 words differ (first +0x60)
void func_0201ca90(Unk0201c9c4 *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l, u32 m,
                   u32 n, u32 o, u32 p, u32 q) {
    s32 v6;
    u32 v1[8];
    u32 v2[8];
    u32 v3[8];
    u32 v4[8];
    u8 v5[8];
    s32 s;
    u32 r;
    s32 x;
    s32 y;
    s32 z;
    s32 v;
    s32 w;
    s32 k0 = 0;
    s32 t;
    s32 y2;
    u32 u;
    a->mUnk_000[0] = b;
    a->mUnk_000[1] = d;
    a->mUnk_000[2] = f;
    a->mUnk_000[3] = h;
    a->mUnk_000[4] = j;
    a->mUnk_000[5] = l;
    a->mUnk_000[6] = n;
    a->mUnk_000[7] = p;
    v1[0] = b;
    v2[0] = c;
    v1[1] = d;
    v2[1] = e;
    v1[2] = f;
    v2[2] = g;
    v1[3] = h;
    v2[3] = i;
    v1[4] = j;
    v2[4] = k;
    v1[5] = l;
    v2[5] = m;
    v1[6] = n;
    v2[6] = o;
    v1[7] = p;
    v2[7] = q;
    s32 k1 = 0;
    s32 k2 = 0;
    s32 k3 = ~k2;
    s32 k4 = 0;
    s32 k8 = 0;
    s32 k5 = 0;
    r = 0;
    for (x = 0; x < 8; x++) {
        a->mUnk_020[(s64) x] = k3;
        if (v1[x] != v2[x]) {
            for (s = k0; s < x; s++) {
                if (a->mUnk_020[s] == ~k4) {
                    continue;
                }
                if (((s < 4) ? (1) : (k2)) != ((x < 4) ? (1) : (k1))) {
                    continue;
                }
                if (v1[x] <= v1[s] && v1[s] < v2[x] || v1[s] <= v1[x] && v1[x] < v2[s]) {
                    a->mUnk_020[x] = a->mUnk_020[s];
                    if (v3[a->mUnk_020[x]] > v1[x]) {
                        v3[a->mUnk_020[x]] = v1[x];
                    }
                    u = v4[(u32) a->mUnk_020[x]];
                    if (u < v2[x]) {
                        v4[a->mUnk_020[x]] = v2[x];
                    }
                    break;
                }
            }

            if (a->mUnk_020[x] == ~k5) {
                a->mUnk_020[x] = r;
                v4[a->mUnk_020[x]] = v2[x];
                v3[a->mUnk_020[x]] = v1[x];
                v5[a->mUnk_020[x]] = 1;
                r++;
            }
        }
    }

    s32 k6 = 0;
    s32 k7 = 0;
    s32 k9 = 0;
    for (x = 0; x < r - 1; x++) {
        if (v5[x] == 0) {
            continue;
        }
        for (s = x + 1u; s < r; s++) {
            if (v5[s] == 0) {
                continue;
            }
            if (((s < 4) ? (1) : (k7)) != ((x < 4) ? (1) : (k6))) {
                continue;
            }
            if (v3[x] <= v3[s] && v3[s] < v4[x] || v3[s] <= v3[x] && v3[x] < v4[s]) {
                if (v3[x] < v3[s]) {
                    v3[x] = v3[x];
                } else {
                    v3[x] = v3[s];
                }
                if (v4[x] <= v4[s]) {
                    v4[x] = v4[s];
                } else {
                    v4[x] = v4[x];
                }
                for (v6 = k8; v6 < 8; v6++) {
                    if (s == a->mUnk_020[v6]) {
                        a->mUnk_020[v6] = x;
                    }
                }

                v5[s] = k9;
            }
        }
    }

    s32 j0 = 0;
    s32 j2 = 0;
    s32 j1 = 0;
    s32 j3 = 0;
    s32 j4 = 0;
    s32 j5 = 0;
    s32 j6 = 0;
    s32 j7 = 0;
    s32 j8 = 0;
    for (t = j0; t < r; t++) {
        if (v5[t] == 0) {
            continue;
        }
        z = 0;
        w = 0;
        v = 0;
        for (y = 0; y < 8; y++) {
            if (t == a->mUnk_020[y]) {
                s32 g1 = (v1[y] == v3[t]) ? (1) : (j1);
                s32 g2 = (v2[y] == v4[t]) ? (1) : (j2);
                if (g1 != 0 && g2 != 0) {
                    v++;
                } else if (g1 != 0) {
                    a->mUnk_028[y] = 1;
                    z++;
                } else if (g2 != 0) {
                    a->mUnk_028[y] = j3;
                    w++;
                }
            }
        }

        if (v > 0) {
            for (y2 = j8; y2 < 8; y2++) {
                if (t == a->mUnk_020[y2]) {
                    s32 g1 = (v1[y2] == v3[t]) ? (1) : (j4);
                    s32 g2 = (v2[y2] == v4[t]) ? (1) : (j5);
                    if (y2 >= 4) {
                        if (y2 == 4) {
                            a->mUnk_028[y2] = j6;
                            w++;
                        } else {
                            a->mUnk_028[y2] = 1;
                            z++;
                        }
                    } else if (g1 != 0 && g2 != 0) {
                        if (w > 0 || z == 0 && w == 0) {
                            a->mUnk_028[y2] = 1;
                            z++;
                        } else {
                            a->mUnk_028[y2] = j7;
                            w++;
                        }
                    }
                }
            }
        }
    }

    for (x = 0; x < r; x++) {
        if (v5[x] != 0) {
            if (a->mUnk_030[x].mUnk_08 != 0) {
                func_020b51f8((Unk020b51f8 *) (&a->mUnk_030[x]));
            }
            a->mUnk_030[x].mUnk_00 = v3[x];
            a->mUnk_030[x].mUnk_04 = v4[x];
        }
    }
}
