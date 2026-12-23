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

void func_02016efc(Party *party, s32 value) {
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = value;
        }
    }
}

s32 func_02016ed4(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            return party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
        }
    }
    return 0;
}

void func_02016ea4(Party *party) {
    s32 z = 0;
    s32 y = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = y;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mUnk_34.mUnk_30 = z;
        }
    }
}

static inline TrailPoint *func_02016b30_inline(Party *a, s32 x) {
    return &a->mTrail[x];
}

void Party::CutTrailLoops() {
    Vec3 *v1;
    s32 n = GetTrailLength(this);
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
        s32 r7 = mTrailHeadIndex - i;
        if (r7 < 0) {
            r7 += 64;
        }
        s32 v = mTrailLinks[r7];
        if (v == ~p2) {
            continue;
        }
        v3 = mTrail[v].mSerial;
        v4 = mTrail[r7].mSerial;
        v5 = mMemberCount;
        s32 j = p0;
        for (; j < v5; j++) {
            s32 t = p1;
            u32 v6;
            TrailPoint *v7 = mMembers[j].mTrailTarget.mPoint;
            if (v7 != 0) {
                v6 = mMembers[j].mTrailTarget.mSerial;
                if (v6 == v7->mSerial) {
                    t = 1;
                }
            }
            if (t != 0) {
                v6 = mMembers[j].mTrailTarget.mSerial;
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
        TrailPoint *g1 = &mTrail[r7];
        v1 = &g1->mPosition;
        t1 = *v1;
        func_020b1434(&v8, &t1);
        TrailPoint *g2 = &mTrail[v];
        v1 = &g2->mPosition;
        t2 = *v1;
        func_020b1434(&v8, &t2);
        v8.x >>= 1;
        v8.y >>= 1;
        v8.z >>= 1;
        mTrail[r4].mPosition.x = v8.x;
        mTrail[r4].mPosition.y = v8.y;
        mTrail[r4].mPosition.z = v8.z;
        mTrail[r4].mFlags = 0;
        mTrail[r4].mFlags |= 0x10;
        s32 m1 = ~0;
        mTrailLinks[r7] = m1;
        mTrailLinks[r4] = m1;
        for (; i < n; i++) {
            s32 x;
            u32 v9;
            s32 w;
            x = mTrailHeadIndex - i;
            if (x < 0) {
                x += 64;
            }
            w = mTrailLinks[x];
            if (w == ~0) {
                continue;
            }
            v9 = mTrail[w].mSerial;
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
            TrailPoint *v7 = mMembers[k].mTrailTarget.mPoint;
            if (v7 != 0) {
                u32 v12 = mMembers[k].mTrailTarget.mSerial;
                if (v12 == v7->mSerial) {
                    t = 1;
                }
            }
            v10[k] = t;
            v11[k] = mMembers[k].mTrailTarget.mSerial;
        }
        s32 h = mTrailHeadIndex - n;
        if (h < 0) {
            h += 64;
        }
        r4--;
        if (r4 < 0) {
            r4 += 64;
        }
        while (r7 != h) {
            mTrail[r4].mSerial = mTrail[r7].mSerial;
            mTrail[r4].mPosition = mTrail[r7].mPosition;
            mTrail[r4].mStepLength = mTrail[r7].mStepLength;
            mTrail[r4].mHeadDistance = mTrail[r7].mHeadDistance;
            mTrail[r4].mPosition = mTrail[r7].mPosition;
            mTrail[r4].mFlags = mTrail[r7].mFlags;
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
                        s32 x = mTrailHeadIndex - l;
                        if (x < 0) {
                            x += 64;
                        }
                        if (v11[k] == mTrail[x].mSerial) {
                            mMembers[k].mTrailTarget.mPoint = func_02016b30_inline(this, x);
                            if (func_02016b30_inline(this, x) != 0) {
                                mMembers[k].mTrailTarget.mSerial = mTrail[x].mSerial;
                                mMembers[k].mTrailTarget.mHeadDistance = mTrail[x].mHeadDistance;
                                v1 = &func_02016b30_inline(this, x)->mPosition;
                                mMembers[k].mTrailTarget.mPosition = *v1;
                                mMembers[k].mTrailTarget.mHasPosition = 1;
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

static inline TrailPoint *func_02015d6c_inline(Party *a, s32 i) {
    if (i < 0) {
        i = 0;
    }
    if (i >= GetTrailLength(a)) {
        i = GetTrailLength(a) - 1;
    }
    s32 x = a->mTrailHeadIndex - i;
    if (x < 0) {
        x += 64;
    }
    return &a->mTrail[x];
}

static inline Vec3 *func_0201676c_inline(TrailPoint *n1) {
    return &n1->mPosition;
}

void AddTrailPoint(Party *party, Vec3 *position, s32 c, s32 d, u8 e) {
    Vec3 v1;
    Vec3 v3;
    Vec3 v5;
    Vec3 v2;
    Vec3 v4;
    Vec3 v6;
    Vec3 *v7;
    s32 addPoint = 0;
    s32 length = GetTrailLength(party);
    s32 moved;
    s32 f;
    s32 h;
    TrailPoint *i;
    s32 j;
    if (length == 0) {
        moved = addPoint;
        party->mTrailTailIndex = moved;
        party->mTrailHeadIndex = party->mTrailTailIndex;
    } else {
        TrailPoint *n7 = func_02015d6c_inline(party, 0);
        Vec3 *q7 = &n7->mPosition;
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
            TrailPoint *n1 = func_02015d6c_inline(party, 1);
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
        party->mTrailHeadIndex++;
        if (party->mTrailHeadIndex == 64) {
            party->mTrailHeadIndex = 0;
        }
        if (party->mTrailTailIndex == party->mTrailHeadIndex) {
            party->mTrailTailIndex++;
            if (party->mTrailTailIndex == 64) {
                party->mTrailTailIndex = 0;
            }
        }
        party->mTrailSerial++;
    }
    TrailPoint *g = &party->mTrail[party->mTrailHeadIndex];
    g->mSerial = party->mTrailSerial;
    g->mStepLength = 0;
    g->mHeadDistance = 0;
    g->mPosition = *position;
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
    party->mTrailLinks[party->mTrailHeadIndex] = m1;
    party->CutTrailLoops();
    s32 v9 = 0;
    s32 v10 = -1;
    s32 v11 = 0x2000;
    s32 v12 = GetTrailLength(party);
    s32 z = 0;
    for (s32 k = 0; k < v12; k++) {
        s32 r7 = party->mTrailHeadIndex - k;
        if (r7 < 0) {
            r7 += 64;
        }
        party->mTrail[r7].mHeadDistance = v9;
        v9 += party->mTrail[r7].mStepLength;
        if (k > 3) {
            if (party->mTrailLinks[r7] == ~z) {
                u8 v14 = g->mFlags;
                u8 v13 = party->mTrail[r7].mFlags;
                j = (v14 & 2) ? (1) : (z);
                if (((v13 & 2) ? (1) : (z)) == j) {
                    h = (v14 & 4) ? (1) : (z);
                    if (((v13 & 4) ? (1) : (z)) == h) {
                        f = (v14 & 8) ? (1) : (z);
                        if (((v13 & 8) ? (1) : (z)) == f) {
                            i = &party->mTrail[r7];
                            v7 = &i->mPosition;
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

    party->mTrailLinks[v10] = party->mTrailHeadIndex;
}

s32 GetTrailLength(Party *party) {
    s32 head = party->mTrailHeadIndex;
    if (head == -1) {
        return 0;
    }
    if (head < party->mTrailTailIndex) {
        return head - party->mTrailTailIndex + 65;
    }
    return head - party->mTrailTailIndex + 1;
}

void ResetTrail(Party *party) {
    s32 i = 0;
    party->mUnk_9ec = party->mUnk_9f0 = party->mUnk_9f4 = 0;
    party->mUnk_9e4 = 0;
    party->mStillFrames = 0;
    party->mTrailHeadIndex = -1;
    party->mTrailTailIndex = 0;
    party->mTrailSerial = 0;
    TrailPoint *lastPoint = &party->mTrail[63];
    s32 z = 0;
    for (; i < 64; i++) {
        TrailPoint *n = &party->mTrail[i];
        if (n) {
            n->mOlder = i > 0 ? &party->mTrail[i - 1] : lastPoint;
            n->mNewer = i < 63 ? &party->mTrail[i + 1] : &party->mTrail[0];
            n->mSerial = z;
            n->mStepLength = z;
            n->mHeadDistance = z;
            n->mFlags = z;
        }
        party->mTrailLinks[i] = ~0;
    }
    s32 v2 = party->mMemberCount;
    s32 zero;
    s32 j = zero = 0;
    for (; j < v2; j++) {
        party->mMembers[j].mTrailTarget.mPoint = 0;
        party->mMembers[j].mTrailTarget.mHasPosition = zero;
        party->mMembers[j].mTrailTarget.mHeadDistance = zero;
        party->mMembers[j].mTrailTarget.mPosition.x = party->mMembers[j].mTrailTarget.mPosition.y =
            party->mMembers[j].mTrailTarget.mPosition.z = zero;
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

static inline Vec3 *func_020162ac_inline3(Party *a) {
    return &a->mPosition;
}

static inline Vec3 *func_020162ac_inline4(TrailTarget *a) {
    return &a->mPosition;
}

s32 GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 d, u8 e, u8 f) {
    s32 t = party->mSpacing;
    s32 r7 = member * t;
    if (member == 255) {
        r7 = party->mMemberCount * t;
        s32 n = GetTrailLength(party);
        if (n < 2) {
            *output = *func_020162ac_inline3(party);
        } else {
            s32 i = 1;
            for (; i < n; i++) {
                TrailPoint *p = func_02015d6c_inline(party, i - 1);
                TrailPoint *q = func_02015d6c_inline(party, i);
                if (q->mHeadDistance > r7) {
                    s32 r = DivideFixed(r7 - p->mHeadDistance, q->mHeadDistance - p->mHeadDistance);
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
    party->mMembers[member].mUnk_30 = e;
    TrailTarget *s = &party->mMembers[member].mTrailTarget;
    t = 0;
    TrailPoint *n = s->mPoint;
    if (n != 0) {
        if (s->mSerial == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        TrailPoint *m = n->mNewer;
        s32 l = n->mHeadDistance;
        if (l > 0 && (e == 0 || (!(n->mFlags & 2) && !(m->mFlags & 4))) && m->mHeadDistance < r7 && r7 <= l) {
            r7 = DivideFixed(r7 - m->mHeadDistance, l - m->mHeadDistance);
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
    } else if (s->mHasPosition != 0) {
        *output = *func_020162ac_inline4(s);
    } else {
        void *h = &party->mMembers[member].mCharacter;
        if (IsCharacterHandleValid(h)) {
            *output = *GetCharacterHandlePosition((Unk02003260G *) h);
        } else {
            *output = *func_020162ac_inline3(party);
        }
    }
    return 1;
}

s32 func_02016298(Party *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 1, 1);
}

s32 func_02016284(Party *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 0, 1);
}

s32 Party::func_02016270(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 1, 0);
}

s32 Party::func_0201625c(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 0, 0);
}

s32 Party::func_020161f4(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        while (n->mHeadDistance > 0) {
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

s32 Party::func_02016144(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        if ((n->mFlags & 2) != 0 || (n->mNewer->mFlags & 4) != 0) {
            s32 r = 0;
            for (; n->mHeadDistance > 0;) {
                n = n->mNewer;
                u8 f = n->mFlags;
                if ((f & 2) == 0 && (f & 4) == 0) {
                    r = 1;
                    Unk02003260A **h = (Unk02003260A **) &mMembers[b].mCharacter;
                    Unk02003260A *o = IsCharacterHandleValid(h) ? *h : 0;
                    if (o != 0) {
                        if (o->vfunc_94(&n->mPosition, o->mUnk_3ec)) {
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

Vec3 Party::func_020160c0(s32 b) {
    if (b == 255) {
        return mPosition;
    }
    if (func_02016144(b)) {
        TrailPoint *m = mMembers[b].mTrailTarget.mPoint->mNewer;
        u8 f;
        while (((f = m->mFlags) & 2) || (f & 4)) {
            if (m->mHeadDistance == 0) {
                return m->mPosition;
            }
            m = m->mNewer;
        }
        return m->mPosition;
    }
    Vec3 v;
    func_02016270(b, &v);
    return v;
}

void Party::func_02016048(s32 b) {
    if (b == 255) {
        return;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        TrailPoint *m = n->mNewer;
        while ((m->mFlags & 2) || (m->mFlags & 4)) {
            if (m->mHeadDistance == 0) {
                break;
            }
            m = m->mNewer;
        }
        mMembers[b].mTrailTarget.mPoint = m;
        if (m != 0) {
            mMembers[b].mTrailTarget.mSerial = m->mSerial;
            mMembers[b].mTrailTarget.mHeadDistance = m->mHeadDistance;
            Vec3 *p = &m->mPosition;
            mMembers[b].mTrailTarget.mPosition = *p;
            mMembers[b].mTrailTarget.mHasPosition = 1;
        }
    }
}

void UpdateTrailTargets(Party *party) {
    Vec3 v1, v2, v3, v4;
    s32 length = GetTrailLength(party);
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
    TrailPoint *v5 = (TrailPoint *) t5;
    for (i = 1; i < party->mMemberCount; i++) {
        PartyMember *e = &party->mMembers[i];
        if (IsCharacterHandleValid(&e->mCharacter)) {
            wanted = i * party->mSpacing;
            s32 v8 = 0;
            TrailPoint *v9 = e->mTrailTarget.mPoint;
            if (v9 != 0) {
                u32 v10 = e->mTrailTarget.mSerial;
                if (v10 == v9->mSerial) {
                    v8 = v7;
                }
            }
            if (v8 != 0) {
                TrailPoint *m = v9->mNewer;
                if (v9->mHeadDistance != 0) {
                    Vec3 *p = GetCharacterHandlePosition((Unk02003260G *) &e->mCharacter);
                    Vec3 *q = &v9->mPosition;
                    v1 = *q;
                    v2 = *p;
                    func_020b141c(&v1, &v2);
                    d1 = func_020b126c(&v1);
                    q = &m->mPosition;
                    v3 = *q;
                    func_020b144c(&v1, &v3);
                    v4 = *p;
                    func_020b141c(&v1, &v4);
                    s32 d2 = func_020b126c(&v1);
                    s32 r2 = e->mKind == PARTY_MEMBER_POKEMON ? v7 : 0;
                    v6 = &v9->mFlags;
                    s32 v11 = *v6 & 2;
                    if (v11 != 0 && d1 > d2) {
                        e->mTrailTarget.mPoint = m;
                        if (m != 0) {
                            e->mTrailTarget.mSerial = m->mSerial;
                            e->mTrailTarget.mHeadDistance = m->mHeadDistance;
                            q = &m->mPosition;
                            e->mTrailTarget.mPosition = *q;
                            e->mTrailTarget.mHasPosition = v7;
                        }
                    } else if (m->mHeadDistance >= wanted) {
                        if (e->mUnk_30 == 0 || (v11 == 0 && (m->mFlags & 4) == 0)) {
                            if (r2 != 0 || d1 < 0x2000) {
                                e->mTrailTarget.mPoint = m;
                                if (m != 0) {
                                    e->mTrailTarget.mSerial = m->mSerial;
                                    e->mTrailTarget.mHeadDistance = m->mHeadDistance;
                                    q = &m->mPosition;
                                    e->mTrailTarget.mPosition = *q;
                                    e->mTrailTarget.mHasPosition = v7;
                                }
                            }
                        }
                    }
                }
            } else if (e->mSnapToHead != 0) {
                TrailPoint *h = func_02015d6c_inline(party, 0);
                e->mTrailTarget.mPoint = h;
                if (h != 0) {
                    e->mTrailTarget.mSerial = h->mSerial;
                    e->mTrailTarget.mHeadDistance = h->mHeadDistance;
                    Vec3 *q = &h->mPosition;
                    e->mTrailTarget.mPosition = *q;
                    e->mTrailTarget.mHasPosition = v7;
                }
                e->mSnapToHead = 0;
            } else {
                if (e->mTrailTarget.mHasPosition != 0) {
                    wanted = e->mTrailTarget.mHeadDistance;
                }
                e->mTrailTarget.mPoint = v5;
                if (v5 != 0) {
                    e->mTrailTarget.mSerial = v5->mSerial;
                    e->mTrailTarget.mHeadDistance = v5->mHeadDistance;
                    Vec3 *q = &v5->mPosition;
                    e->mTrailTarget.mPosition = *q;
                    e->mTrailTarget.mHasPosition = v7;
                }
                for (s32 j = v7; j < length; j++) {
                    TrailPoint *h = func_02015d6c_inline(party, j);
                    if (h->mHeadDistance > wanted) {
                        e->mTrailTarget.mPoint = h;
                        if (h != 0) {
                            e->mTrailTarget.mSerial = h->mSerial;
                            e->mTrailTarget.mHeadDistance = h->mHeadDistance;
                            Vec3 *q = &h->mPosition;
                            e->mTrailTarget.mPosition = *q;
                            e->mTrailTarget.mHasPosition = v7;
                        }
                        break;
                    }
                }
            }
        } else {
            e->mTrailTarget.mPoint = 0;
            e->mTrailTarget.mHasPosition = 0;
            e->mTrailTarget.mHeadDistance = 0;
            e->mTrailTarget.mPosition.x = e->mTrailTarget.mPosition.y = e->mTrailTarget.mPosition.z = 0;
        }
    }
}

void UpdateFollowSpacing(Party *party) {
    if (party->mStillFrames < 40) {
        party->mSpacing = 0x3000;
        return;
    }
    s32 offscreenIndex = 0;
    s32 offscreenRadius = 0;
    Unk02003260A *z = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == 1) {
            Unk02003260A *o =
                IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4) ? party->mMembers[i].mCharacter.mUnk_00 : z;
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
