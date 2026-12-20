#include "main/code_0205bd74.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_0201c21c.h"
#include "main/code_0202d20c.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02050000.h"
#include "main/code_02053e88.h"
#include "main/code_0205f738.h"
#include "main/code_02015cb4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095a88.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "main/code_02058918.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_0205e7d4.h"
#include "main/code_020701e4.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void UnkStruct_0205d34c::func_0205d254(s32 a) {
    s32 n = 0;
    Unk02003260A *z = 0;
    s32 i;
    if (mUnk_8c[a].mUnk_00 == 1) {
        n = 2;
    } else if (mUnk_8c[a].mUnk_00 == 2) {
        n = 3;
    } else if (mUnk_8c[a].mUnk_00 == 3) {
        n = 4;
    } else if (mUnk_8c[a].mUnk_00 == 4) {
        n = 5;
    }
    if (n != 0) {
        for (i = 0; i < mUnk_80; i++) {
            if (a == mUnk_84[i].mUnk_02) {
                if (func_02007818(&mUnk_88[i]) != 0) {
                    Unk02003260G *g = &mUnk_88[i];
                    Unk02003260A *o = func_02007818(g) != 0 ? g->mUnk_00 : z;
                    func_020914f8((Unk02092d04 *) o, 1, n);
                }
            }
        }
    }
}

// non-matching: size: the 8-byte pairs at +0x8c/+0x90 are reached as base+0x8c plus index*8 where index*8 is added
// to this and the offsets 0x8c and 0x90 are applied at each access (each access re-adds); 0x1c bytes smaller
void UnkStruct_0205d34c::func_v4() {
    s32 i;
    UnkStruct_0205dbd4::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        for (i = 0; i < 9; i++) {
            Unk0205dbd4B *p = &mUnk_8c[i];
            if (p->mUnk_04 > 0) {
                p->mUnk_04--;
            } else {
                s32 t = p->mUnk_00 + 1;
                if (t == 5) {
                    t = 1;
                }
                p->mUnk_00 = t;
                if (p->mUnk_00 == 1) {
                    p->mUnk_04 = data_020ddb98[i].mUnk_02;
                } else if (p->mUnk_00 == 2) {
                    p->mUnk_04 = data_020ddb98[i].mUnk_04;
                } else if (p->mUnk_00 == 3) {
                    p->mUnk_04 = data_020ddb98[i].mUnk_06;
                } else if (p->mUnk_00 == 4) {
                    p->mUnk_04 = data_020ddb98[i].mUnk_08;
                }
                func_0205d254(i);
            }
        }
    }
}

void UnkStruct_0205d34c::func_v5() {}

s32 func_0205d0d4(Vec3 *a, Unk0205d0d4A *b, s32 c, Vec3 *d) {
    s32 r = 0;
    s32 i;
    d->z = 0;
    d->y = d->z;
    d->x = d->y;
    for (i = 0; i < c; i++) {
        Unk0205d0d4A *e = &b[i];
        s32 x0 = e->mUnk_00;
        s32 x4 = e->mUnk_04;
        Vec3 w;
        Vec3 p;
        s32 m;
        w.x = e->mUnk_08;
        w.y = e->mUnk_0c;
        w.z = e->mUnk_10;
        p.x = a->x;
        p.y = a->y;
        p.z = a->z;
        func_020b141c(&w, &p);
        m = VEC_Mag(&w);
        if (m < x0) {
            if (m < x4) {
                r = 0x1000;
            } else {
                r = 0x1000 - func_020c1734(m - x4, x0 - x4);
                if (r > 0x1000) {
                    r = 0x1000;
                } else if (r < 0) {
                    r = 0;
                }
            }
            if (m > 0) {
                s32 q = func_020c1734(m, x0);
                if (q > 0x1000) {
                    q = 0x1000;
                }
                func_020b12fc(&w, q * 24);
                d->x = w.x;
                d->y = w.y;
                d->z = w.z;
            }
            break;
        }
    }
    return r;
}

