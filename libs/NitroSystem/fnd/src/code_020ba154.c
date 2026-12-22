#include "code_020ba154.h"
#include "code_020badb8.h"
#include "code_020b916c.h"

s32 func_020ba154(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4 *d, Unk020ba6f4B *e) {
    s32 v8;
    u32 y;
    u32 ya;
    u32 *r7;
    u32 v13;
    u32 v10;
    s32 v1;
    u32 q;
    s32 j;
    Unk020ba6f4 t;
    u32 v7;
    s32 m;
    Unk020ba6f4 *p0;
    u32 w;
    s32 r1;
    Unk020ba6f4 *p1;
    Unk020ba6f4 *p2;
    u32 *v2;
    u32 v3;
    u32 xa;
    u32 v9;
    s32 v4;
    u32 na;
    u32 mb;
    u32 bl;
    u32 v14;
    u32 ma;
    u32 nb;
    u32 v15;
    u32 al;
    u32 ah;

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
        goto fail;
    }
    a->mUnk_0c = c->mUnk_0c ^ d->mUnk_0c;
    a->mUnk_04 = m;
    v2 = a->mUnk_00 + (m - 1);
    if (!(v4 + 1 <= p0->mUnk_08 ? p0 : func_020bbdc8(p0, v4 + 1))) {
        goto fail;
    }
    if (func_020bbaa4(&t, p2) >= 0) {
        if (!func_020baa5c(&t, &t, p2)) {
            goto fail;
        }
        *v2 = 1;
        a->mUnk_00[a->mUnk_04 - 1] = 1;
    } else {
        a->mUnk_04 = a->mUnk_04 - 1;
    }
    v2 = v2 - 1;
    j = 0;
    if (m - 1 > 0) {
        al = v9 & 0xffff;
        ah = (v9 >> 16) & 0xffff;
        bl = v3 & 0xffff;
        for (; j < m - 1; j++) {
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
                xa = v7 & 0xffff;
                ya = (v7 >> 16) & 0xffff;
                v13 = al * xa;
                ma = xa * ah;
                v14 = ah * ya;
                na = ya * al + ma;
                if (na < ma) {
                    v14 += 0x10000;
                }
                v14 += (na >> 16) & 0xffff;
                v13 += (na & 0xffff) << 16;
                if (v13 < ((na & 0xffff) << 16)) {
                    v14++;
                }
                v15 = bl * xa;
                mb = xa * ((v3 >> 16) & 0xffff);
                y = ((v3 >> 16) & 0xffff) * ya;
                nb = ya * bl + mb;
                if (nb < mb) {
                    y += 0x10000;
                }
                y += (nb >> 16) & 0xffff;
                v15 += (nb & 0xffff) << 16;
                if (v15 < ((nb & 0xffff) << 16)) {
                    y++;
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
            for (r1 = v4 + 1; r1 > 0; r1--) {
                if (p0->mUnk_00[r1 - 1] != 0) {
                    break;
                }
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
        }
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
fail:
    return 0;
}
