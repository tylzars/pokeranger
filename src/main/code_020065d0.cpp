#include "main/code_020065d0.h"
#include "main/code_02007048.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b5f7c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007818.h"
#include "main/code_020020d4.h"
#include "main/code_020588cc.h"
#include "fixed_vector_math.h"
#include "code_020c1b28.h"
#include "main/code_020878ac.h"

#pragma thumb on

inline UnkStruct_02002760::~UnkStruct_02002760() {
    mUnk_04 = 0;
}

inline UnkStruct_02013910::~UnkStruct_02013910() {
    func_020588cc((Unk02058848B *) this);
}

static inline s32 func_02006984_inline(s32 c) {
    if (c > 0x3244) {
        c = c - FX_DivS32(c + 0x3244, 0x6488) * 0x6488;
    } else if (c < -0x3244) {
        s32 t = c < 0 ? -c : c;
        c = c + FX_DivS32(t + 0x3244, 0x6488) * 0x6488;
    }
    return c;
}

// non-matching: frame: the three-word copy by ldmia/stmia is at sp+24 and the three words stored from the returned
// pointer are at sp+12, where sp+12 and sp+24 are used the other way round (the stores at +0x2a, +0x2e, +0x32 and the
// adds of sp at +0x36, +0xc8, +0xde, +0xe2)
void UnkStruct_020067ac::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    Vec3 v;
    s32 l;
    if (p != 0) {
        func_02007830(&mUnk_48, p);
    }
    v.x = mUnk_18.x;
    v.y = mUnk_18.y;
    v.z = mUnk_18.z;
    {
        Vec3 w;
        w = *p->vfunc_130();
        func_020b141c(&v, &w);
    }
    v.y = 0;
    l = func_020b126c(&v);
    if (mUnk_53 < 2) {
        (&mUnk_54)[mUnk_53] = l;
        mUnk_53 = mUnk_53 + 1;
    } else {
        mUnk_54 = mUnk_58;
        mUnk_58 = l;
    }
    if (mUnk_53 >= 2) {
        s32 d = mUnk_58 - mUnk_54;
        if (d < 0) {
            d = -d;
        }
        if (d > l) {
            mUnk_50 = 1;
        }
    }
    s32 f = 0;
    if ((u32) mUnk_14 > 0x708) {
        f = 1;
    } else {
        mUnk_14 = mUnk_14 + 1;
    }
    if (mUnk_50 != 0 || l < mUnk_10 || f != 0) {
        mUnk_08 = 0;
        mUnk_0c = 0;
        if (mUnk_50 == 0) {
            Vec3 u = mUnk_18;
            u.y = p->vfunc_130()->y;
            p->vfunc_128(&u);
        }
        mUnk_50 = 1;
    } else {
        func_020b132c(&v);
        mUnk_08 = v.x;
        mUnk_0c = -v.z;
    }
    if (mUnk_50 == 0) {
        if (mUnk_52 < 0x5a) {
            mUnk_52++;
        } else if (mUnk_52 == 0x5a) {
            mUnk_51 = p->mUnk_2fc;
            if (mUnk_51 == 0) {
                p->mUnk_2fc = 1;
            }
            mUnk_52 = 0x5b;
        }
    }
    func_0200673c(p);
}

void UnkStruct_020067ac::func_0200673c(Unk02003260A *a) {
    if (a != 0 && (a->vfunc_08() == 3 || a->vfunc_08() == 4) && a->vfunc_10() == 0x38 && a->mUnk_3f8 == 1) {
        s32 b = mUnk_44;
        s32 c = a->mUnk_2ac;
        if ((b != c && c == 1) || (b != c && c == 5)) {
            mUnk_24.func_v2(0x51);
        }
        mUnk_44 = c;
    } else {
        mUnk_44 = 0;
    }
}

UnkStruct_020067ac::~UnkStruct_020067ac() {
    if (mUnk_52 == 0x5b && mUnk_51 == 0) {
        Unk02003260A *p = func_02007818(&mUnk_48) ? mUnk_48.mUnk_00 : 0;
        if (p != 0) {
            p->mUnk_2fc = 0;
        }
    }
}

void UnkStruct_02006020::func_v2(s32 a) {
    Unk02003260A *p = (Unk02003260A *) a;
    Vec3 v;
    Vec3 w;
    if (func_02007818(&mUnk_20) != 0) {
        v = *p->vfunc_130();
        w = *func_020077c8(&mUnk_20);
        func_020b141c(&w, &v);
        if (func_020b1228(&w) == 0) {
            func_020b132c(&w);
            mUnk_10 = func_020c1b28(-w.x, -w.z);
            UnkStruct_02005fe8::func_v2(a);
            if (mUnk_28 != 0 && mUnk_1d != 0) {
                func_02007830(&mUnk_20, 0);
            }
        } else {
            mUnk_1d = 1;
        }
    } else {
        mUnk_1d = 1;
    }
}

