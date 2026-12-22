#include "main/code_020207ac.h"
#include "main/code_02065244.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_020655e0.h"
#include "main/code_0200889c.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "fixed_vector_math.h"
#include "code_020c1b28.h"

#pragma thumb off

static inline Vec3 GetViewOrigin() {
    Vec3 offset;
    if (data_020f44bc->mUnk_6f2c != NULL) {
        return data_020f44bc->mUnk_6f2c->mUnk_19ec;
    }
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    return offset;
}

static inline void CopyPosition(Vec3 *dst, Vec3 *src) {
    Vec3 y;
    y.x = src->x;
    y.y = src->y;
    y.z = src->z;
    func_020b144c(dst, &y);
}

// Tests the drawn line against the characters and records where it is hit.
s32 func_020209b0(CaptureLine *a) {
    BOOL f;
    BOOL g;
    s32 n = a->mUnk_1000;
    Vec3 p;
    Vec3 q;
    Vec3 r;
    Vec3 t;
    Vec3 w;
    Vec3 v;
    Unk0206a318C m;
    UnkStruct_020346f0 *c;
    s32 h;
    if (n < 0) {
        return 0;
    }
    f = FALSE;
    g = FALSE;
    v = GetViewOrigin();
    func_020b1468(&p, (s16) a->mUnk_0400[n].mUnk_00, 0, (s16) a->mUnk_0400[n].mUnk_02);
    func_020b1468(&q, (s16) a->mUnk_0400[0].mUnk_00, 0, (s16) a->mUnk_0400[0].mUnk_02);
    for (c = data_020f44bc->mUnk_6f2c->vfunc_10()->mFirst; c != NULL; c = c->mUnk_490) {
        Vec3 *s;
        s32 e;
        s32 i;
        s32 j;
        s32 k;
        s32 l;
        if ((c->mUnk_418 & 16) != 0 && (c->mUnk_2bf & 1) != 0 && c->mUnk_636 == 0 && c->func_020444cc() != 0) {
            s = c->vfunc_80();
            func_020b1468(&r, (s->x - v.x - 0x1000) >> 9, 0, (s->z - s->y - v.z - 0x600) >> 9);
            e = c->vfunc_79() >> 9;
            if (a->mUnk_4c9c == 0 && g == 0 && c->mUnk_65e != 0) {
                h = c->mUnk_6a0 / 10;
                if (a->mUnk_4c94 < h) {
                    func_020b144c(&a->mUnk_4ca0, &p);
                    a->mUnk_4cac.x = v.x + (p.x << 9);
                    a->mUnk_4cac.z = v.z + (p.z << 9);
                    a->mUnk_4cac.y = 0;
                    a->mUnk_4c94 = h;
                }
                g = TRUE;
                f = g;
            } else {
                i = q.x - r.x;
                j = q.z - r.z;
                if (DoesCircleTouchLine(r.x, r.z, e, a->mUnk_0400, a->mUnk_1000) != 0) {
                    if (a->mUnk_e1f8 == 15) {
                        k = func_020c1b28(i << 12, j << 12);
                        if (k >= 0) {
                            l = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        } else {
                            l = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
                        }
                        l = (s16) - (l << 2 >> 2);
                        if (k < 0) {
                            k = -k;
                        }
                        k = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                        func_020b1468(&t, l, 0, (s16) - (k << 2 >> 2));
                        c->func_020436b8(&t);
                        s = c->vfunc_80();
                        w.x = s->x;
                        w.y = s->y;
                        w.z = s->z;
                        func_0206f048(&m, func_0206a390(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &w, 0, 0, 0xffff,
                                                        0, 0, 6));
                    } else {
                        c->func_02043e5c();
                    }
                    if (a->mUnk_4c9c == 0 && c->mUnk_668 == 0) {
                        if (a->mUnk_4c94 == 0) {
                            func_020b144c(&a->mUnk_4ca0, &r);
                            CopyPosition(&a->mUnk_4cac, c->vfunc_80());
                        }
                        if (c->mUnk_2be == 2) {
                            h = c->mUnk_6a0 / 10;
                            if (a->mUnk_4c94 < h) {
                                func_020b144c(&a->mUnk_4ca0, &r);
                                CopyPosition(&a->mUnk_4cac, c->vfunc_80());
                                a->mUnk_4c94 = h;
                            }
                        }
                        f = TRUE;
                    }
                }
            }
        }
    }
    return f;
}

static inline Vec3 GetViewOriginOf(MapMgr *mapMgr) {
    Vec3 offset;
    if (mapMgr->mUnk_6f2c != NULL) {
        return mapMgr->mUnk_6f2c->mUnk_19ec;
    }
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    return offset;
}

// The same test against the circles placed on the map.
s32 func_020207ac(CaptureLine *a) {
    BOOL f;
    MapMgr *d;
    Vec3 v;
    Vec3 t;
    Vec3 u;
    Unk0206549cB *l;
    Unk0206549c *e;
    s32 x;
    s32 z;
    if (a->mUnk_1000 < 0) {
        return 0;
    }
    f = FALSE;
    d = data_020f44bc;
    v = GetViewOriginOf(d);
    x = v.x;
    z = v.z;
    l = &d->mUnk_6f2c->mUnk_798;
    for (e = l->mUnk_00; e != NULL; e = func_020655d8(e)) {
        if ((e->mUnk_44 & 1) != 0 && (e->mUnk_45 & 1) != 0) {
            s32 k;
            t.x = e->mUnk_00;
            t.y = e->mUnk_04;
            t.z = e->mUnk_08;
            func_020b1468(&u, (t.x - x - 0x1000) >> 9, 0, (t.z - t.y - z - 0x600) >> 9);
            if (DoesCircleTouchLine(u.x, u.z, e->mUnk_24 >> 9, a->mUnk_0400, a->mUnk_1000) != 0) {
                if (a->mUnk_4c9c == 0) {
                    if (a->mUnk_4c94 == 0) {
                        func_020b144c(&a->mUnk_4ca0, &u);
                        func_020b144c(&a->mUnk_4cac, &t);
                    }
                    k = FX_DivS32(e->mUnk_46, 10);
                    if (a->mUnk_4c94 < k) {
                        func_020b144c(&a->mUnk_4ca0, &u);
                        func_020b144c(&a->mUnk_4cac, &t);
                        a->mUnk_4c94 = k;
                    }
                    f = TRUE;
                }
                if (IsHitEffectKept((Unk020655e0 *) e) == 0) {
                    RequestHitAreaRemoval(l, e);
                }
            }
        }
    }
    return f;
}
