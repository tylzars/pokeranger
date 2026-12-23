#include "main/code_02015cb4.h"
#include "main/code_02003260.h"
#include "main/code_020077c8.h"
#include "main/code_02047210.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_02007bc4.h"
#include "types.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "main/code_02040018.h"

#pragma thumb on

void func_02016efc(Unk02017a30 *party, s32 value) {
    for (u32 i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 2) {
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = value;
        }
    }
}

s32 func_02016ed4(Unk02017a30 *party) {
    u32 i = 0;
    u32 count = party->mUnk_20;
    for (; i < count; i++) {
        if (party->mUnk_24[i].mUnk_00 == 2) {
            return party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
        }
    }
    return 0;
}

void func_02016ea4(Unk02017a30 *party) {
    s32 z = 0;
    s32 y = 0;
    for (u32 i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 2) {
            party->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = y;
        } else if (party->mUnk_24[i].mUnk_00 == 1) {
            party->mUnk_24[i].mUnk_34.mUnk_30 = z;
        }
    }
}

static inline Unk02017a30C *func_02016b30_inline(Unk02017a30 *a, s32 x) {
    return &a->mUnk_a00[x];
}

void Unk02017a30::CutTrailLoops() {
    Vec3 *v1;
    s32 n = func_02016740(this);
    s32 i = 0;
    s32 p0 = 0;
    s32 p1 = 0;
    s32 p2 = 0;
    s32 v5;
    s32 d;
    u32 v3;
    u32 v4;
    for (; i < n; i++) {
        if (i < 3) {
            continue;
        }
        s32 r7 = mUnk_9f8 - i;
        if (r7 < 0) {
            r7 += 64;
        }
        s32 v = mTrailLinks[r7];
        if (v == ~p2) {
            continue;
        }
        v3 = mUnk_a00[v].mSerial;
        v4 = mUnk_a00[r7].mSerial;
        v5 = mUnk_20;
        s32 j = p0;
        for (; j < v5; j++) {
            s32 t = p1;
            u32 v6;
            Unk02017a30C *v7 = mUnk_24[j].mUnk_14.mUnk_00;
            if (v7 != 0) {
                v6 = mUnk_24[j].mUnk_14.mSerial;
                if (v6 == v7->mSerial) {
                    t = 1;
                }
            }
            if (t != 0) {
                v6 = mUnk_24[j].mUnk_14.mSerial;
                if (v3 >= v6 - 1) {
                    if (v6 + 1 >= v4) {
                        break;
                    }
                }
            }
        }
        if (j != v5) {
            continue;
        }
        d = v - r7 - 2;
        if (d < 0) {
            d += 64;
        }
        s32 r4 = v - 1;
        if (r4 < 0) {
            r4 += 64;
        }
        Vec3 v8;
        u8 v10[24];
        Vec3 t1;
        Vec3 t2;
        u32 v11[24];
        v8.z = 0;
        v8.y = 0;
        v8.x = 0;
        Unk02017a30C *g1 = &mUnk_a00[r7];
        v1 = &g1->mUnk_0c;
        t1 = *v1;
        func_020b1434(&v8, &t1);
        Unk02017a30C *g2 = &mUnk_a00[v];
        v1 = &g2->mUnk_0c;
        t2 = *v1;
        func_020b1434(&v8, &t2);
        v8.x >>= 1;
        v8.y >>= 1;
        v8.z >>= 1;
        mUnk_a00[r4].mUnk_0c.x = v8.x;
        mUnk_a00[r4].mUnk_0c.y = v8.y;
        mUnk_a00[r4].mUnk_0c.z = v8.z;
        mUnk_a00[r4].mFlags = 0;
        mUnk_a00[r4].mFlags |= 0x10;
        s32 m1 = ~0;
        mTrailLinks[r7] = m1;
        mTrailLinks[r4] = m1;
        for (; i < n; i++) {
            s32 x;
            u32 v9;
            s32 w;
            x = mUnk_9f8 - i;
            if (x < 0) {
                x += 64;
            }
            w = mTrailLinks[x];
            if (w == ~0) {
                continue;
            }
            v9 = mUnk_a00[w].mSerial;
            if (v3 > v9) {
                if (v9 > v4) {
                    mTrailLinks[x] = m1;
                    continue;
                }
            }
            if (v9 <= v4) {
                s32 y = d + w;
                if (y < 0) {
                    y += 64;
                } else if (y >= 64) {
                    y -= 64;
                }
                mTrailLinks[x] = y;
            }
        }
        s32 t;
        s32 k;
        for (k = 0; k < v5; k++) {
            t = 0;
            Unk02017a30C *v7 = mUnk_24[k].mUnk_14.mUnk_00;
            if (v7 != 0) {
                u32 v12 = mUnk_24[k].mUnk_14.mSerial;
                if (v12 == v7->mSerial) {
                    t = 1;
                }
            }
            v10[k] = t;
            v11[k] = mUnk_24[k].mUnk_14.mSerial;
        }
        s32 h = mUnk_9f8 - n;
        if (h < 0) {
            h += 64;
        }
        r4--;
        if (r4 < 0) {
            r4 += 64;
        }
        while (r7 != h) {
            mUnk_a00[r4].mSerial = mUnk_a00[r7].mSerial;
            mUnk_a00[r4].mUnk_0c = mUnk_a00[r7].mUnk_0c;
            mUnk_a00[r4].mStepLength = mUnk_a00[r7].mStepLength;
            mUnk_a00[r4].mUnk_1c = mUnk_a00[r7].mUnk_1c;
            mUnk_a00[r4].mUnk_0c = mUnk_a00[r7].mUnk_0c;
            mUnk_a00[r4].mFlags = mUnk_a00[r7].mFlags;
            mTrailLinks[r4] = mTrailLinks[r7];
            r4--;
            if (r4 < 0) {
                r4 += 64;
            }
            r7--;
            if (r7 < 0) {
                r7 += 64;
            }
        }
        for (k = 0; k < v5; k++) {
            if (v10[k] != 0) {
                if (v11[k] <= v4) {
                    for (s32 l = 0; l < n - d; l++) {
                        s32 x = mUnk_9f8 - l;
                        if (x < 0) {
                            x += 64;
                        }
                        if (v11[k] == mUnk_a00[x].mSerial) {
                            mUnk_24[k].mUnk_14.mUnk_00 = func_02016b30_inline(this, x);
                            if (func_02016b30_inline(this, x) != 0) {
                                mUnk_24[k].mUnk_14.mSerial = mUnk_a00[x].mSerial;
                                mUnk_24[k].mUnk_14.mUnk_0c = mUnk_a00[x].mUnk_1c;
                                v1 = &func_02016b30_inline(this, x)->mUnk_0c;
                                mUnk_24[k].mUnk_14.mUnk_10 = *v1;
                                mUnk_24[k].mUnk_14.mUnk_08 = 1;
                            }
                            break;
                        }
                    }
                }
            }
        }
        mTrailTailIndex += d;
        if (mTrailTailIndex >= 64) {
            mTrailTailIndex -= 64;
        }
        break;
    }
}

