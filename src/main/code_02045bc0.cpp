#include "main/code_02045bc0.h"
#include "main/code_02045a44.h"
#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_02045a9c.h"
#include "main/code_02017b34.h"
#include "main/code_02002e6c.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"
#include "main/code_02007818.h"
#include "main/code_02019288.h"
#include "types.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_020194b0.h"

#pragma thumb off

static Unk02045a44A *data_020f44b4;

TPTarget::~TPTarget() {
    func_02046d9c((Unk02045a44B *) this, 0);
}

void func_02046d9c(Unk02045a44B *a, int b) {
    if ((a->mUnk_0c & 1) > 0) {
        if (b == 0) {
            func_02045a44(data_020f44b4, a);
        }
    } else if (b != 0) {
        func_02045a78(data_020f44b4, a);
    }
    if (b != 0) {
        a->mUnk_0c |= 1;
    } else {
        a->mUnk_0c &= ~1;
    }
}

static const Vec4 data_020dd95c = {-0x1000, 0x1000, 0x1000, -0x1000};

static const s32 data_020dd96c[5] = {0x2000, 0x3000, 0x4000, 0x5000, 0x6000};

inline UnkStruct_02046c30::~UnkStruct_02046c30() {}

TPTargetMgr::TPTargetMgr() : mUnk_04(0) {
    s32 i;
    data_020f44b4 = (Unk02045a44A *) this;
    mUnk_08[0].mUnk_00 = 0;
    mUnk_08[0].mUnk_01 = 1;
    mUnk_08[0].mUnk_05 = 1;
    mUnk_08[0].mUnk_04 = 0;
    mUnk_08[0].mUnk_02 = 0;
    mUnk_08[0].mUnk_03 = 0;
    mUnk_08[0].mUnk_10 = 6;
    for (i = 0; i < 7; i++) {
        mUnk_08[0].mUnk_06[i] = 1;
    }
    vfunc_11(0, mUnk_08[0].mUnk_04 == 0);
}

UnkStruct_02046c30::UnkStruct_02046c30() : mUnk_14(0), mUnk_15(0), mUnk_16(0) {
    Vec3 v = {0, 0, 0};
    mUnk_68 = v;
    Vec3 *t = &mUnk_68;
    mUnk_5c = *t;
    Vec4 w = data_020dd95c;
    mUnk_18.mUnk_40 = 2;
    mUnk_18.mUnk_30 = w.x;
    mUnk_18.mUnk_34 = w.y;
    mUnk_18.mUnk_38 = w.z;
    mUnk_18.mUnk_3c = w.wComponent;
    mUnk_78 = 0;
}

TPTargetMgr::~TPTargetMgr() {
    data_020f44b4 = 0;
}

