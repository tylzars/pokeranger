#include "main/code_02040018.h"
#include "main/code_0204124c.h"
#include "main/code_02040d7c.h"
#include "main/code_02042b98.h"
#include "main/code_0202d20c.h"
#include "main/code_02058918.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02059db8.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void func_02040018(Unk0206a318C *p, UnkStruct_020346f0 *a, u32 b, Vec3 *c, Vec3 *d, Vec3 *e, u16 f) {
    Unk02040018C *x = (Unk02040018C *) a;
    u16 u = func_02040098(a);
    if (b == 0x123) {
        u = u | 6;
    }
    if (b - 0x19c <= 1) {
        u = 4;
    }
    Unk0206a318B *r = func_0206a390((u8 *) x->mUnk_2f8 + 0x19b0, b, a, c, d, e, f, u, x->mUnk_673, 1);
    func_0206f048(p, r);
    func_0206e8b8(p, 0);
}

u16 func_02040098(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    int g = 1;
    int v = x->mUnk_4a0;
    if (v != 1 && v != 3) {
        g = 0;
    }
    u16 r = g ? 0 : 0x11;
    if (v == 3) {
        r = r | 4;
    }
    return r;
}

Unk02040018G *func_020400c8(UnkStruct_020346f0 *a, int b, Vec3 *c) {
    Unk02040018C *x = (Unk02040018C *) a;
    Unk02040018R s;
    s.mUnk_00 = b;
    s.mUnk_04 = c->x;
    s.mUnk_08 = c->y;
    s.mUnk_0c = c->z;
    s.mUnk_10 = x->vfunc_11();
    s.mUnk_12 = x->vfunc_10();
    Unk02003260A *t = func_020038b0(data_020f1884);
    Unk02040018G *r = (Unk02040018G *) t;
    if (t != 0) {
        r = func_02094888(t, &s, x->mUnk_2f8);
    }
    func_02058c0c(x->mUnk_2f8->mUnk_19e4, (Unk02003260A *) r, x->mUnk_4ac);
    r->mUnk_478 = x->mUnk_478;
    return r;
}

UnkStruct_020346f0 *func_02040140(UnkStruct_020346f0 *a, int b, Vec3 *c, int d) {
    Unk02040018C *x = (Unk02040018C *) a;
    Unk02040018S s;
    s.mUnk_00 = b;
    s.mUnk_04 = x->mUnk_4a0;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = c->x;
    s.mUnk_0c.y = c->y;
    s.mUnk_0c.z = c->z;
    s.mUnk_18 = d;
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_28 = 1;
    s.mUnk_2a = 0;
    s.mUnk_2c = a;
    Unk02003260A *t = func_020038b0(data_020f1884);
    if (t != 0) {
        return (UnkStruct_020346f0 *) func_0202d20c(t, &s, x->mUnk_2f8);
    }
    return (UnkStruct_020346f0 *) t;
}

int func_02040198(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    int v = x->vfunc_4();
    if (v == 0xe7 || v == 0xe9 || v == 0xeb) {
        if (x->mUnk_639 != 0) {
            if (func_02044044(a) >= 100) {
                return 1;
            }
        }
    }
    return 0;
}

void func_020401cc(UnkStruct_020346f0 *a) {
    ((Unk02040018C *) a)->mUnk_66f = 1;
}

// non-matching: order: branch sense: beq at +0x6 and the 1 path first; the bne at +0x6 has the 0 path first
int func_020401d8(UnkStruct_020346f0 *a) {
    if (((Unk02040018C *) a)->mUnk_618 == 21) {
        return 0;
    }
    return 1;
}

int func_020401ec(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    Unk02040018O *o = (Unk02040018O *) data_020f18c8;
    if (o->vfunc_65(0) != 0) {
        return 0;
    }
    if (((Unk02040018O *) x->mUnk_2f8)->vfunc_30() < 60) {
        return 1;
    }
    if (x->mUnk_686 == 0) {
        if (func_02042b98(a) != 0) {
            return 1;
        }
    }
    if (x->mUnk_66d != 0) {
        return 1;
    }
    return 0;
}

int func_02040254(UnkStruct_020346f0 *a) {
    return 0;
}

