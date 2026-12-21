#include "main/code_020ba154.h"
#include "code_020badb8.h"
#include "code_020b916c.h"

#pragma optimize_for_size off
#pragma thumb off

// non-matching: size, frame: 0x570 vs 0x5a0; 205 words differ (first +0x8); the mov at +0x8: r4 vs r6; the mov at
// +0x10: r5 vs r8; the ldr at +0x20: r6 vs r4
s32 func_020ba154(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4 *d, Unk020ba6f4B *e) {
    s32 v1;
    s32 j;
    s32 m;
    Unk020ba6f4 *p0;
    Unk020ba6f4 *p1;
    Unk020ba6f4 *p2;
    u32 *v2;
    u32 v3;
    s32 v4;
    u32 v5;
    u32 v6;
    s32 v7;
    Unk020ba6f4 t;
    s32 v8;
    s32 r1;
    u32 v9;
    u32 *r7;
    u32 v10;
    u32 w;
    u32 v11;
    u32 v12;
    u32 v13;
    u32 v14;
    u32 v15;
    u32 v16;
    u32 v17;
    u32 x;
    u32 y;
    u32 z;
    u32 q;

    if (d->mUnk_04 == 0 || (d->mUnk_04 == 1 && d->mUnk_00[0] == 0)) {
        return 0;
    }
    if (func_020bbaa4(c, d) < 0) {
        if (b) {
            if (!func_020bbd30(b, c)) {
                return 0;
            }
        }
        if (a) {
            func_020bbc88(a, 0);
        }
        return 1;
    }
    p0 = &e->mUnk_04[e->mUnk_00];
    p0->mUnk_0c = 0;
    p1 = &e->mUnk_04[e->mUnk_00 + 1];
    p2 = &e->mUnk_04[e->mUnk_00 + 2];
    if (a == 0) {
        a = &e->mUnk_04[e->mUnk_00 + 3];
    }
    v1 = 32 - func_020bc094(d) % 32;
    if (!func_020bb15c(p2, d, v1)) {
        return 0;
    }
    p2->mUnk_0c = 0;
    if (!func_020bb15c(p1, c, v1 + 32)) {
        return 0;
    }
    p1->mUnk_0c = 0;
    v4 = p2->mUnk_04;
    v8 = p1->mUnk_04;
    m = v8 - v4;
    func_020bbf38(&t);
    t.mUnk_00 = p1->mUnk_00 + m;
    t.mUnk_04 = v4;
    t.mUnk_08 = p1->mUnk_08 + 1;
    v3 = p2->mUnk_00[v4 - 1];
    if (v4 == 1) {
        v9 = 0;
    } else {
        v9 = p2->mUnk_00[v4 - 2];
    }
    r7 = p1->mUnk_00 + (v8 - 1);
    if (!(m + 1 <= a->mUnk_08 ? a : func_020bbdc8(a, m + 1))) {
        return 0;
    }
    a->mUnk_0c = c->mUnk_0c ^ d->mUnk_0c;
    a->mUnk_04 = m;
    v2 = a->mUnk_00 + (m - 1);
    if (!(v4 + 1 <= p0->mUnk_08 ? p0 : func_020bbdc8(p0, v4 + 1))) {
        return 0;
    }
    if (func_020bbaa4(&t, p2) >= 0) {
        if (!func_020baa5c(&t, &t, p2)) {
            return 0;
        }
        *v2 = 1;
        a->mUnk_00[a->mUnk_04 - 1] = 1;
    } else {
        a->mUnk_04 = a->mUnk_04 - 1;
    }
    v2 = v2 - 1;
    j = 0;
    if (m - 1 > 0) {
        v5 = v9 & 0xffff;
        v6 = (v9 >> 16) & 0xffff;
        v11 = v3 & 0xffff;
        v12 = (v3 >> 16) & 0xffff;
        do {
            t.mUnk_00 = t.mUnk_00 - 1;
            t.mUnk_04 = t.mUnk_04 + 1;
            v10 = *r7;
            w = r7[-1];
            if (v10 == v3) {
                v7 = -1;
            } else {
                v7 = func_020b916c(v10, w, v3);
            }
            for (;;) {
                v16 = v7 & 0xffff;
                v17 = (v7 >> 16) & 0xffff;
                v13 = v5 * v16;
                x = v16 * v6;
                v14 = v6 * v17;
                y = v12 * v17;
                z = v17 * v5 + x;
                if (z < x) {
                    v14 += 0x10000;
                }
                v14 += (z >> 16) & 0xffff;
                v13 += (z & 0xffff) << 16;
                if (v13 < ((z & 0xffff) << 16)) {
                    v14 += 1;
                }
                x = v16 * v12;
                v15 = v11 * v16;
                z = v17 * v11 + x;
                if (z < x) {
                    y += 0x10000;
                }
                y += (z >> 16) & 0xffff;
                v15 += (z & 0xffff) << 16;
                if (v15 < ((z & 0xffff) << 16)) {
                    y += 1;
                }
                v15 = w - v15;
                if (v15 > w) {
                    y += 1;
                }
                if (v10 - y != 0) {
                    break;
                }
                if (v14 < v15) {
                    break;
                }
                if (v14 == v15 && v13 <= r7[-2]) {
                    break;
                }
                v7 = v7 - 1;
            }
            p0->mUnk_00[v4] = func_020bb618(p0->mUnk_00, p2->mUnk_00, v4, v7);
            r1 = v4 + 1;
            while (r1 > 0 && p0->mUnk_00[r1 - 1] == 0) {
                r1 = r1 - 1;
            }
            p0->mUnk_04 = r1;
            q = t.mUnk_04;
            func_020ba918(&t, &t, p0);
            p1->mUnk_04 = p1->mUnk_04 + t.mUnk_04 - q;
            if (t.mUnk_0c) {
                v7 = v7 - 1;
                q = t.mUnk_04;
                func_020bacdc(&t, &t, p2);
                p1->mUnk_04 = p1->mUnk_04 + (t.mUnk_04 - q);
            }
            *v2-- = v7;
            r7 = r7 - 1;
            j = j + 1;
        } while (j < m - 1);
    }
    func_020bbf4c(p1);
    if (b) {
        u32 v18 = c->mUnk_0c;
        if (!func_020bb040(b, p1, v1 + 32)) {
            return 0;
        }
        b->mUnk_0c = v18;
    }
    return 1;
}
