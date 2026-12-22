#include "main/code_020d9978.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da5a4.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020d9978(Unk020da588D *a, Unk020da588B *b, u8 *c) {
    u8 h;
    u8 *p;
    u8 *q;
    void (*n)(s32, s32);
    void (*o)(s32);
    Unk020d9978C *g;
    s32 d;
    s32 e;
    u32 i;
    u32 j;
    u32 k;
    s32 r;
    s32 s;
    u32 t;
    u32 t2;
    u32 j1;
    u32 j2;
    u32 j3;
    s32 r3;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u32 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    u32 v18;
    u32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    u32 v23;
    s32 v24;
    s32 v25;
    u32 v26;
    u32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31[2];
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v36;
    s32 v37;
    s32 v38;
    u32 v39;
    s32 v40;

    d = -1;
    e = 0;
    while (1) {
        p = b->mUnk_08;
        if (p == 0) {
            func_020da5a4(func_020d9150(a, b), b);
            if (b->mUnk_04 == 0) {
                func_020da9a4();
            }
            func_020d90b0(a, b);
            p = b->mUnk_08;
            if (p == 0) {
                continue;
            }
        }
        h = *p;
        switch (h & 31) {
            case 1:
                func_020d931c(p + 1, &v1);
                b->mUnk_08 = b->mUnk_08 + v1;
                break;
            case 2:
                q = func_020d931c(p + 1, &v2);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                n((s32) a->mUnk_18 + v2, d);
                b->mUnk_08 = q + 4;
                break;
            case 3:
                i = b->mUnk_08[0] & 64;
                q = func_020d931c(p + 1, &v3);
                q = func_020d931c(q, &v4);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                if ((i != 0 ? (u8) a->mUnk_1c.mUnk_00[v3] : ((u8 *) a->mUnk_18)[v3]) != 0) {
                    n((s32) a->mUnk_18 + v4, d);
                }
                b->mUnk_08 = p;
                break;
            case 4:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v5);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                n(i != 0 ? a->mUnk_1c.mUnk_00[v5] : *(s32 *) ((u8 *) a->mUnk_18 + v5), d);
                b->mUnk_08 = p;
                break;
            case 5:
                q = func_020d931c(p + 1, &v6);
                q = func_020d9284(q, &v7);
                q = func_020d9284(q, &v8);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                r = (s32) a->mUnk_18 + v6;
                k = v7;
                r += k * v8;
                if (k != 0) {
                    do {
                        r = r - v8;
                        n(r, d);
                        k--;
                    } while (k != 0);
                }
                b->mUnk_08 = p;
                break;
            case 6:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v9);
                q = func_020d931c(q, &v10);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                r = i != 0 ? a->mUnk_1c.mUnk_00[v9] : *(s32 *) ((u8 *) a->mUnk_18 + v9);
                n(r + v10, e);
                b->mUnk_08 = p;
                break;
            case 7:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v11);
                q = func_020d931c(q, &v12);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                r = i != 0 ? a->mUnk_1c.mUnk_00[v11] : *(s32 *) ((u8 *) a->mUnk_18 + v11);
                n(r + v12, d);
                b->mUnk_08 = p;
                break;
            case 8:
                j = h & 32;
                q = func_020d931c(p + 1, &v13);
                q = func_020d931c(q, &v14);
                q = func_020d931c(q, &v15);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                if (((h & 64) != 0 ? (s16) a->mUnk_1c.mUnk_00[v13] : *(s16 *) ((u8 *) a->mUnk_18 + v13)) != 0) {
                    r = j != 0 ? a->mUnk_1c.mUnk_00[v14] : *(s32 *) ((u8 *) a->mUnk_18 + v14);
                    n(r + v15, d);
                }
                b->mUnk_08 = p;
                break;
            case 9:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v16);
                q = func_020d931c(q, &v17);
                q = func_020d9284(q, &v18);
                q = func_020d9284(q, &v19);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                if (i != 0) {
                    r = a->mUnk_1c.mUnk_00[v16];
                    r += v17;
                } else {
                    r = *(s32 *) ((u8 *) a->mUnk_18 + v16);
                    r += v17;
                }
                t2 = v18;
                r += t2 * v19;
                if (t2 != 0) {
                    do {
                        r = r - v19;
                        n(r, d);
                        t2--;
                    } while (t2 != 0);
                }
                b->mUnk_08 = p;
                break;
            case 10:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v20);
                o = (void (*)(s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                o((i != 0 ? a->mUnk_1c.mUnk_00[v20] : *(s32 *) ((u8 *) a->mUnk_18 + v20)));
                b->mUnk_08 = p;
                break;
            case 11:
                j1 = h & 32;
                q = func_020d931c(p + 1, &v21);
                q = func_020d931c(q, &v22);
                o = (void (*)(s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                if (((h & 64) != 0 ? (u8) a->mUnk_1c.mUnk_00[v21] : ((u8 *) a->mUnk_18)[v21]) != 0) {
                    o((j1 != 0 ? a->mUnk_1c.mUnk_00[v22] : *(s32 *) ((u8 *) a->mUnk_18 + v22)));
                }
                b->mUnk_08 = p;
                break;
            case 12:
                if (c == p) {
                    return;
                }
                b->mUnk_08 = func_020d931c(func_020d9284(p + 5, &v23), &v24);
                break;
            case 13:
                q = func_020d931c(p + 1, &v25);
                g = (Unk020d9978C *) ((u8 *) a->mUnk_18 + v25);
                if (g->mUnk_08 != 0) {
                    s = g->mUnk_00;
                    if (a->mUnk_04 == s) {
                        a->mUnk_08 = (u32) g->mUnk_08;
                    } else {
                        g->mUnk_08((void *) s, d);
                    }
                }
                b->mUnk_08 = q;
                break;
            case 15:
                if (c == p) {
                    return;
                }
                q = func_020d9284(p + 1, &v26);
                q = func_020d9284(q, &v27);
                q = func_020d931c(q, &v28);
                b->mUnk_08 = q + v26 * 4;
                break;
            case 16:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v29);
                q = func_020d931c(q, &v30);
                v31[1] = (u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24;
                q = func_020d931c(q + 4, &v31[0]);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                r = i != 0 ? a->mUnk_1c.mUnk_00[v29] : *(s32 *) ((u8 *) a->mUnk_18 + v29);
                n(r + v30, v31[1] + v31[0]);
                b->mUnk_08 = p;
                break;
            case 17:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v33);
                q = func_020d931c(q, &v35);
                j2 = *q++ & 32;
                q = func_020d931c(q, &v34);
                q = func_020d931c(q, &v36);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                r = i != 0 ? a->mUnk_1c.mUnk_00[v33] : *(s32 *) ((u8 *) a->mUnk_18 + v33);
                s = j2 != 0 ? a->mUnk_1c.mUnk_00[v34] : *(s32 *) ((u8 *) a->mUnk_18 + v34);
                n(r + v35, s + v36);
                b->mUnk_08 = p;
                break;
            case 18:
                i = b->mUnk_08[0] & 32;
                q = func_020d931c(p + 1, &v37);
                j3 = *q++ & 32;
                q = func_020d931c(q, &v38);
                q = func_020d9284(q, &v39);
                n = (void (*)(s32, s32))((u32) q[0] | (u32) q[1] << 8 | (u32) q[2] << 16 | (u32) q[3] << 24);
                p = q + 4;
                if (i != 0) {
                    r3 = a->mUnk_1c.mUnk_00[v37];
                } else {
                    r3 = *(s32 *) ((u8 *) a->mUnk_18 + v37);
                }
                s = (j3 != 0 ? a->mUnk_1c.mUnk_00[v38] : *(s32 *) ((u8 *) a->mUnk_18 + v38));
                r3 = r3 + s;
                t = (u32) s / v39;
                if (t != 0) {
                    do {
                        r3 = r3 - v39;
                        n(r3, d);
                        t--;
                    } while (t != 0);
                }
                b->mUnk_08 = p;
                break;
            case 19:
                b->mUnk_08 = func_020d931c(p + 1, &v40);
                break;
            default:
                func_020da9a4();
                break;
        }
        if ((h & 128) != 0) {
            b->mUnk_08 = (u8 *) e;
        }
    }
}
