#include "main/code_020529bc.h"
#include "main/code_0205d2e4.h"
#include "main/code_0204f568.h"
#include "main/code_0205e7f4.h"
#include "main/code_020555a8.h"
#include "main/code_020519cc.h"
#include "main/code_02006e80.h"
#include "main/code_0201c21c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_02065784.h"
#include "main/code_020075cc.h"
#include "main/code_02003260.h"
#include "fixed_vector_math_4.h"
#include "main/code_02058918.h"
#include "main/code_02022808.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_02057210.h"

#pragma thumb off

static inline s32 func_020519cc_inline(Unk02003260P *a) {
    if (a != 0) {
        return a->mUnk_0d != 0;
    }
    return 0;
}

static inline s32 func_020519cc_inline_b(Unk02003260P *a) {
    if (a != 0) {
        return a->mUnk_10 != 0;
    }
    return 0;
}

static inline s32 func_0201c21c_inline(u32 a) {
    if (func_0201c21c(data_020f18b8, a) > 0) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: the counter and pointer of the 2048-iteration loop swap r1 and r2; the counts in the two
// element-copy sections use different registers (r6/fp/sl/r9 against fp/r6/sl/r4), the first one keeps its allocation
// in sp+4 where this version keeps it in a register; 4 bytes larger
UnkStruct_020519cc::UnkStruct_020519cc(Unk0204efa8A *a, Unk020519ccB *b, s32 c, s32 d, s32 e)
    : Unk020519ccP(a->mUnk_00), mUnk_036c(0, 127), mUnk_0374(this), mUnk_1920(0), mUnk_1924(0), mUnk_1928(0),
      mUnk_192c(0), mUnk_1930(0), mUnk_1934(0), mUnk_1938(0), mUnk_193c(0), mUnk_1940(0), mUnk_1944(0),
      mUnk_19b0(c, d, e, &mUnk_0798), mUnk_19dc(0), mUnk_19e0(0), mUnk_19e8(0), mUnk_1a1c(0), mUnk_1a20(0),
      mUnk_1a22(0), mUnk_1a24(0x7f000), mUnk_1a28(0), mUnk_1a29(0), mUnk_1a2a(0), mUnk_1a2b(a->mUnk_0f), mUnk_1a2c(0),
      mUnk_1a2d(0), mUnk_1a2e(0), mUnk_1a2f(0), mUnk_1a30(0), mUnk_1a31(0), mUnk_1a32(1), mUnk_1a33(0), mUnk_1a3c(0),
      mUnk_1a64(a->mUnk_08), mUnk_1a6c(0), mUnk_1a70(0), mUnk_1a74(0), mUnk_1a78(0) {
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    Unk02096248C s;
    func_020075f0(&mUnk_1a7c[0], 0x7fff, 31);
    func_020075f0(&mUnk_1a7c[1], 0x7fff, 31);
    func_020075f0(&mUnk_1a7c[2], 0x7fff, 0);
    func_020075f0(&mUnk_1a7c[3], 0x7fff, 31);
    func_020075f0(&mUnk_1a7c[4], 0x7fff, 0);
    mUnk_1ae0 = 0;
    vfunc_82();
    if (a->mUnk_0e == 0) {
        if (mUnk_04 == 264) {
            if (func_0201c21c(data_020f18b8, 0x100069) > 0) {
                func_0204fb34(this, 1, 0, 0xffff);
            }
        }
    }
    if (a->mUnk_0e == 0) {
        switch (mUnk_04) {
            case 108:
                break;
            case 114:
            case 115:
            case 118:
            case 119:
                if (func_0201c21c(data_020f18b8, 0x100072) > 0) {
                    func_0204fad4(this, 1, 0, 0xffff);
                }
                break;
            case 109:
            case 110:
            case 111:
            case 112:
            case 113:
            case 116:
            case 120:
                if (func_0201c21c(data_020f18b8, 0x100071) > 0) {
                    func_0204fad4(this, 1, 0, 0xffff);
                }
                break;
            case 117:
            case 124:
            case 125:
                if (func_0201c21c(data_020f18b8, 0x100079) > 0) {
                    func_0204fad4(this, 1, 0, 0xffff);
                }
                break;
        }
    }
    if (mUnk_0350 != 0) {
        mUnk_1ae8 = (Unk020519ccI *) func_020b20e8(0xa000);
        Unk020519ccI *p;
        p = mUnk_1ae8;
        for (k = 0; k < 0x800; k++) {
            p->mUnk_00 = p - 1;
            p->mUnk_04 = p + 1;
            p++;
        }
        mUnk_1ae8->mUnk_00 = 0;
        mUnk_1ae8[0x7ff].mUnk_04 = 0;
        mUnk_1ae4 = mUnk_1ae8;
    } else {
        mUnk_1ae8 = 0;
        mUnk_1ae4 = 0;
    }
    mUnk_1a68 = &data_020f44bc->mUnk_6f38[a->mUnk_00];
    s.mUnk_01 = 0;
    s.mUnk_02 = 3;
    s.mUnk_04 = 2;
    s.mUnk_08 = mUnk_031c;
    s.mUnk_0c = mUnk_0328;
    s.mUnk_10 = 0x40;
    s.mUnk_14 = mUnk_0320;
    s.mUnk_18 = mUnk_032c;
    s.mUnk_1c = mUnk_0318;
    s.mUnk_20 = mUnk_0324;
    s.mUnk_22 = mUnk_0326;
    s.mUnk_24 = mUnk_0348;
    s.mUnk_26 = mUnk_034a;
    s.mUnk_28 = mUnk_034c;
    s.mUnk_2c = mUnk_035c;
    s32 v = data_020f18ac->mUnk_56e2;
    s.mUnk_00 = v > 1 && a->mUnk_0c == 0;
    mUnk_19dc = new UnkStruct_020555a8(&s);
    if (mUnk_1a68->mUnk_17 != 0 && mUnk_0334 != 0) {
        s.mUnk_01 = 0;
        s.mUnk_02 = 2;
        if (mUnk_1a68->mUnk_17 == 1) {
            s.mUnk_04 = 1;
        } else {
            s.mUnk_04 = 3;
        }
        s.mUnk_08 = mUnk_0334;
        s.mUnk_0c = mUnk_0340;
        s.mUnk_10 = 0x40;
        s.mUnk_14 = mUnk_0338;
        s.mUnk_18 = mUnk_0344;
        s.mUnk_1c = mUnk_0330;
        s.mUnk_20 = mUnk_033c;
        s.mUnk_22 = mUnk_033e;
    } else {
        s.mUnk_01 = 1;
        s.mUnk_02 = 2;
        s.mUnk_04 = 3;
    }
    mUnk_19e0 = new UnkStruct_020555a8(&s);
    s32 h = 0;
    if (mUnk_04 == 112) {
        if (func_0201c21c_inline(0x100071)) {
            h = 1;
        }
    }
    s32 i = 0;
    if (mUnk_04 == 115) {
        if (func_0201c21c_inline(0x100072)) {
            i = 1;
        }
    }
    if (h == 0 && i == 0) {
        u8 *x = func_020b4fb0(mUnk_0314, data_020e6efc);
        if (x == 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6f0c);
        }
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f14);
        if (x == 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6f24);
        }
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f30);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f3c);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f48);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f54);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f60);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f6c);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f78);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f84);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
        x = func_020b4fb0(mUnk_0314, data_020e6f90);
        if (x != 0) {
            func_02054070(mUnk_19dc, (Unk02096248F *) x);
        }
    }
    if (mUnk_04 == 199) {
        if (func_0201c21c(data_020f18b8, 0x10006e) > 0) {
            func_0204f90c(this, 3);
        }
    } else if (mUnk_04 == 108) {
        if (func_0201c21c(data_020f18b8, 0x10006f) > 0) {
            func_0204f90c(this, 7);
        }
    } else if (mUnk_04 == 124) {
        if (func_0201c21c(data_020f18b8, 0x100070) > 0) {
            func_0204f90c(this, 3);
        }
    } else if (mUnk_04 == 156) {
        if (func_0201c21c(data_020f18b8, 0x100074) > 0) {
            func_0204f90c(this, 3);
        }
    } else if (mUnk_04 == 70) {
        if (func_0201c21c(data_020f18b8, 0x100075) > 0) {
            func_0204f90c(this, 5);
        }
    }
    vfunc_8();
    mUnk_1a10.x = 0x10000;
    mUnk_1a10.y = 0;
    mUnk_1a10.z = 0xc000;
    VEC_Add(&mUnk_19ec, &mUnk_1a10, &mUnk_1a04);
    if (mUnk_1a68->mUnk_0d == 0) {
        Unk0205e7f4 *t = (Unk0205e7f4 *) func_020b2118(0x20);
        if (t != 0) {
            t = func_0205ed54(t, this);
        }
        mUnk_0364 = t;
    } else {
        mUnk_0364 = 0;
    }
    f = mUnk_0360;
    if (f > 0) {
        mUnk_1a34 = (u8 *) func_020b20e8(f);
        for (j = 0; j < f; j++) {
            mUnk_1a34[j] = 1;
        }
    } else {
        mUnk_1a34 = 0;
    }
    if (mUnk_1a34 != 0) {
        if (mUnk_04 == 45) {
            mUnk_1a34[1] = 0;
        }
        for (j = 0; j < f; j++) {
            Unk020519ccM *m = func_020568dc(j);
            if (m != 0) {
                if (m->mUnk_08 == 100) {
                    mUnk_1a34[j] = 0;
                }
            }
        }
    }
    if (mUnk_1a68->mUnk_0d == 0) {
        mUnk_1a38 = (u8 *) func_020b20e8(0xd6);
        if (mUnk_1a38 != 0) {
            for (j = 0; j < 0xd6; j++) {
                u8 *p = mUnk_1a38;
                u8 v;
                if (p != 0) {
                    if ((p[j] & 1) > 0) {
                        v = 1;
                    } else {
                        v = 0;
                    }
                } else {
                    v = 0;
                }
                p[j] = v;
            }
        }
    } else {
        mUnk_1a38 = 0;
    }
    u8 *x = 0;
    if (a->mUnk_0e != 0) {
        if (a->mUnk_0d != 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6f9c);
        } else if (a->mUnk_10 != 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6fa8);
        } else if (a->mUnk_04 != -1) {
            Unk020519ccN *t = (Unk020519ccN *) func_020b4fb0(mUnk_0314, data_020e6fb0);
            if (t != 0) {
                for (; t->mUnk_00 != -1; t++) {
                    if (t->mUnk_00 == a->mUnk_04) {
                        x = t->mUnk_04;
                        break;
                    }
                }
            }
        }
    } else {
        s32 w = a->mUnk_04;
        if (w == 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6f9c);
        } else if (w != -1) {
            Unk020519ccN *t = (Unk020519ccN *) func_020b4fb0(mUnk_0314, data_020e6fb0);
            if (t != 0) {
                for (; t->mUnk_00 != -1; t++) {
                    if (t->mUnk_00 == w) {
                        x = t->mUnk_04;
                        break;
                    }
                }
            }
        }
        if (x == 0) {
            x = func_020b4fb0(mUnk_0314, data_020e6fa8);
        }
    }
    if (func_02057210(a->mUnk_00) != 0) {
        x = func_02057210(a->mUnk_00);
    }
    Unk02059db8E *y = (Unk02059db8E *) func_020b2118(0x27c);
    if (y != 0) {
        y = func_02059a24(y, this, (Unk02059db8J *) x, b);
    }
    mUnk_19e4 = y;
    mUnk_1ae0 = func_0205e488((Unk02040018E *) this, b);
    if (h != 0 || i != 0) {
        if (mUnk_1ae0 != 0) {
            mUnk_1ae0->func_v17(0, 0);
        }
        if (mUnk_1ae0 != 0) {
            mUnk_1ae0->func_v17(1, 0);
        }
        if (mUnk_1ae0 != 0) {
            mUnk_1ae0->func_v17(2, 0);
        }
        if (mUnk_1ae0 != 0) {
            mUnk_1ae0->func_v17(3, 0);
        }
    }
    g = data_020f44bc->mUnk_73c0;
    if (g > 0) {
        Unk02003260Q *k = data_020f44bc->mUnk_73c4;
        f = 0;
        for (j = 0; j < g; j++) {
            if (k[j].mUnk_04 == mUnk_04) {
                f++;
            }
        }
        if (f > 0) {
            Unk02003260Q *l = (Unk02003260Q *) func_020b20e8(f * 0x58);
            h = 0;
            for (j = 0; j < g; j++) {
                Unk02003260Q *m = &k[j];
                if (m->mUnk_04 == mUnk_04) {
                    Unk02003260Q *n = &l[h];
                    n->mUnk_00 = m->mUnk_00;
                    n->mUnk_04 = m->mUnk_04;
                    n->mUnk_06 = m->mUnk_06;
                    n->mUnk_08 = m->mUnk_08;
                    n->mUnk_28 = m->mUnk_28;
                    h++;
                }
            }
            mUnk_1a70 = l;
            mUnk_1a6c = f;
        }
    }
    g = data_020f44bc->mUnk_73c8;
    if (g > 0) {
        Unk02003260R *k = data_020f44bc->mUnk_73cc;
        f = 0;
        for (j = 0; j < g; j++) {
            if (k[j].mUnk_04 == mUnk_04) {
                f++;
            }
        }
        if (f > 0) {
            Unk02003260R *l = (Unk02003260R *) func_020b20e8(f * 0x3c);
            h = 0;
            for (j = 0; j < g; j++) {
                Unk02003260R *m = &k[j];
                if (m->mUnk_04 == mUnk_04) {
                    Unk02003260R *n = &l[h];
                    n->mUnk_00 = m->mUnk_00;
                    n->mUnk_04 = m->mUnk_04;
                    n->mUnk_06 = m->mUnk_06;
                    n->mUnk_08 = m->mUnk_08;
                    n->mUnk_0a = m->mUnk_0a;
                    n->mUnk_0c = m->mUnk_0c;
                    h++;
                }
            }
            mUnk_1a78 = l;
            mUnk_1a74 = f;
        }
    }
    if (b != 0 && b->mUnk_1e48 != 0 && b->mUnk_1e49 != 0) {
        func_0204fad4(this, 1, 0, b->mUnk_1e54);
    }
    if (b != 0 && b->mUnk_1e50 != 0) {
        func_02065784(&mUnk_1948, b->mUnk_1e50);
    }
    Unk02003260P *z = mUnk_1a68;
    if (!func_020519cc_inline(z) && !func_020519cc_inline_b(z)) {
        mUnk_1a1c = 2;
        mUnk_1a20 = 0;
    }
    vfunc_83();
}
