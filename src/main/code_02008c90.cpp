#include "main/code_02008c90.h"
#include "main/code_0201dba4.h"
#include "itcm/code_01ff8a34.h"
#include "main/code_0201a104.h"
#include "main/code_0201b854.h"
#include "main/code_0200f410.h"
#include "types.h"
#include "main/code_020054e0.h"
#include "main/code_020051a8.h"
#include "main/code_0201c21c.h"
#include "main/code_02017b34.h"
#include "main/code_02007960.h"
#include "main/code_0200783c.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_0205683c.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"
#include "main/code_02047210.h"
#include "main/code_020651f8.h"
#include "main/code_020147d4.h"
#include "main/code_02002398.h"
#include "main/code_0200568c.h"
#include "main/code_02001afc.h"

#pragma thumb off

static inline s32 func_02008c90_inline(u8 t, s32 i, s32 j, s32 k) {
    s32 x;
    if (t == 0) {
        if (j < 0) {
            j = -j;
        }
        if (j < 0xb50 && i > 0xb50) {
            x = -k;
            if (x > 0x3244) {
                x += -0x6488;
            } else if (x < -0x3244) {
                x += 0x6488;
            }
            if (x < 0) {
                x = -x;
            }
            return x < 0x430 ? 1 : 0;
        }
    } else if (t == 2) {
        if (i < 0) {
            i = -i;
        }
        if (i < 0xb50 && j > 0xb50) {
            x = -0x1922 - k;
            if (x > 0x3244) {
                x += -0x6488;
            } else if (x < -0x3244) {
                x += 0x6488;
            }
            if (x < 0) {
                x = -x;
            }
            return x < 0x430 ? 1 : 0;
        }
    } else if (t == 4) {
        if (j < 0) {
            j = -j;
        }
        if (j < 0xb50 && i < -0xb50) {
            x = 0x3244 - k;
            if (x > 0x3244) {
                x += -0x6488;
            } else if (x < -0x3244) {
                x += 0x6488;
            }
            if (x < 0) {
                x = -x;
            }
            return x < 0x430 ? 1 : 0;
        }
    } else if (t == 6) {
        if (i < 0) {
            i = -i;
        }
        if (i < 0xb50 && j < -0xb50) {
            x = 0x1922 - k;
            if (x > 0x3244) {
                x += -0x6488;
            } else if (x < -0x3244) {
                x += 0x6488;
            }
            if (x < 0) {
                x = -x;
            }
            return x < 0x430 ? 1 : 0;
        }
    }
    return 0;
}

static inline void func_02009b68_inline(Unk02017a30 *g, const Vec3 &v) {
    g->mUnk_04.x = v.x;
    g->mUnk_04.y = v.y;
    g->mUnk_04.z = v.z;
}

static inline Vec3 func_02009b68_inline2(const Vec3 &a) {
    Vec3 r;
    r.x = a.x & -0x200;
    r.y = a.y & -0x200;
    r.z = a.z & -0x200;
    return r;
}

static inline void func_02009b68_inline3(Unk02017a30 *g, const Vec3 &v) {
    g->mUnk_10.x = v.x;
    g->mUnk_10.y = v.y;
    g->mUnk_10.z = v.z;
}

static inline Unk02017a30 *func_02009b68_inline4(s32 n) {
    return &data_020f18ac->mUnk_60dc[n];
}

static inline void func_02009b68_inline5(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    func_020b1434(a, &c);
}

static inline void func_02009b68_inline6(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    func_020b141c(a, &c);
}

static inline void func_02009b68_inline7(Unk02003260A *a, const Vec3 &v) {
    func_02009b68_inline3(&data_020f18ac->mUnk_60dc[a->mUnk_558], func_02009b68_inline2(v));
}

static inline Unk02017a30B *func_02009b68_inline8(Unk02017a30 *g, s32 n) {
    return &g->mUnk_24[n];
}

enum Unk02009b68E { Unk02009b68E_0 };