static inline Unk02017a30C *func_02015d6c_inline(Unk02017a30 *a, s32 i) {
    if (i < 0) {
        i = 0;
    }
    if (i >= func_02016740(a)) {
        i = func_02016740(a) - 1;
    }
    s32 x = a->mUnk_9f8 - i;
    if (x < 0) {
        x += 64;
    }
    return &a->mUnk_a00[x];
}

static inline Vec3 *func_0201676c_inline(Unk02017a30C *n1) {
    return &n1->mUnk_0c;
}

void func_0201676c(Unk02017a30 *party, Vec3 *position, s32 c, s32 d, u8 e) {
    Vec3 v1;
    Vec3 v3;
    Vec3 v5;
    Vec3 v2;
    Vec3 v4;
    Vec3 v6;
    Vec3 *v7;
    s32 addPoint = 0;
    s32 length = func_02016740(party);
    s32 moved;
    s32 f;
    s32 h;
    Unk02017a30C *i;
    s32 j;
    if (length == 0) {
        moved = addPoint;
        party->mTrailTailIndex = moved;
        party->mUnk_9f8 = party->mTrailTailIndex;
    } else {
        Unk02017a30C *n7 = func_02015d6c_inline(party, 0);
        Vec3 *q7 = &n7->mUnk_0c;
        v1 = *q7;
        v2 = *position;
        func_020b141c(&v1, &v2);
        moved = VEC_Mag(&v1);
        if (moved < 0x200) {
            return;
        }
        if (n7->mFlags & 2 && c) {
            return;
        }
        if (length == 1) {
            addPoint = 1;
        } else {
            Unk02017a30C *n1 = func_02015d6c_inline(party, 1);
            u8 f1 = n1->mFlags;
            u8 f7 = n7->mFlags;
            if ((f7 & 2) != 0 != ((f1 & 2) != 0) || (f7 & 4) != 0 != ((f1 & 4) != 0) ||
                (f7 & 8) != 0 != ((f1 & 8) != 0) || n7->mStepLength >= 0x2000) {
                addPoint = 1;
            } else {
                v3 = *func_0201676c_inline(n1);
                v4 = *position;
                func_020b141c(&v3, &v4);
                moved = VEC_Mag(&v3);
                addPoint = 0;
            }
        }
    }
    if (addPoint != 0) {
        party->mUnk_9f8++;
        if (party->mUnk_9f8 == 64) {
            party->mUnk_9f8 = 0;
        }
        if (party->mTrailTailIndex == party->mUnk_9f8) {
            party->mTrailTailIndex++;
            if (party->mTrailTailIndex == 64) {
                party->mTrailTailIndex = 0;
            }
        }
        party->mTrailSerial++;
    }
    Unk02017a30C *g = &party->mUnk_a00[party->mUnk_9f8];
    g->mSerial = party->mTrailSerial;
    g->mStepLength = 0;
    g->mUnk_1c = 0;
    g->mUnk_0c = *position;
    g->mFlags = 1;
    if (c) {
        g->mFlags |= 2;
    }
    if (d) {
        g->mFlags |= 4;
    }
    if (e) {
        g->mFlags |= 8;
    }
    g->mStepLength = moved;
    s32 m1 = ~0;
    party->mTrailLinks[party->mUnk_9f8] = m1;
    party->CutTrailLoops();
    s32 v9 = 0;
    s32 v10 = -1;
    s32 v11 = 0x2000;
    s32 v12 = func_02016740(party);
    s32 z = 0;
    for (s32 k = 0; k < v12; k++) {
        s32 r7 = party->mUnk_9f8 - k;
        if (r7 < 0) {
            r7 += 64;
        }
        party->mUnk_a00[r7].mUnk_1c = v9;
        v9 += party->mUnk_a00[r7].mStepLength;
        if (k > 3) {
            if (party->mTrailLinks[r7] == ~z) {
                u8 v14 = g->mFlags;
                u8 v13 = party->mUnk_a00[r7].mFlags;
                j = (v14 & 2) ? (1) : (z);
                if (((v13 & 2) ? (1) : (z)) == j) {
                    h = (v14 & 4) ? (1) : (z);
                    if (((v13 & 4) ? (1) : (z)) == h) {
                        f = (v14 & 8) ? (1) : (z);
                        if (((v13 & 8) ? (1) : (z)) == f) {
                            i = &party->mUnk_a00[r7];
                            v7 = &i->mUnk_0c;
                            v5 = *v7;
                            v6 = *position;
                            func_020b141c(&v5, &v6);
                            s32 m = func_020b126c(&v5);
                            if (v11 > m) {
                                v11 = m;
                                v10 = r7;
                            }
                        }
                    }
                }
            }
        }
    }

    party->mTrailLinks[v10] = party->mUnk_9f8;
}