// non-matching: size, frame: sub sp is #44 against #52; the first count loop keeps its index in r1 where it is in r0
// and stores the 0 for the count from r0; the read of the 3-word value at +0x19ec is at sp+16 and the z word is loaded
// into r0 once before the fill loop; 0x14 bytes larger
UnkStruct_0205ceb0::UnkStruct_0205ceb0(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    Unk0205ceb0A *t = 0;
    s32 k = mUnk_08->mUnk_08;
    s32 i;
    s32 j;
    s32 h;
    Vec3 v;
    if (k == 29) {
        t = data_020ddb38;
    } else if (k == 74) {
        t = data_020ddb30;
    } else if (k == 0x106) {
        t = data_020ddb28;
    }
    i = 0;
    mUnk_84 = 0;
    for (; t[i].mUnk_00 != 0 || t[i].mUnk_02 != 0; i++) {
        mUnk_84++;
    }
    v = mUnk_08->mUnk_19ec;
    mUnk_80 = (Unk0205d0d4A *) func_020b20e8(mUnk_84 * 20);
    for (i = 0; i < mUnk_84; i++) {
        mUnk_80[i].mUnk_08 = v.x + (t[i].mUnk_00 << 9);
        mUnk_80[i].mUnk_0c = 0;
        mUnk_80[i].mUnk_10 = v.z + (t[i].mUnk_02 << 9);
        mUnk_80[i].mUnk_00 = 0x18000;
        mUnk_80[i].mUnk_04 = 0x5000;
    }
    for (i = 0; i < mUnk_84 - 1; i++) {
        for (j = i + 1; j < mUnk_84; j++) {
            Vec3 p;
            Vec3 q;
            s32 m;
            p.x = mUnk_80[i].mUnk_08;
            p.y = mUnk_80[i].mUnk_0c;
            p.z = mUnk_80[i].mUnk_10;
            q.x = mUnk_80[j].mUnk_08;
            q.y = mUnk_80[j].mUnk_0c;
            q.z = mUnk_80[j].mUnk_10;
            func_020b141c(&p, &q);
            m = VEC_Mag(&p) - 0x1000;
            if (m < mUnk_80[i].mUnk_00 + mUnk_80[j].mUnk_00) {
                h = m / 2;
                if (mUnk_80[i].mUnk_00 > h) {
                    mUnk_80[i].mUnk_00 = h;
                }
                if (mUnk_80[j].mUnk_00 > h) {
                    mUnk_80[j].mUnk_00 = h;
                }
            }
        }
    }
    for (i = 0; i < mUnk_84; i++) {
        h = mUnk_80[i].mUnk_00 / 2;
        if (mUnk_80[i].mUnk_04 > h) {
            mUnk_80[i].mUnk_04 = h;
        }
    }
}

UnkStruct_0205ceb0::~UnkStruct_0205ceb0() {
    func_020b20b0(mUnk_80);
}

void UnkStruct_0205ceb0::func_v4() {
    UnkStruct_0205dbd4::func_v4();
}

void UnkStruct_0205ceb0::func_v5() {
    if (mUnk_06 == 0) {
        void *g = data_020f44bc->mUnk_6f18;
        Unk0205f738 *p = &mUnk_08->mUnk_374;
        if (g != 0 && p != 0) {
            Vec3 b = func_02053e88(g);
            Vec3 o;
            s32 r = func_0205d0d4(&b, mUnk_80, mUnk_84, &o);
            func_0205f804(p, r);
            func_0205f7fc(p, o.x >> 12, -(o.z >> 12));
        }
    }
}

UnkStruct_0205cdb0::UnkStruct_0205cdb0(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    if (func_0201c21c(data_020f18b8, 0x100064) > 0) {
        func_0205f7e0(&mUnk_08->mUnk_374, 1);
        mUnk_80 = 2;
    } else {
        func_0205f7e0(&mUnk_08->mUnk_374, 0);
        mUnk_80 = 0;
    }
}