Unk02003260A *func_020468f0(TPTargetMgr *a, Unk020346f0D *b, s32 c, s32 d, u8 e, u8 f) {
    TPTarget *v1[16];
    TPTarget *q;
    s32 i;
    s32 n;
    TPTarget *p;
    s32 m;
    s32 j;
    s32 v2;
    s32 k;
    s32 t;
    for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
        if (d == (data_020f18ac->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    for (p = a->mUnk_04, n = 0; p != 0; p = p->mUnk_04) {
        if ((p->mUnk_0c & 2) > 0) {
            if (func_02045a9c(a, d, p->mUnk_14)) {
                if (e != 0) {
                    if ((p->mUnk_0c & 4) <= 0) {
                        continue;
                    }
                    goto add;
                }
                if (f != 0 && (p->mUnk_0c & 8) <= 0) {
                    continue;
                }
                if (p->mUnk_10 == 0) {
                    if ((p->mUnk_18 - b->mUnk_00) * (p->mUnk_18 - b->mUnk_00) +
                            (p->mUnk_1c - b->mUnk_04) * (p->mUnk_1c - b->mUnk_04) >
                        *(s32 *) &p->mUnk_24 * *(s32 *) &p->mUnk_24) {
                        continue;
                    }
                    goto add;
                } else if (p->mUnk_10 == 1) {
                    s32 v3 = p->mUnk_18 - b->mUnk_00;
                    s32 v4 = p->mUnk_1c - b->mUnk_04;
                    if (v3 < 0) {
                        v3 = -v3;
                    }
                    if (v3 > p->mUnk_24) {
                        continue;
                    }
                    if (v4 < 0) {
                        v4 = -v4;
                    }
                    if (v4 > p->mUnk_26) {
                        continue;
                    }
                    goto add;
                } else if (p->mUnk_10 == 2) {
                    if (p->func_v4(b->mUnk_00, b->mUnk_04)) {
                        goto add;
                    }
                }
                continue;
            add:
                v1[n++] = p;
                if (n == 16) {
                    break;
                }
            }
        }
    }
    if (n > 0) {
        for (m = n; m > 0;) {
            v2 = -1;
            for (j = 0; j < n; j++) {
                q = v1[j];
                if (q != 0) {
                    if (v2 == -1 || (t = v1[v2]->mUnk_14) > (k = q->mUnk_14) ||
                        (t == k && v1[v2]->mUnk_20 < q->mUnk_20)) {
                        v2 = j;
                    }
                }
            }
            if (v2 == -1) {
                break;
            }
            q = v1[v2];
            if (q->func_v70(i, c)) {
                return (Unk02003260A *) q;
            }
            v1[v2] = 0;
            m--;
        }
    }
    return 0;
}

static inline s32 func_02046638_inline(s32 r) {
    if (r >= 0) {
        return data_020df688[((((r << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    return -data_020df688[((((-r << 16) / 0x6488) & 0xffff) >> 4) << 1];
}

enum Unk02046638A { Unk02046638A_0, Unk02046638A_1, Unk02046638A_2 };

static inline Unk020346f0D func_02046638_inline2(s32 x, Unk02046638A y) {
    Unk020346f0D t;
    t.mUnk_00 = x;
    t.mUnk_04 = y;
    return t;
}

int func_02046638(s32 a, Unk020346f0D *b, s32 c) {
    s32 d;
    s32 r;
    UnkStruct_02007bc4 *p = func_02017b74(&data_020f18ac->mUnk_60dc[a], 0);
    Unk02040018E *q;
    s32 s;
    if (p == 0) {
        return 0;
    }
    if (p->vfunc_08() != 1) {
        return 0;
    }
    if (p->mUnk_464 != 0) {
        return 0;
    }
    q = p->mUnk_2f8;
    if (q == 0) {
        return 0;
    }
    d = p->vfunc_138();
    if (d < 0) {
        d += 0x6488;
    }
    if (d < 0x648) {
        r = 0;
    } else if (d < 0x12d9) {
        r = 0xc91;
    } else if (d < 0x1f6a) {
        r = 0x1922;
    } else if (d < 0x2bfb) {
        r = 0x25b3;
    } else if (d < 0x388c) {
        r = 0x3244;
    } else if (d < 0x451d) {
        r = 0x3ed5;
    } else if (d < 0x51ae) {
        r = 0x4b66;
    } else if (d < 0x5e3f) {
        r = 0x57f7;
    } else {
        r = 0;
    }
    Vec3 w = *p->vfunc_130();
    s = -func_02046638_inline(r);
    w.x += c * s >> 12;
    if (r < 0) {
        r = -r;
    }
    w.z += c * -data_020df688[(((r << 16) / 0x6488 & 0xffff) >> 4 << 1) + 1] >> 12;
    Unk020346f0D u = func_02046638_inline2((w.x - q->mUnk_1a10.x - q->mUnk_19ec.x >> 9) + 128,
                                           (Unk02046638A) ((w.z - q->mUnk_1a10.z - q->mUnk_19ec.z >> 9) -
                                                           (w.y - q->mUnk_1a10.y - q->mUnk_19ec.y >> 9) + 96));
    *b = u;
    b->mUnk_04 -= 12;
    return 1;
}

int func_020465b4(TPTargetMgr *a, s32 b) {
    Unk020f18ac *g = data_020f18ac;
    UnkStruct_02007bc4 *p;
    s32 i;
    for (i = 0; i < g->mUnk_56e2; i++) {
        if (b == (g->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    p = func_02017b34(&g->mUnk_60dc[i]);
    if (p != 0) {
        if (func_02014038(p) != 0) {
            return 1;
        }
    }
    return 0;
}

int func_02046518(TPTargetMgr *a, s32 b) {
    Unk020f18ac *g;
    UnkStruct_02007bc4 *p;
    s32 i;
    if (a->mUnk_08[b].mUnk_02 != 0) {
        return 0;
    }
    g = data_020f18ac;
    for (i = 0; i < g->mUnk_56e2; i++) {
        if (b == (g->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    p = func_02017b34(&g->mUnk_60dc[i]);
    if (p != 0) {
        if (func_02013fdc(p) != 0) {
            return 1;
        }
    }
    return 0;
}
struct Unk020460e4W : Unk020346f0D {
    Unk020460e4W() {}
    ~Unk020460e4W() {}
};

int func_020460e4(TPTargetMgr *a, s32 b, Unk020346f0D *c, u32 d, u32 e, u32 f, u8 g, u8 h) {
    s32 r4 = 0;
    Unk020460e4W s2;
    Unk020460e4W t2;
    Unk020460e4W s1;
    Unk020460e4W t1;
    Unk020f18ac *p = data_020f18ac;
    s32 i = 0;
    s32 n = p->mUnk_56e2;
    for (; i < n; i++) {
        if (b == (p->mUnk_56e6 + 1)[i]) {
            break;
        }
    }
    if (d != 0) {
        Unk02003260A *x = func_020468f0(a, c, 0, b, g, h);
        s32 t = a->vfunc_12(b, c, x);
        r4 = (t & 2) != 0;
        if ((t & 1) != 0 && func_02045b08(a, b) != 0) {
            Vec3 v;
            *(Unk02003260A **) ((u8 *) a + 0x7c + b * 0x8c) = x;
            if (x != 0) {
                func_02007830((Unk02003260G *) ((u8 *) a + 0x80 + b * 0x8c), (Unk02003260A *) x->vfunc_0c());
                t1.mUnk_00 = *(s32 *) ((u8 *) x + 0x18);
                t1.mUnk_04 = *(s32 *) ((u8 *) x + 0x1c);
                t2 = t1;
                c->mUnk_00 = t2.mUnk_00;
                c->mUnk_04 = t2.mUnk_04;
            }
            func_020b1468(&v, c->mUnk_00 << 12, c->mUnk_04 << 12, 0);
            a->vfunc_6(b, 0);
            a->vfunc_7(b, &v);
            a->vfunc_8(b, &v);
            *((u8 *) a + 9 + b * 0x8c) = 0;
        }
    } else if (e != 0) {
        Unk02003260A *x = func_020468f0(a, c, 2, b, g, h);
        s32 t;
        Vec3 w;
        r4 = x != 0;
        func_020b1468(&w, c->mUnk_00 << 12, c->mUnk_04 << 12, 0);
        a->vfunc_8(b, &w);
        t = a->vfunc_14(b, x);
        if (func_02045b08(a, b) != 0) {
            if (t != 0 && x != *(Unk02003260A **) ((u8 *) a + b * 0x8c + 0x7c)) {
                u8 *q = (u8 *) a + 9 + b * 0x8c;
                if (*q == 0) {
                    a->vfunc_2(b);
                    *q = 1;
                }
            }
            Unk02003260G *v1 = (Unk02003260G *) ((u8 *) a + 0x80 + b * 0x8c);
            if (func_02007818(v1) != 0) {
                Unk02003260A *y = func_02007818(v1) != 0 ? v1->mUnk_00 : 0;
                Vec3 v;
                s1.mUnk_00 = y->mUnk_35c;
                s1.mUnk_04 = y->mUnk_360;
                s2 = s1;
                func_020b1468(&v, s2.mUnk_00 << 12, s2.mUnk_04 << 12, 0);
                a->vfunc_7(b, &v);
            }
        }
        if (t == 0) {
            u8 *q = (u8 *) a + 9 + b * 0x8c;
            if (*q != 0) {
                *q = 0;
                a->vfunc_4(b);
            }
        }
    } else if (f != 0) {
        Unk02003260A *x = func_020468f0(a, c, 1, b, g, h);
        r4 = x != 0;
        if (a->vfunc_13(b, x) != 0) {
            if (func_02045b08(a, b) != 0 && *((u8 *) a + b * 0x8c + 9) != 0) {
                a->vfunc_5(b);
            }
        } else {
            if (func_02045b08(a, b) != 0 && *((u8 *) a + b * 0x8c + 9) != 0) {
                a->vfunc_4(b);
            }
        }
        func_02007830((Unk02003260G *) ((u8 *) a + 0x80 + b * 0x8c), 0);
    }
    return r4;
}
void TPTargetMgr::func_02045bc0(s32 a) {
    u32 r8;
    u32 r7;
    u32 r6;
    s32 i;
    for (i = 0; i < (*(Unk020f18ac **) &data_020f18ac)->mUnk_56e2; i++) {
        if (a == ((*(Unk020f18ac **) &data_020f18ac)->mUnk_56e6 + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    if (i < 1) {
        r8 = func_02001af4(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        r7 = func_02001af0(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        r6 = func_02001af8(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000;
        Unk020346f0D v = data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]].mUnk_14;
        Unk020346f0D w;
        u32 f = func_02046518(this, a) == 0;
        s32 v1 = a * 0x8c;
        if (mUnk_08[a].mUnk_02 == 0) {
            if (f) {
                mUnk_08[a].mUnk_02 = 1;
                *(u32 *) ((u8 *) this + 0x90 + v1) = r6;
            }
        } else if (*(u32 *) ((u8 *) this + 0x90 + v1) != 0) {
            *(u32 *) ((u8 *) this + 0x90 + v1) = 0;
        } else if (r8 == 0 && r6 == 0 && r7 == 0) {
            mUnk_08[a].mUnk_02 = 0;
        }
        if (mUnk_08[a].mUnk_02 != 0) {
            r8 = 0;
            r6 = r8;
            r7 = *(u32 *) ((u8 *) this + 0x90 + v1);
        } else if (f) {
            r8 = 0;
            r7 = r8;
            r6 = r8;
        }
        if (mUnk_08[a].mUnk_00 != 0) {
            Unk02001af4 *o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
            u32 t = func_02001af8(o);
            if (t & func_02001ba4(o)) {
                r6 |= 0x4000;
            } else {
                Unk02001af4 *o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
                if (func_02001af0(o) & func_02001ba4(o)) {
                    mUnk_08[a].mUnk_00 = 0;
                    r7 |= 0x4000;
                }
            }
            v.mUnk_00 = ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_88;
            v.mUnk_04 = ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_8c;
            func_020460e4(this, a, &v, r8, r6, r7, 0, 0);
        } else if (func_02045a9c(this, a, 4)) {
            if ((r8 | r7 | r6) & 0x4000) {
                func_020460e4(this, a, &v, r8, r6, r7, 0, 0);
            } else if (func_02001a04(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]])) {
                if (func_020193c8(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[i], 12)) {
                    if (func_020465b4(this, i)) {
                        func_020460e4(this, a, &v, r8 | 0x4000, r6, r7, 1, 0);
                    }
                }
            } else {
                Unk02001af4 *o = &data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]];
                u32 t = func_02001af4(o);
                if ((t & func_02001ba4(o)) && f == 0) {
                    u32 k;
                    for (k = 0; k < 5; k++) {
                        if (func_02046638(i, &w, data_020dd96c[k])) {
                            r8 |= 0x4000;
                            if (func_020460e4(this, a, &w, r8, r6, r7, 0, 1)) {
                                mUnk_08[a].mUnk_00 = 1;
                                ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_88 = w.mUnk_00;
                                ((Unk02045bc0B *) ((u8 *) this + v1))->mUnk_8c = w.mUnk_04;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            func_020460e4(this, a, &v, 0, 0,
                          func_02001af0(&data_020f1878->mUnk_70[(data_020f18ac->mUnk_56e6 + 1)[i]]) & 0x4000, 0, 0);
        }
    }
    vfunc_10(a);
}