s32 func_02016740(Unk02017a30 *party) {
    s32 head = party->mUnk_9f8;
    if (head == -1) {
        return 0;
    }
    if (head < party->mTrailTailIndex) {
        return head - party->mTrailTailIndex + 65;
    }
    return head - party->mTrailTailIndex + 1;
}

void func_0201665c(Unk02017a30 *party) {
    s32 i = 0;
    party->mUnk_9ec = party->mUnk_9f0 = party->mUnk_9f4 = 0;
    party->mUnk_9e4 = 0;
    party->mUnk_9e8 = 0;
    party->mUnk_9f8 = -1;
    party->mTrailTailIndex = 0;
    party->mTrailSerial = 0;
    Unk02017a30C *lastPoint = &party->mUnk_a00[63];
    s32 z = 0;
    for (; i < 64; i++) {
        Unk02017a30C *n = &party->mUnk_a00[i];
        if (n) {
            n->mOlder = i > 0 ? &party->mUnk_a00[i - 1] : lastPoint;
            n->mNewer = i < 63 ? &party->mUnk_a00[i + 1] : &party->mUnk_a00[0];
            n->mSerial = z;
            n->mStepLength = z;
            n->mUnk_1c = z;
            n->mFlags = z;
        }
        party->mTrailLinks[i] = ~0;
    }
    s32 v2 = party->mUnk_20;
    s32 zero;
    s32 j = zero = 0;
    for (; j < v2; j++) {
        party->mUnk_24[j].mUnk_14.mUnk_00 = 0;
        party->mUnk_24[j].mUnk_14.mUnk_08 = zero;
        party->mUnk_24[j].mUnk_14.mUnk_0c = zero;
        party->mUnk_24[j].mUnk_14.mUnk_10.x = party->mUnk_24[j].mUnk_14.mUnk_10.y =
            party->mUnk_24[j].mUnk_14.mUnk_10.z = zero;
    }
}