UnkStruct_0205cdb0::~UnkStruct_0205cdb0() {}

void UnkStruct_0205cdb0::func_v29(s32 a) {
    if (mUnk_80 == 0) {
        if (a == 0) {
            mUnk_80 = 2;
        } else {
            mUnk_80 = 1;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0205f7e0(&mUnk_08->mUnk_374, 1);
        func_0201c324(data_020f18b8, 0x100064, 1);
    }
}

void UnkStruct_0205cdb0::func_v30(s32 a) {
    if (mUnk_80 == 2) {
        if (a == 0) {
            mUnk_80 = 0;
            func_0205f7e0(&mUnk_08->mUnk_374, 0);
        } else {
            mUnk_80 = 3;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0201c324(data_020f18b8, 0x100064, 0);
    }
}

void UnkStruct_0205cdb0::func_v4() {
    UnkStruct_0205dbd4::func_v4();
    switch (mUnk_80) {
        case 3:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                func_0205f7e0(&mUnk_08->mUnk_374, 0);
                mUnk_80 = 0;
            }
            break;
        case 1:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                mUnk_80 = 2;
            }
            break;
    }
}

void UnkStruct_0205cdb0::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        s32 r;
        func_02053e88(data_020f44bc->mUnk_6f18);
        if (mUnk_80 == 0) {
            r = 0;
        } else if (mUnk_80 == 3) {
            r = 0x1000 - ((s32) mUnk_84 << 12) / mUnk_86;
        } else if (mUnk_80 == 1) {
            r = ((s32) mUnk_84 << 12) / mUnk_86;
        } else {
            r = 0x1000;
        }
        func_0205f7d8(&mUnk_08->mUnk_374, (s32) (((s64) r * 0x1000 + 0x800) >> 12));
    }
}

UnkStruct_0205cb68::UnkStruct_0205cb68(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    if (func_0201c21c(data_020f18b8, 0x100073) > 0) {
        func_0205f7bc(&mUnk_08->mUnk_374, 1);
        mUnk_80 = 2;
    } else {
        func_0205f7bc(&mUnk_08->mUnk_374, 0);
        mUnk_80 = 0;
    }
}

UnkStruct_0205cb68::~UnkStruct_0205cb68() {}

void UnkStruct_0205cb68::func_v31(s32 a) {
    if (mUnk_80 == 0) {
        if (a == 0) {
            mUnk_80 = 2;
        } else {
            mUnk_80 = 1;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0205f7bc(&mUnk_08->mUnk_374, 1);
        func_0201c324(data_020f18b8, 0x100073, 1);
    }
}

void UnkStruct_0205cb68::func_v32(s32 a) {
    if (mUnk_80 == 2) {
        if (a == 0) {
            mUnk_80 = 0;
            func_0205f7bc(&mUnk_08->mUnk_374, 0);
        } else {
            mUnk_80 = 3;
            mUnk_86 = a;
            mUnk_84 = 0;
        }
        func_0201c324(data_020f18b8, 0x100073, 0);
    }
}

void UnkStruct_0205cb68::func_v4() {
    UnkStruct_0205dbd4::func_v4();
    switch (mUnk_80) {
        case 3:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                func_0205f7bc(&mUnk_08->mUnk_374, 0);
                mUnk_80 = 0;
            }
            break;
        case 1:
            if (mUnk_84 < mUnk_86) {
                mUnk_84++;
            } else {
                mUnk_80 = 2;
            }
            break;
    }
}

