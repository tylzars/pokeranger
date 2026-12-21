#include "code_020b8dd8.h"
#include "code_020b9328.h"
#include "code_020badb8.h"

// non-matching: regs, sched: b, d and h in r6, r5 and r5 vs r5, r4 and r6; the store of e->mUnk_00 at +0x128 before the
// mla vs after it; the call arguments after the bit count in r4 and r5 vs r5 and r4; 32 words differ (first +0x14)
s32 func_020b8dd8(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4 *d, Unk020ba6f4B *e) {
    Unk020b9328B f;
    Unk020ba6f4 g[16];
    Unk020ba6f4 *h;
    s32 i = 0;
    s32 j = i;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 w;
    Unk020ba6f4 *t;
    k = func_020bc094(c);
    if (b->mUnk_04 == 0 || (b->mUnk_04 == 1 && *b->mUnk_00 == 0)) {
        func_020bbc88(a, 0);
        return 1;
    }
    if (c->mUnk_04 == 0 || (c->mUnk_04 == 1 && *c->mUnk_00 == 0)) {
        func_020bbc88(a, 1);
        return 1;
    }
    if (c->mUnk_04 == 1 && *c->mUnk_00 == 1) {
        func_020bbd30(a, b);
        return 1;
    }
    func_020b96c8(&f);
    if (func_020b9650(&f, d, e) > 0) {
        func_020bbf38(&g[0]);
        h = &e->mUnk_04[e->mUnk_00++];
        l = 1;
        j = l;
        if (func_020ba120(&g[0], b, d, e) != 0 && func_020b95a4(h, &g[0], &g[0], &f, e) != 0) {
            if (k <= 17) {
                m = 1;
            } else if (k >= 256) {
                m = 5;
            } else if (k >= 128) {
                m = 4;
            } else {
                m = 3;
            }
            w = 1 << (m - 1);
            if (w > 1) {
                b = &g[1];
                do {
                    func_020bbf38(b);
                    if (func_020b95a4(b, &g[l - 1], h, &f, e) == 0) {
                        goto end;
                    }
                    l++;
                    b++;
                } while (l < w);
            }
            o = 1;
            j = l;
            k--;
            if (func_020bbc88(a, 1) != 0) {
                p = 1;
                q = 0;
                while (1) {
                    if (func_020bb998(c, k) == 0) {
                        if (o == 0) {
                            if (func_020b95a4(a, a, a, &f, e) == 0) {
                                goto end;
                            }
                        }
                        if (k == 0) {
                            break;
                        }
                        k--;
                        continue;
                    }
                    r = p;
                    n = q;
                    l = r;
                    if (m > 1) {
                        do {
                            if (k - l < 0) {
                                break;
                            }
                            if (func_020bb998(c, k - l) != 0) {
                                r = (r << (l - n)) | 1;
                                n = l;
                            }
                            l++;
                        } while (l < m);
                    }
                    l = n + 1;
                    if (o == 0) {
                        s32 u;
                        for (u = q; u < l; u++) {
                            if (func_020b95a4(a, a, a, &f, e) == 0) {
                                goto end;
                            }
                        }
                    }
                    if (func_020b95a4(a, a, &g[r >> 1], &f, e) == 0) {
                        goto end;
                    }
                    o = q;
                    k -= n + 1;
                    if (k < 0) {
                        break;
                    }
                }
                i = 1;
            }
        }
    }
end:
    e->mUnk_00--;
    {
        s32 v;
        t = g;
        for (v = 0; v < j; v++) {
            func_020bc070(t);
            t++;
        }
    }
    func_020b9694(&f);
    return i;
}