static inline void func_020162ac_inline(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    func_020b141c(a, &c);
}

static inline void func_020162ac_inline2(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    func_020b1434(a, &c);
}

static inline Vec3 *func_020162ac_inline3(Unk02017a30 *a) {
    return &a->mUnk_04;
}

static inline Vec3 *func_020162ac_inline4(TrailTarget *a) {
    return &a->mUnk_10;
}

s32 GetFollowPosition(Unk02017a30 *party, s32 member, Vec3 *output, u8 d, u8 e, u8 f) {
    s32 t = party->mSpacing;
    s32 r7 = member * t;
    if (member == 255) {
        r7 = party->mUnk_20 * t;
        s32 n = func_02016740(party);
        if (n < 2) {
            *output = *func_020162ac_inline3(party);
        } else {
            s32 i = 1;
            for (; i < n; i++) {
                Unk02017a30C *p = func_02015d6c_inline(party, i - 1);
                Unk02017a30C *q = func_02015d6c_inline(party, i);
                if (q->mUnk_1c > r7) {
                    s32 r = DivideFixed(r7 - p->mUnk_1c, q->mUnk_1c - p->mUnk_1c);
                    if (r <= 0) {
                        *output = *func_0201676c_inline(p);
                    } else if (r >= 0x1000) {
                        *output = *func_0201676c_inline(q);
                    } else {
                        Vec3 w;
                        w = *func_0201676c_inline(q);
                        func_020162ac_inline(&w, *func_0201676c_inline(p));
                        func_020b12fc(&w, r);
                        func_020162ac_inline2(&w, *func_0201676c_inline(p));
                        *output = w;
                    }
                    break;
                }
            }
            if (i == n) {
                *output = *func_0201676c_inline(func_02015d6c_inline(party, n - 1));
            }
        }
        return 1;
    }
    party->mUnk_24[member].mUnk_30 = e;
    TrailTarget *s = &party->mUnk_24[member].mUnk_14;
    t = 0;
    Unk02017a30C *n = s->mUnk_00;
    if (n != 0) {
        if (s->mSerial == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        Unk02017a30C *m = n->mNewer;
        s32 l = n->mUnk_1c;
        if (l > 0 && (e == 0 || (!(n->mFlags & 2) && !(m->mFlags & 4))) && m->mUnk_1c < r7 && r7 <= l) {
            r7 = DivideFixed(r7 - m->mUnk_1c, l - m->mUnk_1c);
            if (r7 <= 0) {
                *output = *func_0201676c_inline(m);
            } else if (r7 >= 0x1000) {
                *output = *func_0201676c_inline(n);
            } else {
                Vec3 w;
                w = *func_0201676c_inline(n);
                func_020162ac_inline(&w, *func_0201676c_inline(m));
                func_020b12fc(&w, r7);
                func_020162ac_inline2(&w, *func_0201676c_inline(m));
                *output = w;
            }
            if (f != 0 && member > 0) {
                Vec3 u;
                u = *func_0201676c_inline(m);
                func_020162ac_inline(&u, *func_0201676c_inline(n));
                if (func_020b126c(&u) > 0) {
                    func_020b12cc(&u);
                    u.x = MUL_FIXED12_ROUNDED(u.x, 0x1000);
                    u.z = MUL_FIXED12_ROUNDED(u.z, 0x1000);
                    member &= 1;
                    if (member != 0) {
                        output->x -= u.z;
                        output->z += u.x;
                    } else {
                        output->x += u.z;
                        output->z -= u.x;
                    }
                }
            }
        } else {
            *output = *func_0201676c_inline(n);
        }
    } else if (s->mUnk_08 != 0) {
        *output = *func_020162ac_inline4(s);
    } else {
        void *h = &party->mUnk_24[member].mUnk_04;
        if (IsCharacterHandleValid(h)) {
            *output = *GetCharacterHandlePosition((Unk02003260G *) h);
        } else {
            *output = *func_020162ac_inline3(party);
        }
    }
    return 1;
}

s32 func_02016298(Unk02017a30 *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 1, 1);
}