void UnkStruct_0205cb68::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        s32 r;
        func_02053e88(data_020f44bc->mUnk_6f18);
        if (mUnk_80 == 0) {
            r = 0;
        } else if (mUnk_80 == 3) {
            r = 0x1000 - ((s32) mUnk_84 << 12) / mUnk_86;
        } else if (mUnk_80 == 1) {
            r = ((s32) mUnk_84 << 12) / mUnk_86;
        } else {
            r = 0x1000;
        }
        func_0205f7b0(&mUnk_08->mUnk_374, (s32) (((s64) r * 0x1000 + 0x800) >> 12));
    }
}

UnkStruct_0205b6a0::UnkStruct_0205b6a0(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    s32 i;
    mUnk_80 = -1;
    if (func_0201c21c(data_020f18b8, 0x1000f) == 2) {
        mUnk_84 = 1;
    } else {
        mUnk_84 = 0;
    }
    for (i = 0; i < 4; i++) {
        Unk0205b6a0A *t = &data_020ddb5c[i];
        if (t->mUnk_00 != 0) {
            mUnk_88[i].mUnk_04 = t->mUnk_04;
            if (mUnk_84 == 0 && t->mUnk_02 != 0) {
                mUnk_88[i].mUnk_00 = 2;
            } else {
                mUnk_88[i].mUnk_00 = 0;
            }
            func_0205c70c(i, mUnk_88[i].mUnk_00);
        }
    }
}

void UnkStruct_0205b6a0::func_v2(Unk0205dbd4A *a) {
    s32 i;
    UnkStruct_0205dbd4::func_v2(a);
    a->mUnk_50 = mUnk_80;
    a->mUnk_52 = mUnk_84;
    for (i = 0; i < 4; i++) {
        a->mUnk_54[i].mUnk_00 = mUnk_88[i].mUnk_00;
        a->mUnk_54[i].mUnk_04 = mUnk_88[i].mUnk_04;
    }
}

void UnkStruct_0205b6a0::func_v3(Unk0205dbd4A *a) {
    s32 i;
    UnkStruct_0205dbd4::func_v3(a);
    mUnk_80 = a->mUnk_50;
    mUnk_84 = a->mUnk_52;
    for (i = 0; i < 4; i++) {
        mUnk_88[i].mUnk_00 = a->mUnk_54[i].mUnk_00;
        mUnk_88[i].mUnk_04 = a->mUnk_54[i].mUnk_04;
        func_0205c70c(i, mUnk_88[i].mUnk_00);
    }
}

UnkStruct_020346f0 *UnkStruct_0205b6a0::func_0205c7c8(UnkStruct_020346f0 *a, s32 b) {
    Unk02059db8E *k = mUnk_08->mUnk_19e4;
    u16 v1 = a->mUnk_478;
    Unk02040018R s;
    Vec3 *p;
    UnkStruct_020346f0 *t;
    s32 *q;
    s.mUnk_00 = b;
    p = a->vfunc_76();
    s.mUnk_04 = p->x;
    s.mUnk_08 = p->y;
    s.mUnk_0c = p->z;
    s.mUnk_10 = mUnk_08->mUnk_08;
    s.mUnk_12 = func_02058cf0(k, (Unk02003260A *) a);
    q = (s32 *) func_02095a88((Unk02095a88 *) data_020f4738, s.mUnk_10, s.mUnk_12);
    if (q != 0 && b != *q) {
        *q = b;
    }
    if (a != 0) {
        a->vfunc_1();
    }
    t = (UnkStruct_020346f0 *) func_020038b0(data_020f1884);
    if (t != 0) {
        t = (UnkStruct_020346f0 *) func_02094888((Unk02003260A *) t, &s, mUnk_08);
    }
    t->mUnk_478 = v1;
    func_02058c0c(k, (Unk02003260A *) t, s.mUnk_12);
    return t;
}