void UnkStruct_02007bc4::func_0200a03c() {
    UpdateBillboardDirection(&mUnk_68c);
    if (mUnk_6b8.mBillboard != 0) {
        UpdateBillboardDirection(&mUnk_6b8);
    }
    if (mUnk_60e != 0) {
        return;
    }
    if (mUnk_48c == 2 && mUnk_5f0 == 1 && ((UnkStruct_020346f0 *) this)->func_020043d8() == 0) {
        return;
    }
    AdvanceBillboardAnimator(&mUnk_68c);
    if (mUnk_6b8.mBillboard != 0) {
        AdvanceBillboardAnimator(&mUnk_6b8);
    }
    mUnk_680 = mUnk_67c;
}

void func_02009b68(Unk02003260A *a) {
    Vec3 v;
    UnkStruct_02007bc4 *b;
    b = (UnkStruct_02007bc4 *) a;
    if (func_02012ac0(b) != 0) {
        return;
    }
    ((Character *) a)->Character::func_020045c0();
    if (a->mUnk_60e != 0) {
        return;
    }
    if (a->mUnk_48c == 1) {
        v = *a->vfunc_130();
        func_02009b68_inline(&data_020f18ac->mUnk_60dc[a->mUnk_558], v);
        s32 c = a->mUnk_5f0;
        if (c != 11 && c != 13 && c != 62) {
            if (c == 41 || c == 43 || c == 45 || c == 47 || c == 46 || c == 37) {
                v.z = v.z - v.y;
                v.y = 0;
                Vec3 p2 = func_0205683c(&a->mUnk_2f8);
                Vec3 p4;
                p4 = func_02056824(&a->mUnk_2f8);
                func_02009b68_inline5(&p4, p2);
                if (v.z < p2.z + 0x800) {
                    v.z = p2.z + 0x800;
                } else if (v.z > p4.z - 0x800) {
                    v.z = p4.z - 0x800;
                }
            } else if ((u32) (c - 34) > 1) {
                v.y = 0;
            } else {
                func_020b144c(&v, &a->mUnk_738);
            }
            s32 d = VEC_Mag(&a->mUnk_744);
            if (d > 0) {
                s32 i = d - 0x200;
                if (i < 0) {
                    i = 0;
                }
                func_020b12fc(&a->mUnk_744, i);
                if (i > 0) {
                    func_020b1434(&v, &a->mUnk_744);
                }
            }
            func_02009b68_inline7(a, v);
        }
        if (a->mUnk_464 != 0) {
            return;
        }
        Vec3 *q = &a->mUnk_390;
        Vec3 p8;
        p8 = *q;
        func_02009b68_inline6(&p8, *a->vfunc_130());
        s32 i = func_020b126c(&p8);
        if (i <= 0) {
            return;
        }
        s32 j = a->mUnk_750;
        switch (j) {
            case 1:
            case 2:
                func_0201a104(data_020f18b0, 0x14000002, (s64) i);
                break;
            case 0: {
                u8 k = a->mUnk_4a8;
                func_0201a104(data_020f18b0, 0x14000000, (s64) i);
                if (k != 0) {
                    func_0201a104(data_020f18b0, 0x14000001, (s64) i);
                }
                break;
            }
        }
    } else if (a->mUnk_48c == 2) {
        if (b->vfunc_18c() == 255 || a->mUnk_464 != 0 || ((UnkStruct_020346f0 *) a)->func_020043d8() != 0) {
            a->mUnk_55e = 120;
            return;
        }
        if (a->mUnk_55e != 0) {
            a->mUnk_55e = a->mUnk_55e - 1;
        }
        if (a->mUnk_55e != 0) {
            return;
        }
        Unk02009b68E n = (Unk02009b68E) a->mUnk_5f0;
        if (data_020dcd54[n].mUnk_04[14] == 0) {
            return;
        }
        UnkStruct_02007bc4 *g = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_558]);
        if (g == 0) {
            return;
        }
        if (func_02013f80(g) == 0) {
            return;
        }
        s32 n1 = b->vfunc_18c();
        func_02017ce8(&func_02009b68_inline4(a->mUnk_558)->mUnk_24[n1]);
        s32 n2 = b->vfunc_18c();
        func_02017c34(func_02009b68_inline8(func_02009b68_inline4(a->mUnk_558), n2), g->vfunc_130());
        a->mUnk_55e = 120;
    }
}