s32 func_02016284(Unk02017a30 *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 0, 1);
}

s32 Unk02017a30::func_02016270(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 1, 0);
}

s32 Unk02017a30::func_0201625c(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 0, 0);
}

s32 Unk02017a30::func_020161f4(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    Unk02017a30C *n = mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = mUnk_24[b].mUnk_14.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        while (n->mUnk_1c > 0) {
            u8 f = n->mFlags;
            if (f & 2) {
                return 0;
            }
            if (f & 4) {
                return 0;
            }
            if (f & 8) {
                return 0;
            }
            n = n->mNewer;
        }
    }
    return 1;
}

s32 Unk02017a30::func_02016144(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    Unk02017a30C *n = mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = mUnk_24[b].mUnk_14.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        if ((n->mFlags & 2) != 0 || (n->mNewer->mFlags & 4) != 0) {
            s32 r = 0;
            for (; n->mUnk_1c > 0;) {
                n = n->mNewer;
                u8 f = n->mFlags;
                if ((f & 2) == 0 && (f & 4) == 0) {
                    r = 1;
                    Unk02003260A **h = (Unk02003260A **) &mUnk_24[b].mUnk_04;
                    Unk02003260A *o = IsCharacterHandleValid(h) ? *h : 0;
                    if (o != 0) {
                        if (o->vfunc_94(&n->mUnk_0c, o->mUnk_3ec)) {
                            r = 0;
                        }
                    }
                    break;
                }
            }
            return r;
        }
        return 0;
    }
    return 0;
}