// non-matching: regs: the load of mUnk_80 at +0x1c is in r2 and the mvns result in r1 where they are in r1 and r2 (the
// cmp operands swapped); 2 words differ
void UnkStruct_0205b6a0::func_0205c70c(s32 a, s32 b) {
    u16 v1;
    s32 t;
    s32 u;
    UnkStruct_020346f0 **v2;
    UnkStruct_020346f0 *v3;
    Unk02059db8E *k;
    UnkStruct_020346f0 *r6;
    UnkStruct_020346f0 *r4;
    k = mUnk_08->mUnk_19e4;
    v2 = &mUnk_08->mUnk_19a0;
    r6 = 0;
    if (mUnk_80 != -1) {
        r6 = (UnkStruct_020346f0 *) func_02058c70(k, mUnk_80);
    }
    v1 = data_020ddb5c[a].mUnk_00;
    r4 = *v2;
    while (r4 != 0) {
        v3 = r4->mUnk_488;
        if (v1 == r4->mUnk_478) {
            if (b == 2 || r4 == r6) {
                t = 80;
                u = 0;
            } else if (b == 0) {
                t = 79;
                u = 0;
            } else if (b == 1) {
                t = 79;
                u = 6;
            }
            if (t != r4->vfunc_4()) {
                r4 = func_0205c7c8(r4, t);
            }
            if (u != 0) {
                func_020914e4((Unk02092d04 *) r4, u);
            }
        }
        r4 = v3;
    }
}

s32 Unk02092d04::vfunc_4() {
    return mUnk_48c;
}

// non-matching: size, frame: the 8-byte pairs at +0x88/+0x8c are reached as base+0x88 plus index*8 in places where
// index*8 is added to this and then the offset; the constant 0 is kept in slots sp+28 and sp+32 where it is
// re-loaded from sp+4; locals sit at sp+0..sp+8 where they sit at sp+12..sp+28; 8 bytes larger
void UnkStruct_0205b6a0::func_v4() {
    UnkStruct_020346f0 *r6;
    Unk02059db8E *k;
    UnkStruct_0205dbd4::func_v4();
    r6 = 0;
    k = mUnk_08->mUnk_19e4;
    if (mUnk_80 != -1) {
        r6 = (UnkStruct_020346f0 *) func_02058c70(k, mUnk_80);
    }
    if (r6 != 0) {
        if (func_0201c21c(data_020f18b8, 0x1000f) == 0) {
            if (r6->vfunc_4() == 80) {
                r6 = func_0205c7c8(r6, 79);
            }
        }
    }
    if (mUnk_05 == 0 && mUnk_04 == 0 && mUnk_84 == 0) {
        s32 i;
        s32 z = 0;
        for (i = 0; i < 4; i++) {
            if (mUnk_88[i].mUnk_04 > 0) {
                mUnk_88[i].mUnk_04--;
            } else {
                if (mUnk_88[i].mUnk_00 == 0) {
                    Unk0205b6a0A *t = &data_020ddb5c[i];
                    u16 w = t->mUnk_0a;
                    if (w != 0) {
                        mUnk_88[i].mUnk_00 = 1;
                        mUnk_88[i].mUnk_04 = w;
                    } else {
                        mUnk_88[i].mUnk_00 = 2;
                        mUnk_88[i].mUnk_04 = t->mUnk_06;
                    }
                } else if (mUnk_88[i].mUnk_00 == 1) {
                    mUnk_88[i].mUnk_00 = 2;
                    mUnk_88[i].mUnk_04 = data_020ddb5c[i].mUnk_06;
                } else if (mUnk_88[i].mUnk_00 == 2) {
                    mUnk_88[i].mUnk_00 = z;
                    mUnk_88[i].mUnk_04 = data_020ddb5c[i].mUnk_08;
                }
                func_0205c70c(i, mUnk_88[i].mUnk_00);
            }
        }
        if (func_0201c21c(data_020f18b8, 0x1000f) == 0) {
            s32 f0 = 0;
            s32 f1 = 0;
            Vec3 v = data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4].mUnk_04;
            UnkStruct_020346f0 **lp = &mUnk_08->mUnk_19a0;
            s32 c = v.z;
            s32 j;
            for (j = f0; j < 4; j++) {
                if (mUnk_88[j].mUnk_00 == 2) {
                    u16 id = data_020ddb5c[j].mUnk_00;
                    UnkStruct_020346f0 *r5 = *lp;
                    while (r5 != 0) {
                        if (id == r5->mUnk_478 && r5->vfunc_4() == 80) {
                            Vec3 *p = r5->vfunc_76();
                            s32 dx = v.x - p->x;
                            s32 d = c - p->z;
                            s32 ok;
                            if (dx < 0) {
                                dx = -dx;
                            }
                            if (dx < 0x2000) {
                                if (d < 0) {
                                    d = -d;
                                }
                                ok = d < 0x2000 ? 1 : f0;
                            } else {
                                ok = f0;
                            }
                            if (ok != 0) {
                                f0 = 1;
                                if (r6 == r5) {
                                    f1 = 1;
                                    break;
                                }
                                mUnk_80 = func_02058cf0(k, (Unk02003260A *) r5);
                                break;
                            }
                        }
                        if (r6 == r5) {
                            Vec3 *p = r5->vfunc_76();
                            s32 dx = v.x - p->x;
                            s32 d = c - p->z;
                            s32 ok;
                            if (dx < 0) {
                                dx = -dx;
                            }
                            if (dx < 0x2000) {
                                if (d < 0) {
                                    d = -d;
                                }
                                ok = d < 0x2000 ? 1 : 0;
                            } else {
                                ok = 0;
                            }
                            if (ok == 0) {
                                mUnk_80 = -1;
                            }
                        }
                        r5 = r5->mUnk_488;
                    }
                    if (f0 != 0) {
                        break;
                    }
                }
            }
            if (f0 != 0 && f1 == 0) {
                func_0201c324(data_020f18b8, 0x1000f, 1);
            }
        }
    }
}