s32 func_02009ad8(Unk02003260A *a) {
    s32 b;
    s32 c;
    u16 d;
    b = a->mUnk_41f;
    if (a->mUnk_615 != 0) {
        c = 1;
        d = a->mUnk_618;
        if (d < 30) {
            if ((a->mUnk_608 & 1) == 0) {
                c = 0;
            }
        } else if (d < 60) {
            if ((a->mUnk_608 & 3) == 0) {
                c = 0;
            }
        }
        if (c != 0) {
            b = (((b * 10) << 12) / 30) >> 12;
        }
    }
    if (b < 0) {
        b = 0;
    } else if (b > 30) {
        b = 30;
    }
    return b;
}

s32 ModeBase::func_v94(s32 a) {
    return 0;
}

s32 ModeMgr::func_v94(s32 a) {
    if (mUnk_00064 == 0) {
        return 0;
    }
    return mUnk_00064->func_v94(a);
}

s32 func_02009620(UnkStruct_02007bc4 *a, Vec3 b, Vec3 c, Vec3 *d) {
    Vec3 e = b;
    Vec3 f;
    Vec3 l;
    Vec3 m;
    Vec3 o;
    s32 r;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    f = c;
    r = f.y;
    g = 0;
    if (SetProbeCurrentMap(&a->mUnk_2fc) != 0) {
        h = g;
        while (func_01ffc51c(&a->mUnk_2fc, &e, &f) != 0) {
            g = 1;
            if (h > 20) {
                Vec3 p1;
                p1 = b;
                func_020b144c(&f, &p1);
                break;
            }
            Vec3 p2 = a->mUnk_2fc.mHitPos;
            e = p2;
            Unk01ffc46cA p3 = func_01ffc46c(&a->mUnk_2fc);
            l = p3;
            Vec3 p4 = a->mUnk_2fc.mReflectPos;
            m = p4;
            Vec3 p5;
            p5 = e;
            func_020b141c(&m, &p5);
            i = VEC_Mag(&m);
            if (i == 0) {
                Vec3 p6;
                p6 = e;
                func_020b144c(&f, &p6);
                break;
            }
            m.y = 0;
            m.x = 0;
            m.z = 0x1000;
            Vec3 p7;
            p7 = l;
            VEC_CrossProduct(&p7, &m, &p7);
            o = p7;
            j = VEC_Mag(&o);
            func_020b13b4(&m, -0x1000);
            if (l.z <= -0xf9c) {
                j = func_02010c5c(a, &e, &m);
                if (j == 0) {
                    Vec3 p8;
                    p8 = e;
                    func_020b144c(&f, &p8);
                } else {
                    Vec3 p9;
                    p9 = e;
                    func_020b144c(&f, &p9);
                    f.x = e.x + (s32) (((s64) j * i + 0x800) >> 12);
                }
            } else {
                if (j == 0) {
                    if (FindSidestepDirection(&a->mUnk_2fc, &e, &m, &m) != 0) {
                        Vec3 p10;
                        Vec3 p11;
                        Vec3 p12;
                        Vec3 p13;
                        p13 = m;
                        p12 = *func_020b13b4(&p13, i);
                        p11 = e;
                        p10 = *func_020b1434(&p11, &p12);
                        func_020b144c(&f, &p10);
                    } else {
                        Vec3 p14;
                        p14 = e;
                        func_020b144c(&f, &p14);
                        break;
                    }
                } else {
                    Vec3 p15;
                    Vec3 p16;
                    Vec3 p17;
                    Vec3 p18;
                    Vec3 p19;
                    Vec3 p20;
                    func_020b132c(&o);
                    p16 = o;
                    VEC_CrossProduct(&p16, &l, &p16);
                    p15 = p16;
                    func_020b144c(&m, &p15);
                    func_020b132c(&m);
                    p20 = m;
                    p19 = *func_020b13b4(&p20, i);
                    p18 = e;
                    p17 = *func_020b1434(&p18, &p19);
                    func_020b144c(&f, &p17);
                }
            }
            h++;
        }
        NopMapCollProbe(&a->mUnk_2fc);
    }
    f.y = r;
    *d = f;
    return g;
}