Vec3 Unk02017a30::func_020160c0(s32 b) {
    if (b == 255) {
        return mUnk_04;
    }
    if (func_02016144(b)) {
        Unk02017a30C *m = mUnk_24[b].mUnk_14.mUnk_00->mNewer;
        u8 f;
        while (((f = m->mFlags) & 2) || (f & 4)) {
            if (m->mUnk_1c == 0) {
                return m->mUnk_0c;
            }
            m = m->mNewer;
        }
        return m->mUnk_0c;
    }
    Vec3 v;
    func_02016270(b, &v);
    return v;
}

void Unk02017a30::func_02016048(s32 b) {
    if (b == 255) {
        return;
    }
    s32 t = 0;
    Unk02017a30C *n = mUnk_24[b].mUnk_14.mUnk_00;
    if (n != 0) {
        u32 v1 = mUnk_24[b].mUnk_14.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        Unk02017a30C *m = n->mNewer;
        while ((m->mFlags & 2) || (m->mFlags & 4)) {
            if (m->mUnk_1c == 0) {
                break;
            }
            m = m->mNewer;
        }
        mUnk_24[b].mUnk_14.mUnk_00 = m;
        if (m != 0) {
            mUnk_24[b].mUnk_14.mSerial = m->mSerial;
            mUnk_24[b].mUnk_14.mUnk_0c = m->mUnk_1c;
            Vec3 *p = &m->mUnk_0c;
            mUnk_24[b].mUnk_14.mUnk_10 = *p;
            mUnk_24[b].mUnk_14.mUnk_08 = 1;
        }
    }
}