s32 UnkStruct_0205c1fc::func_0205c3f4(Vec3 *a) {
    s32 v1 = 0x7fffffff;
    s32 v2 = -1;
    s32 z = 0;
    s32 i;
    for (i = 0; i < mUnk_84; i++) {
        Vec3 d;
        s32 m;
        func_020b1468(&d, mUnk_80[i].mUnk_00 - a->x, z, mUnk_80[i].mUnk_04 - a->z);
        m = func_020b126c(&d);
        if (m < v1 && m < data_020ddb4c[mUnk_80[i].mUnk_08].mUnk_04) {
            v1 = m;
            v2 = i;
        }
    }
    return v2;
}

Vec3 UnkStruct_0205c1fc::func_v22(Vec3 *a) {
    s32 i = func_0205c3f4(a);
    Vec3 r;
    if (i == -1) {
        return *a;
    }
    func_020b1468(&r, mUnk_80[i].mUnk_00, 0, mUnk_80[i].mUnk_04);
    return r;
}

// non-matching: size, frame: both loops over data_020ddb4c (bound 1, unsigned) are not kept as loops; the byte read
// from data_020f18b8 stays in r4 where it is spilled to sp+20; sub sp is #12 against #52; 0x4c bytes smaller
UnkStruct_0205c1fc::UnkStruct_0205c1fc(Unk02040018E *a) {
    s32 f = data_020f18b8->mUnk_0c[0];
    s32 n = 0;
    u32 i;
    u32 j;
    s32 k;
    for (i = 0; i < 1; i++) {
        Unk0205c1fcB *e = &data_020ddb4c[i];
        if (e->mUnk_0c == 0 || f == 0) {
            if (e->mUnk_00 != 0 || e->mUnk_02 != 0) {
                n++;
            }
        }
    }
    mUnk_84 = n;
    if (mUnk_84 > 0) {
        mUnk_80 = (Unk0205c1fcA *) func_020b20e8(mUnk_84 * 12);
        k = 0;
        for (j = 0; j < 1; j++) {
            Unk0205c1fcB *e = &data_020ddb4c[j];
            if (e->mUnk_0c == 0 || f == 0) {
                s32 x = e->mUnk_00;
                if (x != 0 || e->mUnk_02 != 0) {
                    Vec3 v = a->mUnk_19ec;
                    Vec3 w;
                    mUnk_80[k].mUnk_00 = (x << 9) + v.x;
                    w = a->mUnk_19ec;
                    mUnk_80[k].mUnk_04 = (e->mUnk_02 << 9) + w.z;
                    mUnk_80[k].mUnk_08 = j;
                    k++;
                }
            }
        }
    } else {
        mUnk_80 = 0;
    }
    if (f != 0 && a->mUnk_1a2b != 0) {
        mUnk_88 = func_020b2bd4(&data_020f44bc->mUnk_04, 3);
    } else {
        mUnk_88 = 1;
    }
    func_0205f7e0(&mUnk_08->mUnk_374, 1);
}