void func_02009568(UnkStruct_02007bc4 *a, Vec3 *b) {
    s32 i;
    u8 c;
    if (a->mUnk_48c != 1) {
        return;
    }
    c = *(u8 *) &a->mUnk_55a;
    if (c != 0 && b->x == ((Unk02009520 *) ((u8 *) a + 0x55c))[c - 1].mUnk_00 &&
        b->z == ((Unk02009520 *) ((u8 *) a + 0x55c))[c - 1].mUnk_04) {
        return;
    }
    if (c < 3) {
        ((Unk02009520 *) ((u8 *) a + 0x55c))[c].mUnk_00 = b->x;
        ((Unk02009520 *) ((u8 *) a + 0x55c))[*(u8 *) &a->mUnk_55a].mUnk_04 = b->z;
        *(u8 *) &a->mUnk_55a = *(u8 *) &a->mUnk_55a + 1;
        return;
    }
    for (i = 0; i < 2; i++) {
        ((Unk02009520 *) ((u8 *) a + 0x55c))[i].mUnk_00 = ((Unk02009520 *) ((u8 *) a + 0x55c))[i + 1].mUnk_00;
        ((Unk02009520 *) ((u8 *) a + 0x55c))[i].mUnk_04 = ((Unk02009520 *) ((u8 *) a + 0x55c))[i + 1].mUnk_04;
    }
    ((Unk02009520 *) ((u8 *) a + 0x55c))[2].mUnk_00 = b->x;
    ((Unk02009520 *) ((u8 *) a + 0x55c))[2].mUnk_04 = b->z;
}

s32 func_02009520(UnkStruct_02007bc4 *a, Vec3 *b) {
    if (*(u8 *) &a->mUnk_55a == 0) {
        return 0;
    }
    *(u8 *) &a->mUnk_55a = *(u8 *) &a->mUnk_55a - 1;
    b->x = ((Unk02009520 *) ((u8 *) a + 0x55c))[*(u8 *) &a->mUnk_55a].mUnk_00;
    b->z = ((Unk02009520 *) ((u8 *) a + 0x55c))[*(u8 *) &a->mUnk_55a].mUnk_04;
    b->y = 0;
    return 1;
}

