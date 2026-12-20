#include "main/code_020b85d4.h"
#include "main/code_020555a8.h"
#include "code_020badb8.h"

#pragma optimize_for_size off
#pragma thumb off

// non-matching: size, frame: 0x7ec vs 0x804; 129 words differ (first +0x50); pop {r4-fp, pc} vs pop {r4-fp, lr} then bx
// lr
s32 func_020b85d4(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4 *d, Unk020ba6f4B *e, Unk020b9328 *f) {
    s32 v1 = 0;
    s32 v2;
    s32 k;
    Unk020ba6f4 *h;
    Unk020b9328 *g;
    Unk020ba6f4C *v3 = 0;
    s32 v4 = 0;
    u32 v;
    u32 w;
    u32 *v5[16];
    u8 *s = 0;
    s32 n;
    s32 q;
    s32 x;
    s32 y;
    s32 i;
    Unk020ba6f4 *p0;
    Unk020ba6f4 *p1;
    Unk020ba6f4 *p2;
    Unk020ba6f4 *p3;
    u32 *v6;
    u32 *u2;
    u32 *u3;
    u32 *r5;
    u32 r7;
    s32 t;

    if (!(d->mUnk_00[0] & 1)) {
        return 0;
    }
    v2 = e->mUnk_00;
    if (b->mUnk_04 == 0 || (b->mUnk_04 == 1 && b->mUnk_00[0] == 0)) {
        func_020bbc88(a, 0);
        return 1;
    }
    if (c->mUnk_04 == 0 || (c->mUnk_04 == 1 && c->mUnk_00[0] == 0)) {
        func_020bbc88(a, 1);
        return 1;
    }
    if (c->mUnk_04 == 1 && c->mUnk_00[0] == 1) {
        func_020bbd30(a, b);
        return 1;
    }
    g = f;
    if (g == 0) {
        g = func_020b976c();
        if (!g) {
            goto end;
        }
        if (!func_020b97a0(g, d, e)) {
            goto end;
        }
    }
    v3 = e->mUnk_10c;
    if (!func_020b9b34(c, &s, 0, e)) {
        goto end;
    }
    e->mUnk_00 = e->mUnk_00 + 1;
    k = s[3];
    q = (s[2] + 63) / s[2];
    s += 4;
    n = g->mUnk_20.mUnk_04;
    if (b->mUnk_04 == n && b->mUnk_00[n - 1] < d->mUnk_00[n - 1]) {
        h = b;
    } else if (b->mUnk_04 < n) {
        h = &e->mUnk_04[e->mUnk_00++];
        h->mUnk_04 = b->mUnk_04;
        func_020bbf98(h, n);
        for (i = 0; i < b->mUnk_04; i++) {
            h->mUnk_00[i] = b->mUnk_00[i];
        }
    } else {
        h = &e->mUnk_04[e->mUnk_00++];
        if (!func_020ba120(h, b, d, e)) {
            goto end;
        }
        func_020bbf98(h, n);
    }
    t = c->mUnk_04 * q;
    t = t * 2 + 7;
    t = k * n + t / 4;
    p0 = &e->mUnk_04[e->mUnk_00++];
    p1 = &e->mUnk_04[e->mUnk_00++];
    p2 = &e->mUnk_04[e->mUnk_00++];
    p3 = &e->mUnk_04[e->mUnk_00++];
    if (!(n <= a->mUnk_08 ? a : func_020bbdc8(a, n))) {
        goto end;
    }
    if (!(n * 4 <= p1->mUnk_08 ? p1 : func_020bbdc8(p1, n * 4))) {
        goto end;
    }
    if (!(n * 2 <= p2->mUnk_08 ? p2 : func_020bbdc8(p2, n * 2))) {
        goto end;
    }
    if (!(t <= p0->mUnk_08 ? p0 : func_020bbdc8(p0, t))) {
        goto end;
    }
    if (!(n * 2 <= p3->mUnk_08 ? p3 : func_020bbdc8(p3, n * 2))) {
        goto end;
    }
    v6 = p1->mUnk_00;
    u2 = p2->mUnk_00;
    u3 = p3->mUnk_00;
    v5[0] = p0->mUnk_00;
    r7 = g->mUnk_48;
    r5 = g->mUnk_20.mUnk_00;
    func_020ba6f4(u3, h->mUnk_00, n, g->mUnk_0c.mUnk_00, n);
    func_020b9d3c(v5[0], u3, r5, n, r7);
    if (k > 1) {
        func_020b9e7c(u3, v5[0], n, v6);
        func_020b9d3c(v6, u3, r5, n, r7);
        for (i = 1; i < k; i++) {
            v5[i] = (u32 *) ((u8 *) v5[i - 1] + (n << 2));
            func_020ba6f4(u3, v5[i - 1], n, v6, n);
            func_020b9d3c(v5[i], u3, r5, n, r7);
        }
    }
    x = *s++;
    y = *s++;
    if (y == 255 && x == 0) {
        x = *s++;
        while (*s == 255 && x == 0) {
            y += 256;
            s += 2;
            x = s[-1];
        }
        y += *s++ + 1;
    }
    MI_CpuCopy8(v5[x >> 1], u2, n * 4);
    if (y != 0) {
        v = 255;
        w = 0;
        do {
            if (v3) {
                if (v3->mUnk_00(v3, v, v4++)) {
                    goto end;
                }
            }
            if (e->mUnk_108 & 0x4000) {
                goto end;
            }
            for (i = w; i < y; i++) {
                func_020b9e7c(u3, u2, n, v6);
                func_020b9d3c(u2, u3, r5, n, r7);
            }
            x = *s++;
            y = *s++;
            if (y == 255 && x == 0) {
                x = *s++;
                while (*s == 255 && x == 0) {
                    y += 256;
                    s += 2;
                    x = s[-1];
                }
                y += *s++ + 1;
            }
            if (x == 0 && y == 0) {
                break;
            }
            if (y == 0 && x == 1) {
                func_020ba6f4(u3, u2, n, h->mUnk_00, n);
                func_020b9d3c(a->mUnk_00, u3, r5, n, r7);
                goto fin;
            }
            func_020ba6f4(u3, u2, n, v5[x >> 1], n);
            func_020b9d3c(u2, u3, r5, n, r7);
        } while (y != 0);
    }
    for (i = n; i < n * 2; i++) {
        u2[i] = 0;
    }
    func_020b9d3c(a->mUnk_00, u2, r5, n, r7);
fin:
    if (e->mUnk_108 & 0x4000) {
        goto end;
    }
    a->mUnk_04 = n;
    func_020bbf4c(a);
    v1 = 1;
end:
    if (v3) {
        if (v3->mUnk_00(v3, 255, -1)) {
            v1 = 0;
        }
    }
    if (f == 0 && g != 0) {
        func_020b96f0(g);
    }
    e->mUnk_00 = v2;
    return v1;
}