UnkStruct_0205c1fc::~UnkStruct_0205c1fc() {
    if (mUnk_80 != 0) {
        func_020b20b0(mUnk_80);
    }
}

// non-matching: size: movs r4, #0 comes before the two loads from data_020f18ac where it follows them; the add of #4
// for the argument at +0x34 is folded into the base add; movs r0, #104 and its store come before the load at +8 of
// mUnk_08; 4 bytes smaller
void UnkStruct_0205c1fc::func_v4() {
    s32 i;
    u16 n;
    UnkStruct_0205dbd4::func_v4();
    if (mUnk_05 == 0 && mUnk_04 == 0) {
        n = data_020f18ac->mUnk_56e2;
        for (i = 0; i < n; i++) {
            s32 k = func_0205c3f4(&(data_020f18ac->mUnk_60dc + i)->mUnk_04);
            if (k != -1) {
                s32 t = mUnk_08->mUnk_08;
                data_020f18c8->vfunc_14(i, t, data_020ddb54[mUnk_80[k].mUnk_08].mUnk_00, 0x68);
                break;
            }
        }
    }
}

// non-matching: size, frame: push has r6 where only r4, r5 are pushed; sub sp is #72 against #76; the 12-byte value
// returned by the call at +0x12 is at sp+60 where it is at sp+0; 4 bytes larger
void UnkStruct_0205c1fc::func_v5() {
    if (data_020f44bc->mUnk_6f18 != 0) {
        Vec3 a = func_02053e88(data_020f44bc->mUnk_6f18);
        Vec3 u = a;
        Vec3 b = data_020ddb40;
        Vec3 c = mUnk_08->mUnk_19ec;
        Vec3 w = c;
        Vec3 z;
        s32 m;
        s32 r;
        func_020b141c(&u, &w);
        z = b;
        func_020b141c(&u, &z);
        m = func_020b126c(&u);
        if (m < 0x8000) {
            r = 0x1000;
        } else if (m > 0x40000) {
            r = 0;
        } else {
            r = 0x1000 - func_020c1734(m - 0x8000, 0x38000);
            r = (s32) (((s64) r * 0x1000 + 0x800) >> 12);
            if (r > 0x1000) {
                r = 0x1000;
            } else if (r < 0) {
                r = 0;
            }
        }
        func_0205f7d8(&mUnk_08->mUnk_374, r);
    }
}