void func_02015d6c(Unk02017a30 *party) {
    Vec3 v1, v2, v3, v4;
    s32 length = func_02016740(party);
    u32 i;
    s32 wanted;
    s32 d1;
    u8 *v6;
    if (length < 2) {
        return;
    }
    s32 v7 = 1;
    enum Unk02015d6cA { Unk02015d6cA_0 };
    Unk02015d6cA t5 = (Unk02015d6cA) func_02015d6c_inline(party, length - 1);
    Unk02017a30C *v5 = (Unk02017a30C *) t5;
    for (i = 1; i < party->mUnk_20; i++) {
        Unk02017a30B *e = &party->mUnk_24[i];
        if (IsCharacterHandleValid(&e->mUnk_04)) {
            wanted = i * party->mSpacing;
            s32 v8 = 0;
            Unk02017a30C *v9 = e->mUnk_14.mUnk_00;
            if (v9 != 0) {
                u32 v10 = e->mUnk_14.mSerial;
                if (v10 == v9->mSerial) {
                    v8 = v7;
                }
            }
            if (v8 != 0) {
                Unk02017a30C *m = v9->mNewer;
                if (v9->mUnk_1c != 0) {
                    Vec3 *p = GetCharacterHandlePosition((Unk02003260G *) &e->mUnk_04);
                    Vec3 *q = &v9->mUnk_0c;
                    v1 = *q;
                    v2 = *p;
                    func_020b141c(&v1, &v2);
                    d1 = func_020b126c(&v1);
                    q = &m->mUnk_0c;
                    v3 = *q;
                    func_020b144c(&v1, &v3);
                    v4 = *p;
                    func_020b141c(&v1, &v4);
                    s32 d2 = func_020b126c(&v1);
                    s32 r2 = e->mUnk_00 == 1 ? v7 : 0;
                    v6 = &v9->mFlags;
                    s32 v11 = *v6 & 2;
                    if (v11 != 0 && d1 > d2) {
                        e->mUnk_14.mUnk_00 = m;
                        if (m != 0) {
                            e->mUnk_14.mSerial = m->mSerial;
                            e->mUnk_14.mUnk_0c = m->mUnk_1c;
                            q = &m->mUnk_0c;
                            e->mUnk_14.mUnk_10 = *q;
                            e->mUnk_14.mUnk_08 = v7;
                        }
                    } else if (m->mUnk_1c >= wanted) {
                        if (e->mUnk_30 == 0 || (v11 == 0 && (m->mFlags & 4) == 0)) {
                            if (r2 != 0 || d1 < 0x2000) {
                                e->mUnk_14.mUnk_00 = m;
                                if (m != 0) {
                                    e->mUnk_14.mSerial = m->mSerial;
                                    e->mUnk_14.mUnk_0c = m->mUnk_1c;
                                    q = &m->mUnk_0c;
                                    e->mUnk_14.mUnk_10 = *q;
                                    e->mUnk_14.mUnk_08 = v7;
                                }
                            }
                        }
                    }
                }
            } else if (e->mUnk_32 != 0) {
                Unk02017a30C *h = func_02015d6c_inline(party, 0);
                e->mUnk_14.mUnk_00 = h;
                if (h != 0) {
                    e->mUnk_14.mSerial = h->mSerial;
                    e->mUnk_14.mUnk_0c = h->mUnk_1c;
                    Vec3 *q = &h->mUnk_0c;
                    e->mUnk_14.mUnk_10 = *q;
                    e->mUnk_14.mUnk_08 = v7;
                }
                e->mUnk_32 = 0;
            } else {
                if (e->mUnk_14.mUnk_08 != 0) {
                    wanted = e->mUnk_14.mUnk_0c;
                }
                e->mUnk_14.mUnk_00 = v5;
                if (v5 != 0) {
                    e->mUnk_14.mSerial = v5->mSerial;
                    e->mUnk_14.mUnk_0c = v5->mUnk_1c;
                    Vec3 *q = &v5->mUnk_0c;
                    e->mUnk_14.mUnk_10 = *q;
                    e->mUnk_14.mUnk_08 = v7;
                }
                for (s32 j = v7; j < length; j++) {
                    Unk02017a30C *h = func_02015d6c_inline(party, j);
                    if (h->mUnk_1c > wanted) {
                        e->mUnk_14.mUnk_00 = h;
                        if (h != 0) {
                            e->mUnk_14.mSerial = h->mSerial;
                            e->mUnk_14.mUnk_0c = h->mUnk_1c;
                            Vec3 *q = &h->mUnk_0c;
                            e->mUnk_14.mUnk_10 = *q;
                            e->mUnk_14.mUnk_08 = v7;
                        }
                        break;
                    }
                }
            }
        } else {
            e->mUnk_14.mUnk_00 = 0;
            e->mUnk_14.mUnk_08 = 0;
            e->mUnk_14.mUnk_0c = 0;
            e->mUnk_14.mUnk_10.x = e->mUnk_14.mUnk_10.y = e->mUnk_14.mUnk_10.z = 0;
        }
    }
}

void func_02015cb4(Unk02017a30 *party) {
    if (party->mUnk_9e8 < 40) {
        party->mSpacing = 0x3000;
        return;
    }
    s32 offscreenIndex = 0;
    s32 offscreenRadius = 0;
    Unk02003260A *z = 0;
    for (u32 i = 0; i < party->mUnk_20; i++) {
        if (party->mUnk_24[i].mUnk_00 == 1) {
            Unk02003260A *o =
                IsCharacterHandleValid((u8 *) &party->mUnk_24[i] + 4) ? party->mUnk_24[i].mUnk_04.mUnk_00 : z;
            if (o) {
                Unk02040018E *p = o->mUnk_2f8;
                if (p) {
                    s32 q = o->mUnk_3ec + 8;
                    s32 w = -q;
                    if (func_0204fe90((Unk0204fe90 *) p, o->vfunc_130(), w, w) == 0) {
                        offscreenIndex = i;
                        offscreenRadius = q;
                    }
                }
            }
        }
    }
    if (offscreenIndex != 0) {
        party->mSpacing = (0xc000 - offscreenRadius) / offscreenIndex;
        if (party->mSpacing > 0x3000) {
            party->mSpacing = 0x3000;
        }
    }
}
