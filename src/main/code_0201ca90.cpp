#include "main/code_0201ca90.h"
#include "main/code_020b51f8.h"

#pragma thumb on

void func_0201ce14(Unk0201c9c4 *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) {
    func_0201ca90(a, b, c, d, e, f, g, h, i, 0, 0, 0, 0, 0, 0, 0, 0);
}

// non-matching: size, frame: sub sp, #284 vs #276; ldr r3, [sp, #308] at +0x12 vs ldr r3, [sp, #300]; str r6, [sp,
// #144] at +0x28 vs str r6, [sp, #132]; the stack words of the arrays and zero locals at 12 or 8 bytes higher offsets
// vs lower; 22 bytes larger (0x398 vs 0x382); 218 words differ (first +0x2)
void func_0201ca90(Unk0201c9c4 *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l, u32 m,
                   u32 n, u32 o, u32 p, u32 q) {
    u32 v1[8];
    u32 v2[8];
    u32 v3[8];
    u32 v4[8];
    u8 v5[8];
    s32 r;
    s32 x;
    s32 y;
    s32 z;
    s32 s;
    s32 t;
    s32 u;
    s32 v;
    s32 w;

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
    s32 k0 = 0;
    s32 k1 = 0;
    s32 k2 = 0;
    s32 k3 = ~k2;
    s32 k4 = 0;
    s32 k5 = 0;
    r = 0;
    for (x = 0; x < 8; x++) {
        a->mUnk_020[x] = k3;
        if (v1[x] != v2[x]) {
            for (y = k0; y < x; y++) {
                if (a->mUnk_020[y] == ~k4) {
                    continue;
                }
                if ((x < 4 ? 1 : k1) != (y < 4 ? 1 : k2)) {
                    continue;
                }
                if ((v1[x] <= v1[y] && v1[y] < v2[x]) || (v1[y] <= v1[x] && v1[x] < v2[y])) {
                    a->mUnk_020[x] = a->mUnk_020[y];
                    if (v3[a->mUnk_020[x]] > v1[x]) {
                        v3[a->mUnk_020[x]] = v1[x];
                    }
                    if (v4[a->mUnk_020[x]] < v2[x]) {
                        v4[a->mUnk_020[x]] = v2[x];
                    }
                    break;
                }
            }
            if (a->mUnk_020[x] == ~k5) {
                a->mUnk_020[x] = r;
                v3[a->mUnk_020[x]] = v1[x];
                v4[a->mUnk_020[x]] = v2[x];
                v5[a->mUnk_020[x]] = 1;
                r++;
            }
        }
    }
    s32 k6 = 0;
    s32 k7 = 0;
    s32 k8 = 0;
    s32 k9 = 0;
    for (x = 0; x < r - 1; x++) {
        if (v5[x] == 0) {
            continue;
        }
        for (y = x + 1; y < r; y++) {
            if (v5[y] == 0) {
                continue;
            }
            if ((x < 4 ? 1 : k6) != (y < 4 ? 1 : k7)) {
                continue;
            }
            if ((v3[x] <= v3[y] && v3[y] < v4[x]) || (v3[y] <= v3[x] && v3[x] < v4[y])) {
                v3[x] = v3[x] < v3[y] ? v3[x] : v3[y];
                v4[x] = v4[x] <= v4[y] ? v4[y] : v4[x];
                for (s = k8; s < 8; s++) {
                    if (y == a->mUnk_020[s]) {
                        a->mUnk_020[s] = x;
                    }
                }
                v5[y] = k9;
            }
        }
    }
    s32 j0 = 0;
    s32 j1 = 0;
    s32 j2 = 0;
    s32 j3 = 0;
    s32 j4 = 0;
    s32 j5 = 0;
    s32 j6 = 0;
    s32 j7 = 0;
    s32 j8 = 0;
    for (x = j0; x < r; x++) {
        if (v5[x] == 0) {
            continue;
        }
        t = 0;
        u = 0;
        v = 0;
        for (y = 0; y < 8; y++) {
            if (x == a->mUnk_020[y]) {
                s32 g1 = v1[y] == v3[x] ? 1 : j1;
                s32 g2 = v2[y] == v4[x] ? 1 : j2;
                if (g1 != 0 && g2 != 0) {
                    v++;
                } else if (g1 != 0) {
                    a->mUnk_028[y] = 1;
                    t++;
                } else if (g2 != 0) {
                    a->mUnk_028[y] = j3;
                    u++;
                }
            }
        }
        if (v > 0) {
            for (y = j8; y < 8; y++) {
                if (x == a->mUnk_020[y]) {
                    s32 g1 = v1[y] == v3[x] ? 1 : j4;
                    s32 g2 = v2[y] == v4[x] ? 1 : j5;
                    if (y >= 4) {
                        if (y == 4) {
                            a->mUnk_028[y] = j6;
                            u++;
                        } else {
                            a->mUnk_028[y] = 1;
                            t++;
                        }
                    } else if (g1 != 0 && g2 != 0) {
                        if (u > 0 || (t == 0 && u == 0)) {
                            a->mUnk_028[y] = 1;
                            t++;
                        } else {
                            a->mUnk_028[y] = j7;
                            u++;
                        }
                    }
                }
            }
        }
    }
    for (x = 0; x < r; x++) {
        if (v5[x] != 0) {
            if (a->mUnk_030[x].mUnk_08 != 0) {
                func_020b51f8((Unk020b51f8 *) &a->mUnk_030[x]);
            }
            a->mUnk_030[x].mUnk_00 = v3[x];
            a->mUnk_030[x].mUnk_04 = v4[x];
        }
    }
}