void UnkStruct_02005fe8::func_v2(s32 a) {
    UnkStruct_02007bc4 *p = (UnkStruct_02007bc4 *) a;
    s32 c;
    if (mUnk_1c != 0) {
        mUnk_14 = p->vfunc_138();
        mUnk_1c = 0;
        c = mUnk_10;
        c = func_02006984_inline(c);
        if (c > 0x2bfc) {
            c = 0x3244;
        } else if (c > 0x1f6b) {
            c = 0x25b3;
        } else if (c > 0x12da) {
            c = 0x1922;
        } else if (c > 0x649) {
            c = 0xc91;
        } else if (c > -0x648) {
            c = 0;
        } else if (c > -0x12d9) {
            c = -0xc91;
        } else if (c > -0x1f6a) {
            c = -0x1922;
        } else if (c > -0x2bfb) {
            c = -0x25b3;
        } else {
            c = 0x3244;
        }
        mUnk_10 = c;
    }
    c = mUnk_10 - p->vfunc_138();
    c = func_02006984_inline(c);
    s32 t[7] = {0x324e, 0x652, 0xc9b, 0xc9b, 0xc9b, 0x192c, 0x324e};
    s32 i = p->mUnk_404;
    if (c < 0) {
        c = -c;
    }
    if (c < t[i]) {
        mUnk_1d = 1;
    }
    c = mUnk_10 - mUnk_14;
    c = func_02006984_inline(c);
    s32 d = mUnk_18;
    if (c > d) {
        mUnk_14 = mUnk_14 + d;
    } else if (c < -d) {
        mUnk_14 = mUnk_14 - d;
    } else {
        mUnk_14 = mUnk_10;
        if (mUnk_1e < 300) {
            mUnk_1e = mUnk_1e + 1;
        } else if (mUnk_1d == 0) {
            mUnk_1d = 1;
        }
    }
    s32 e = mUnk_14;
    s32 s;
    if (e >= 0) {
        s = data_020df688[(((e << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        s = -data_020df688[(((-e << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    mUnk_08 = -(s32) (((s64) s * 0x155 + 0x800) >> 12);
    e = mUnk_14;
    if (e < 0) {
        e = -e;
    }
    s = data_020df688[((((e << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
    mUnk_0c = (s32) (((s64) s * 0x155 + 0x800) >> 12);
}

// non-matching: regs: in the case that tests mask 2 the byte at +4 is loaded into r2 and copied to r1, where r1 and r2
// are used the other way round (the ands, cmp, orrs and strb at +0xf2..+0x110)
void func_02006c08(UnkStruct_0200568c *a) {
    Unk020065d0A *p = a->mUnk_47c;
    if (p == 0) {
        return;
    }
    Unk020065d0C *e = p->mUnk_00;
    Unk020065d0B *q = p->mUnk_04;
    if (e == 0) {
        return;
    }
    if ((q->mUnk_04 & 5) != 0) {
        return;
    }
    while (1) {
        if (q->mUnk_01 != 0) {
            q->mUnk_01 = q->mUnk_01 - 1;
            return;
        }
        Unk020065d0C *r = &e[q->mUnk_00];
        switch (e[q->mUnk_00].mUnk_00) {
            case 0:
                break;
            case 1:
                q->mUnk_01 = r->mUnk_01;
                break;
            case 2:
                q->mUnk_03 = q->mUnk_00;
                break;
            case 3:
                if ((q->mUnk_04 & 0x10) != 0) {
                    if (q->mUnk_02 == 1) {
                        q->mUnk_04 = q->mUnk_04 & ~0x10;
                        q->mUnk_02 = 0;
                        break;
                    }
                    if (q->mUnk_02 != 0) {
                        q->mUnk_02 = q->mUnk_02 - 1;
                    }
                    q->mUnk_00 = q->mUnk_03;
                } else {
                    q->mUnk_04 = q->mUnk_04 | 0x10;
                    q->mUnk_02 = r->mUnk_01;
                    q->mUnk_00 = q->mUnk_03;
                }
                break;
            case 4:
                q->mUnk_00 = r->mUnk_01;
                q->mUnk_04 = q->mUnk_04 | 8;
                break;
            case 5: {
                Unk020b60f8 *o = func_02006fb8(&a->mUnk_008);
                Unk02007048B *g = a->mUnk_008.mUnk_30;
                u16 *d = (u16 *) (*(u32 *) &g->mUnk_0c->mUnk_00 + r->mUnk_01 * 32);
                u32 j;
                for (j = 0; j < 16; j++) {
                    d[j] = ((u16 *) g->mUnk_0c->mUnk_00)[(r->mUnk_02 << 4) + j];
                }
                DC_FlushRange(d, 32);
                func_020b5f7c(o, g->mUnk_0c->mUnk_00, g->mUnk_0c->mUnk_04);
                break;
            }
            case 6:
                if ((q->mUnk_04 & 2) != 0) {
                    q->mUnk_00 = 0;
                    q->mUnk_04 = q->mUnk_04 | 8;
                } else {
                    q->mUnk_04 = q->mUnk_04 | 4;
                }
                break;
        }
        if ((q->mUnk_04 & 4) != 0) {
            return;
        }
        if ((q->mUnk_04 & 8) != 0) {
            q->mUnk_04 = q->mUnk_04 & ~8;
        } else {
            q->mUnk_00 = q->mUnk_00 + 1;
        }
    }
}