s32 func_020094ec(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c) {
    if (a->mUnk_48c == 1) {
        if (PushOutOfCharacters((CollCommon *) &a->mUnk_2b8, b, c) != 0) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_02007bc4::func_020090d8() {
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    Vec3 *p;
    if (mUnk_48c == 2) {
        func_0200cd7c(this);
    }
    mUnk_612 = 0;
    if (func_02012ac0(this) != 0) {
        return;
    }
    if (mUnk_60e != 0) {
        return;
    }
    p = vfunc_130();
    mUnk_390.x = p->x;
    mUnk_390.y = p->y;
    mUnk_390.z = p->z;
    Vec3 b = *vfunc_130();
    Vec3 c = func_01ff91f0(this);
    Vec3 d = c;
    Vec3 e;
    Vec3 f;
    Vec3 g;
    mUnk_613 = func_020094ec(this, &c, &d);
    h = 0;
    if (mUnk_48c == 2) {
        k = 1;
        l = 0;
        m = 0;
        n = 0;
        o = vfunc_18c() != 255 ? 1 : 0;
        if (o == 0) {
            if (b.x == d.x) {
                n = 1;
            }
        }
        if (n != 0) {
            if (b.z == d.z) {
                m = 1;
            }
        }
        if (m != 0) {
            if (b.y == d.y) {
                l = 1;
            }
        }
        if (l == 0) {
            n = 0;
            o = vfunc_18c() != 255 ? 1 : 0;
            if (o != 0) {
                if (mUnk_564 != 0) {
                    n = 1;
                }
            }
            if (n == 0) {
                k = 0;
            }
        }
        if (k != 0) {
            h = 1;
        }
    }
    if (h != 0) {
        MoveWithoutCollision(&mUnk_2fc, &b, &d, &e);
    } else {
        i = mUnk_5f0;
        if (i == 1 || i == 3 || i == 4 || i == 5 || i == 6 || i == 7 || i == 8 || i == 0x34 || i == 0x35 || i == 0x36 ||
            i == 0x37 || (u32) (i - 19) <= 2) {
            j = GetProbeCollisionBitsAt(&mUnk_2fc, &b, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
            j = (j & MAP_ATTR_FLOW) != 0 ? j : 0;
            if ((j & MAP_ATTR_FLOW) != 0) {
                mUnk_612 = func_01ffbab0(&mUnk_2fc, &b, &d, &e);
            } else {
                mUnk_612 = func_01ffbe68(&mUnk_2fc, &b, &d, &e);
            }
        } else if (i == 46 || i == 23 || (u32) (i - 48) <= 2) {
            mUnk_612 = MoveAndStopAtHit(&mUnk_2fc, &b, &d, &e);
        } else if (i == 63) {
            mUnk_612 = func_02009620(this, b, d, &e);
        } else {
            MoveWithoutCollision(&mUnk_2fc, &b, &d, &e);
        }
    }
    h = func_020094ec(this, &b, &f);
    if (mUnk_612 != 0 && (mUnk_613 != 0 || h != 0)) {
        if (b.x == c.x && b.z == c.z && func_02009520(this, &g) != 0) {
            e.x = g.x;
            e.y = d.y;
            e.z = g.z;
        } else {
            e.x = b.x;
            e.y = d.y;
            e.z = b.z;
        }
    } else if (h == 0) {
        func_02009568(this, &e);
    }
    enum Unk020090d8A { Unk020090d8A_0 };
    Unk020090d8A q = (Unk020090d8A) mUnk_5f0;
    if (data_020dcd54[q].mUnk_04[2] != 0) {
        if (func_02008c90(this, &b, &e) == 0) {
            e.x = b.x;
            e.y = d.y;
            e.z = b.z;
        }
    }
    mUnk_384 = e.x;
    mUnk_388 = e.y;
    mUnk_38c = e.z;
}

s32 ModeBase::func_v13(s32 a, s32 b, s32 c) {
    return 0;
}

s32 ModeMgr::func_v13(s32 a, s32 b, s32 c) {
    if (mUnk_00064 == 0) {
        return 0;
    }
    return mUnk_00064->func_v13(a, b, c);
}

s32 func_02008c90(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c) {
    s32 i;
    s32 j;
    Unk02040018E *d;
    u8 e;
    u8 f;
    u8 g;
    s32 h;
    Unk020519ccM *m;
    s32 k;
    s32 l;
    d = a->mUnk_2f8;
    if (a->mUnk_48c != 1) {
        return 1;
    }
    if (a->mUnk_464 != 0) {
        return 1;
    }
    e = data_020dcd54[a->mUnk_5f0].mUnk_04[4];
    f = data_020dcd54[a->mUnk_5f0].mUnk_04[5];
    g = data_020dcd54[a->mUnk_5f0].mUnk_04[3];
    if (func_0201bd74(data_020f18b8, a->mUnk_558, d, b, c, g) != 0) {
        return 0;
    }
    if (d != 0) {
        if (IsProbeCellOverridden(&a->mUnk_2fc, b) == 0) {
            h = GetMapCollEntryIndexAt(b);
            if (h != 0) {
                m = ((MapData *) ((u8 *) d + 4))->GetMapCollEntry(h);
                if (m->mUnk_08 != 0x69 && m->mUnk_0b != 0x69) {
                    i = func_020051fc(a);
                    j = func_02005208(a);
                    k = a->vfunc_138();
                    l = func_02008c90_inline(m->mUnk_09, i, j, k);
                    if (l != 0) {
                        if (e == 0) {
                            return 0;
                        }
                        return data_020f18c8->vfunc_13(a->mUnk_558, d->mUnk_08, h);
                    }
                }
            }
        }
        if (IsProbeCellOverridden(&a->mUnk_2fc, c) == 0) {
            h = GetMapCollEntryIndexAt(c);
            if (h != 0) {
                m = ((MapData *) ((u8 *) d + 4))->GetMapCollEntry(h);
                if (m->mUnk_08 == 0x69 || m->mUnk_0b == 0x69) {
                    if (func_0201c21c(data_020f18b8, 0x100000) > 0) {
                        if (e != 0) {
                            data_020f18c8->vfunc_13(a->mUnk_558, d->mUnk_08, h);
                        }
                        return 0;
                    }
                } else if (m->mUnk_09 == 8) {
                    if (e != 0 || (f != 0 && m->mUnk_08 == 100)) {
                        return data_020f18c8->vfunc_13(a->mUnk_558, d->mUnk_08, h) != 0 ? 1 : 0;
                    }
                    return 0;
                }
            }
        }
    }
    return 1;
}