UnkStruct_020346f0 *func_0205bfa4(Unk02040018E *a, Vec3 *b) {
    UnkStruct_020346f0 *r = 0;
    UnkStruct_020346f0 *p;
    for (p = a->vfunc_10()->mUnk_00; p != 0; p = p->mUnk_490) {
        if (p->vfunc_4() == 90) {
            r = p;
            break;
        }
    }
    if (r == 0) {
        Unk02040018S s;
        UnkStruct_020346f0 *t;
        s.mUnk_00 = 90;
        s.mUnk_04 = 0;
        s.mUnk_08 = 0;
        s.mUnk_0c.x = b->x;
        s.mUnk_0c.y = b->y;
        s.mUnk_0c.z = b->z;
        s.mUnk_18 = 0x3244;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = a->mUnk_08;
        s.mUnk_26 = -1;
        s.mUnk_28 = 1;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        t = (UnkStruct_020346f0 *) func_020038b0(data_020f1884);
        r = t;
        if (t != 0) {
            r = (UnkStruct_020346f0 *) func_0202d20c((Unk02003260A *) t, &s, a);
        }
    } else {
        r->vfunc_74(b);
    }
    r->mUnk_2fc = 1;
    r->mUnk_418 |= 0x80000;
    r->mUnk_470 = 0x12e0025;
    func_02002770(data_020f1884, (Unk02002708 *) r, 0x8001);
    return r;
}

// non-matching: regs: the pointer loaded from data_020f18ac is in r1 where it is in r2, the add of 0x60dc uses r2 where
// it uses r0, and the multiply by 0x1340 is done in r1 where it is in r2 (+0x10..+0x1e); 4 words differ
UnkStruct_0205bf34::UnkStruct_0205bf34(Unk02040018E *a, s32 b) {
    Unk020f18ac *d = data_020f18ac;
    Unk02017a30 *t = d->mUnk_60dc;
    if (func_02016ed4(t + d->mUnk_56e4) != 3) {
        Vec3 w = func_0205032c(a, b);
        w.x += 0x6000;
        func_0205bfa4(a, &w);
    }
}

UnkStruct_020346f0 *func_0205bea8(Unk02040018E *a, Vec3 *b) {
    Unk02040018R s;
    UnkStruct_020346f0 *o;
    s.mUnk_00 = 0x59;
    s.mUnk_04 = b->x;
    s.mUnk_08 = b->y;
    s.mUnk_0c = b->z;
    s.mUnk_10 = 0;
    s.mUnk_12 = -1;
    o = (UnkStruct_020346f0 *) func_020038b0(data_020f1884);
    if (o != 0) {
        o = (UnkStruct_020346f0 *) func_02094888((Unk02003260A *) o, &s, a);
    }
    o->mUnk_2fc = 1;
    o->mUnk_418 |= 0x80000;
    o->mUnk_418 |= 0x200000;
    o->mUnk_470 = 0x12e002b;
    func_02002770(data_020f1884, (Unk02002708 *) o, 0x8001);
    return o;
}

UnkStruct_0205b704::UnkStruct_0205b704(Unk02040018E *a) : UnkStruct_0205dbd4(a) {
    mUnk_80.mUnk_00 = 0;
    if (mUnk_08->mUnk_08 == 100) {
        func_v26();
    }
}

static inline BOOL func_0205bd74_inline() {
    return func_0201c21c(data_020f18b8, 0x100002) > 0;
}

Unk02003260A *UnkStruct_0205b704::func_v26() {
    if (func_02007818(&mUnk_80) != 0) {
        if (func_02007818(&mUnk_80) != 0) {
            return mUnk_80.mUnk_00;
        }
        return 0;
    }
    if (func_0205bd74_inline()) {
        Vec3 w;
        Vec3 v = mUnk_08->mUnk_19ec;
        w.x = v.x;
        w.y = v.y;
        w.z = v.z;
        Unk02003260A *o;
        if (mUnk_08->mUnk_08 == 100) {
            w.x += 0x44000;
            w.z += 0x75000;
        } else if (mUnk_08->mUnk_08 == 48) {
            w.x += 0x1f000;
            w.z += 0x49800;
        } else if (mUnk_08->mUnk_08 == 28) {
            w.x += 0x2e400;
            w.z += 0x12800;
        } else {
            return 0;
        }
        o = (Unk02003260A *) func_0205bea8(mUnk_08, &w);
        func_02007830(&mUnk_80, o);
        return o;
    }
    return 0;
}

#pragma thumb off