int func_02040258(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    if (x->mUnk_623 != 0) {
        return 1;
    }
    if (x->vfunc_76()->y == 0) {
        return 1;
    }
    return 0;
}

int func_02040288(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    Vec3 p = func_0205683c(&x->mUnk_2f8);
    Vec3 q = *x->vfunc_76();
    s32 t = x->mUnk_4b8->mUnk_08 << 9;
    s32 d = t + (t >> 1);
    if (q.x > p.x + d) {
        if (q.x < p.x - d + 0x20000) {
            if (q.z - q.y > p.z + d) {
                if (q.z - q.y < p.z - d + 0x18000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// non-matching: frame: stack: the Vec3 at sp+24 and the Vec3 at sp+48 swap places (the second call writes sp+24, the
// first sp+48); two of the three Vec3 loads and stores differ in offset
int func_02040310(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    Vec3 p = func_0205683c(&x->mUnk_2f8);
    Vec3 q = *x->vfunc_76();
    if (q.x > p.x + 0x5000 && q.x < p.x + 0x1b000 && q.z > p.z + 0x5000 && q.z < p.z + 0x13000) {
        return 0;
    }
    Vec3 v;
    Vec3 w;
    func_02040d7c(&v, a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    s32 r = func_02044728(x->mUnk_6bc, func_0204487c(func_020414c8(a, &w)), 0x3243);
    if (r < 0) {
        r = -r;
    }
    if (r < 0x10c1) {
        return 0;
    }
    return 1;
}

int func_020403d0(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    s32 r = x->mUnk_4b8->mUnk_08 << 9;
    if (x->vfunc_7() == 0x52) {
        r = 0xc0;
    } else {
        r = r + (r >> 1);
    }
    Unk02040018F t = func_020567c4(&x->mUnk_2f8, x->vfunc_76());
    if (t.mUnk_04 << 9 < -r) {
        if (x->vfunc_76()->y > 0xc000) {
            return 1;
        }
    }
    return 0;
}

int func_02040444(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    Unk02040018F t = func_020567c4(&x->mUnk_2f8, x->vfunc_76());
    if (t.mUnk_00 < 0x40 || t.mUnk_00 > 0xc0) {
        return 1;
    }
    return 0;
}

// non-matching: order: the final 12-byte copy is three ldr/str pairs, not ldmia/stmia with the pointer advancing; 4
// words differ
void func_02040480(Vec3 *o, UnkStruct_020346f0 *a, int b) {
    Unk02040018C *x = (Unk02040018C *) a;
    Vec3 p = *x->vfunc_76();
    Unk02040018F t = func_020567c4(&x->mUnk_2f8, &p);
    s32 e;
    if (b != 0) {
        if (t.mUnk_00 > 0x80) {
            e = 0x20;
        } else {
            e = 0xe0;
        }
    } else {
        if (t.mUnk_00 < 0x80) {
            e = 0x20;
        } else {
            e = 0xe0;
        }
    }
    p.x = p.x + ((e - t.mUnk_00) << 9);
    if (t.mUnk_04 < 0x20) {
        p.z = p.z + ((0x20 - t.mUnk_04) << 9);
    } else if (t.mUnk_04 > 0xa0) {
        p.z = p.z + ((0xa0 - t.mUnk_04) << 9);
    }
    *o = p;
}

// non-matching: size, frame: the Vec3 at sp+0 vs the Vec3 at sp+12 swap places; lsls r6, r0, #1 vs adds r6, r0, r0;
// three ldr/str pairs vs ldmia r2!, stmia r5! in the final copy; 4 bytes larger
void func_02040abc(Vec3 *o, UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    s32 d = x->mUnk_4b8->mUnk_08 * 2;
    Vec3 t;
    func_02040d7c(&t, a);
    Vec3 p = t;
    Vec3 w;
    w.x = p.x;
    w.y = p.y;
    w.z = p.z;
    s32 s = func_020414c8(a, &w);
    d = 0x80 - d;
    s32 c;
    if (s >= 0) {
        c = data_020df688[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        c = -data_020df688[(((-s << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    p.x = p.x + d * -(c >> 3);
    if (s < 0) {
        s = -s;
    }
    s32 k = data_020df688[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    p.z = p.z + d * -(k >> 3);
    *o = p;
}

// non-matching: order: final 12-byte copy at +0x118: three ldr/str pairs vs add r3 sp, ldmia r3!, ldr r2, stmia r2!,
// ldr, str pair; 5 words differ
void func_02040720(Vec3 *o, UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    Vec3 r;
    if (x->mUnk_4a0 == 0) {
        Vec3 t = x->mUnk_5f8;
        s32 g = func_0204124c(a);
        r.y = t.y;
        s32 h = g >> 3;
        s32 z = t.z;
        do {
            r.x = t.x + (func_02044aa0(h) << 3);
            r.z = z + (func_02044aa0(h) << 3);
        } while (func_02040e78(a, &r) != 0);
    } else if (x->mUnk_4a0 == 1) {
        r.x = x->mUnk_694;
        r.y = x->mUnk_698;
        r.z = x->mUnk_69c;
    } else if (x->mUnk_4a0 == 2) {
        s32 p;
        s32 q;
        s32 u;
        s32 v;
        switch (x->mUnk_4b8->mUnk_30->mUnk_0f) {
            case 1:
                p = 0x40;
                q = 0x4a;
                u = 0xc0;
                v = 0xa2;
                break;
            case 2:
                p = 0x50;
                q = 0x46;
                u = 0xb0;
                v = 0x8e;
                break;
            case 3:
                p = 0x12;
                q = 0x5a;
                u = 0xee;
                v = 0xb4;
                break;
            case 4:
                p = 0x20;
                q = 0x50;
                u = 0xe0;
                v = 0xa2;
                break;
            default:
                p = 0x20;
                q = 0x3d;
                u = 0xe0;
                v = 0xaa;
                break;
        }
        r = func_0205683c(&x->mUnk_2f8);
        r.x = r.x + ((p + func_02044ab4(u - p)) << 9);
        r.z = r.z + ((q + func_02044ab4(v - q)) << 9);
    } else {
        Vec3 *g = &x->mUnk_5f8;
        r.x = g->x;
        r.y = g->y;
        r.z = g->z;
    }
    *o = r;
}

int func_02040868(UnkStruct_020346f0 *a, Vec3 *b, s32 *c, s32 *d) {
    Unk02040018C *x = (Unk02040018C *) a;
    s32 v3 = func_02043d44(a);
    s32 d1;
    s32 d2;
    s32 g1;
    s32 g2;
    s32 f1 = 0;
    s32 f2 = 0;
    s32 e1;
    s32 e2;
    Vec3 *o1;
    Vec3 *o2;
    Vec3 v1;
    Vec3 v2;
    s32 m = x->mUnk_675;
    if (func_02044948(&v1) != 0) {
        v1.z = v1.z + x->mUnk_6c4;
        o1 = x->vfunc_76();
        d1 = func_020446f0(o1->x - v1.x, x->vfunc_76()->z - v1.z);
        if (m != 0 || d1 < v3) {
            e1 = x->vfunc_76()->z - v1.z;
            g1 = func_0204487c(func_020c1b28(x->vfunc_76()->x - v1.x, e1));
            if (m != 0 || func_020413f0(a, g1) != 0) {
                f1 = 1;
            }
        }
    }
    if (func_020449f4(&v2) != 0) {
        v2.z = v2.z + x->mUnk_6c4;
        o2 = x->vfunc_76();
        d2 = func_020446f0(o2->x - v2.x, x->vfunc_76()->z - v2.z);
        if (m != 0 || d2 < v3) {
            e2 = x->vfunc_76()->z - v2.z;
            g2 = func_0204487c(func_020c1b28(x->vfunc_76()->x - v2.x, e2));
            if (m != 0 || func_020413f0(a, g2) != 0) {
                f2 = 1;
            }
        }
    }
    if (m == 0) {
        m = x->mUnk_4b8->mUnk_30->mUnk_27;
    }
    switch (m) {
        case 1:
            if (f1 != 0 || f2 != 0) {
                b->x = v1.x;
                b->y = v1.y;
                b->z = v1.z;
                *c = g1;
                *d = d1;
                x->mUnk_675 = m;
                return 1;
            }
            break;
        case 2:
            if (f1 != 0 || f2 != 0) {
                b->x = v2.x;
                b->y = v2.y;
                b->z = v2.z;
                *c = g2;
                *d = d2;
                x->mUnk_675 = m;
                return 1;
            }
            break;
        default:
            if (f1 != 0 && f2 != 0) {
                if (d1 < d2) {
                    b->x = v1.x;
                    b->y = v1.y;
                    b->z = v1.z;
                    *c = g1;
                    *d = d1;
                    x->mUnk_675 = 1;
                } else {
                    b->x = v2.x;
                    b->y = v2.y;
                    b->z = v2.z;
                    *c = g2;
                    *d = d2;
                    x->mUnk_675 = 2;
                }
                return 1;
            } else if (f1 != 0) {
                b->x = v1.x;
                b->y = v1.y;
                b->z = v1.z;
                *c = g1;
                *d = d1;
                x->mUnk_675 = 1;
                return 1;
            } else if (f2 != 0) {
                b->x = v2.x;
                b->y = v2.y;
                b->z = v2.z;
                *c = g2;
                *d = d2;
                x->mUnk_675 = 2;
                return 1;
            }
            break;
    }
    return 0;
}

void func_02040518(UnkStruct_020346f0 *a) {
    Unk02040018C *x = (Unk02040018C *) a;
    u32 v4;
    s32 i;
    s32 v5;
    u32 r;
    s32 v6;
    s32 v7;
    Vec3 q;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 w;
    s32 v8;
    s32 v9;
    s32 f;
    if (x->vfunc_7() == 0xd4 && x->mUnk_4a0 == 2 && x->mUnk_618 == 11) {
        func_02040abc(&v1, a);
        v8 = v1.x;
        v5 = v1.y;
        v9 = v1.z;
    } else {
        func_02042be8(a, &v6, &v7);
        f = 0;
        if (x->mUnk_4a0 == 0 || x->mUnk_4a0 == 2) {
            r = func_02042bb8(a);
            if (r != 0) {
                if (func_02044ab4(100) < r) {
                    if (x->mUnk_4a0 == 2 && func_02040288(a) == 0) {
                        v4 = x->mUnk_4b8->mUnk_30->mUnk_24;
                        if (v4 != 0) {
                            if (func_02044ab4(100) < v4) {
                                f = 1;
                            }
                        }
                    } else {
                        f = 1;
                    }
                }
            }
        }
        if (f != 0) {
            func_02040b80(&v2, a);
            v8 = v2.x;
            v5 = v2.y;
            v9 = v2.z;
        } else {
            for (i = 0; i < 8; i++) {
                func_02040720(&v3, a);
                v8 = v3.x;
                v5 = v3.y;
                v9 = v3.z;
                w.x = v8;
                w.y = v5;
                w.z = v9;
                s32 t = func_0204119c(a, &w);
                if (t >= v6 && t <= v7) {
                    if (x->mUnk_623 != 0) {
                        break;
                    }
                    s32 s = func_020414fc(a);
                    q = *x->vfunc_76();
                    s32 c;
                    if (s >= 0) {
                        c = data_020df688[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        c = -data_020df688[(((-s << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    q.x = q.x - c;
                    if (s < 0) {
                        s = -s;
                    }
                    q.z = q.z - data_020df688[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    if (func_02040e78(a, &q) == 0) {
                        break;
                    }
                }
                if (v6 == 0 && v7 == 0) {
                    x->mUnk_654 = 1;
                    break;
                }
                if (i == 7 && x->mUnk_4a0 == 0 && x->mUnk_4a0 == 2) {
                    Vec3 *g = &x->mUnk_5f8;
                    v8 = g->x;
                    v5 = g->y;
                    v9 = g->z;
                    v8 = v8 + (func_02044aa0(v6 >> 3) << 8);
                    v9 = v9 + (func_02044aa0(v6 >> 3) << 8);
                    break;
                }
            }
        }
    }
    x->mUnk_688 = v8;
    x->mUnk_68c = v5;
    x->mUnk_690 = v9;
}

#pragma thumb off
