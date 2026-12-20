#include "ov000/code_020fb98c.h"
#include "ov000/code_020fa3a0.h"
#include "ov000/code_020fc000.h"
#include "ov000/code_020fcc28.h"
#include "main/code_02074ad4.h"
#include "main/code_020295fc.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"
#include "main/code_020b6714.h"
#include "main/code_0201c968.h"
#include "main/code_0201cf54.h"
#include "main/code_0201950c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_02098a3c.h"
#include "main/code_02098ad4.h"
#include "main/code_02099c90.h"
#include "main/code_0208cca4.h"
#include "main/code_0200140c.h"
#include "main/code_020aef18.h"
#include "code_020c833c.h"
#include "cpu_copy_fill_2.h"
#include "registers.h"
#include "ov000/code_020fc400.h"
#include "main/code_02097160.h"
#include "main/code_0206facc.h"
#include "main/code_02047c6c.h"
#include "main/code_02001418.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_02085d20.h"

s32 UnkStruct_020fc400::func_ov000_020fc344() {
    s32 r;
    s32 t;
    func_ov000_020fcc28(OFFSET_PTR(Unk020fcc28, this, 0x12c));
    func_02098b48(OFFSET_PTR(Unk020f4754, this, 0xc0));
    {
        Unk020aef18E l(OFFSET_PTR(void, this, 0x15c));
        r = mUnk_194->vfunc_2();
    }
    t = mUnk_194->vfunc_6();
    if (r != t) {
        if (r == 26) {
            switch (mUnk_194->vfunc_7()) {
                case 0:
                case 3:
                    break;
                case 1:
                    return (s32) data_020f18f8;
                case 2:
                    return (s32) data_020f18ec;
                case 4:
                    return data_020f18d0;
            }
        } else {
            func_ov000_020fc298(r, 0);
        }
    }
    func_ov000_020fc20c();
    return 0;
}

void UnkStruct_020fc400::func_ov000_020fc334() {
    func_ov000_020fca8c(OFFSET_PTR(Unk020fcc28, this, 0x12c));
}

void UnkStruct_020fc400::func_ov000_020fc298(s32 a, s32 b) {
    Unk0208ccecB u;
    func_0208ccec(&u);
    if (mUnk_194 != 0) {
        mUnk_194->vfunc_8((Unk020700dc *) &u);
        if (mUnk_194 != 0) {
            mUnk_194->vfunc_1();
        }
    }
    {
        Unk020aef18E l(OFFSET_PTR(void, this, 0x15c));
        switch (a) {
            case 21:
                mUnk_194 = (Unk020f4724B *) new UnkStruct_0206ffec((s32 *) &u);
                break;
            case 30:
                mUnk_194 = (Unk020f4724B *) new UnkStruct_020fb9a8(*(Unk020737c8D *) &u, b);
                break;
        }
    }
}

void UnkStruct_020fc400::func_ov000_020fc26c(s32 a, s32 b) {
    if (b != 0) {
        mUnk_198 = a;
        mUnk_19c = b;
    } else {
        func_ov000_020fca74(OFFSET_PTR(Unk020fcc28, this, 0x12c), a);
    }
}

void UnkStruct_020fc400::func_ov000_020fc20c() {
    s32 a;
    s32 b;
    s32 c;
    if (mUnk_19c != 0) {
        a = func_ov000_020fca78(OFFSET_PTR(Unk020fcc28, this, 0x12c));
        b = mUnk_198;
        c = (b - a) / mUnk_19c;
        if (b > a) {
            a += c;
            if (b <= a) {
                a = b;
            }
        } else if (b < a) {
            a += c;
            if (b >= a) {
                a = b;
            }
        }
        mUnk_19c--;
        func_ov000_020fca74(OFFSET_PTR(Unk020fcc28, this, 0x12c), a);
    }
}

UnkStruct_020fb9a8::UnkStruct_020fb9a8(const Unk020737c8D &a, s32 b)
    : UnkStruct_02071058(a), mUnk_17e8(0), mUnk_17ec(0), mUnk_17f0(0), mUnk_1818(0), mUnk_1844(0), mUnk_1848(0),
      mUnk_185c(0), mUnk_1860(32, 2), mUnk_6fb0(7), mUnk_6fb4(0), mUnk_6fb8(0), mUnk_6fbc(0), mUnk_6fc0(0),
      mUnk_6fc4(0), mUnk_6fc8(0), mUnk_6ff4(0), mUnk_6ff8(0), mUnk_6ffc(0), mUnk_7000(0), mUnk_7004(0), mUnk_7006(1200),
      mUnk_7008(0), mUnk_7009(60), mUnk_700a(2), mUnk_700b(0), mUnk_700c(5), mUnk_7050(1) {
    vu16 z;
    Unk02014c24 *g;
    s32 i;
    Unk0209a3a8 t;
    Unk020fa3a0B *p;
    Unk020fa3a0B *row;
    UnkStruct_020fb98c *o;
    UnkStruct_020fb98c *x;
    u8 c1 = 0;
    UnkStruct_020fb98c *c2 = 0;
    s32 c3 = 0;
    s32 c4 = 0;
    mUnk_1840 = func_020b20e8(32);
    z = 0;
    MIi_CpuClear16(z, mUnk_1840, 32);
    mUnk_1848 = func_0201cf80(data_020f18c0, 32, 0);
    func_020b6674(data_020f5008, 103, (s32) mUnk_1840, (s32) (*mUnk_1848)->mUnk_00, 32);
    for (i = 0; i < 10; i++) {
        mUnk_6fcc[i] = 0;
    }
    g = func_02019d08(data_020f18ac);
    mUnk_700d = g->mUnk_0641;
    mUnk_7010 = *(u64 *) &g->mUnk_07bc.mUnk_004 / 60;
    MI_CpuFill8(&mUnk_7018, 0, 0x38);
    for (i = 0; i < 27; i++) {
        if (i < 16) {
            u16 c = g->mUnk_000e.mUnk_00[i];
            if (c == 0 && i < 27) {
                mUnk_7018[i] = 32;
            } else {
                mUnk_7018[i] = c;
            }
        } else {
            mUnk_7018[i] = 32;
        }
    }
    if (func_02015338(data_020f18ac) == 0) {
        if (g->mUnk_07bc.mUnk_000 != 0) {
            mUnk_700a = 3;
        } else {
            mUnk_700a = 2;
        }
    } else {
        if (g->mUnk_07bc.mUnk_000 != 0) {
            mUnk_700a = 1;
        } else {
            mUnk_700a = 0;
        }
    }
    if (b != 0) {
        mUnk_6fb0 = func_02001f94(data_020f187c, OFFSET_PTR(void, this, 0x3edc), 0x30d4, 2);
        switch (mUnk_6fb0) {
            case 0:
            case 6:
                mUnk_700c = 1;
                break;
            case 3:
            case 4:
            case 5:
                mUnk_700c = 2;
                break;
        }
    }
    t.mUnk_00 = 6;
    t.mUnk_04 = 1;
    t.mUnk_08 = 1;
    t.mUnk_0c = 30;
    t.mUnk_10 = 3;
    Unk0209a610B t1 = data_ov000_02100fac;
    t.mUnk_14 = t1;
    Unk0209a610B t2 = data_ov000_02100fb8;
    t.mUnk_20 = t2;
    t.mUnk_2c = 0;
    t.mUnk_30 = data_020f18ac->mUnk_0002;
    p = data_ov000_02101104[mUnk_700a];
    for (i = 0; i < 4; i++) {
        row = &p[i];
        if (row->mUnk_01 != 0) {
            t.mUnk_08 += row->mUnk_00;
            t.mUnk_10 = row->mUnk_01 - 2;
            o = new UnkStruct_020fb98c(&t, row->mUnk_02, c1);
            mUnk_184c[i] = o;
            func_02099c90(mUnk_184c[i], c3, c3);
            x = mUnk_184c[i];
            x->mUnk_57 = 3;
            x->mUnk_58 = c4;
            mUnk_184c[i]->mUnk_8e = c4;
            x = mUnk_184c[i];
            x->mUnk_f4 = c4;
            x->mUnk_f6 = c4;
            func_ov000_020fac28(i, c4);
            t.mUnk_08 += row->mUnk_01;
        } else {
            mUnk_184c[i] = c2;
        }
    }
    func_ov000_020faa54();
    func_ov000_020fa5ac();
    if (b == 0) {
        mUnk_7050 = 0;
    }
}

UnkStruct_020fb9a8::~UnkStruct_020fb9a8() {
    s32 i;
    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
        delete mUnk_185c;
    }
    if (mUnk_6fb4 != 0) {
        func_020b20b0(mUnk_6fb4);
    }
    if (mUnk_1844 != 0) {
        func_0201c970(data_020f18bc, mUnk_1844);
        mUnk_1844 = 0;
    }
    if (mUnk_1848 != 0) {
        func_0201cf54(data_020f18c0, mUnk_1848);
        mUnk_1848 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (func_02098a3c(data_020f4754, mUnk_184c[i]) != 0) {
            delete mUnk_184c[i];
            mUnk_184c[i] = 0;
        }
    }
    for (i = 0; i < 10; i++) {
        if (mUnk_6fcc[i] != 0) {
            if (mUnk_6fcc[i] != 0) {
                mUnk_6fcc[i]->vfunc_04();
            }
            mUnk_6fcc[i] = 0;
        }
    }
    if (mUnk_6ff4 != 0) {
        if (mUnk_6ff4 != 0) {
            mUnk_6ff4->vfunc_04();
        }
    }
    if (mUnk_6ff8 != 0) {
        if (mUnk_6ff8 != 0) {
            mUnk_6ff8->vfunc_04();
        }
    }
    if (mUnk_6ffc != 0) {
        if (mUnk_6ffc != 0) {
            mUnk_6ffc->vfunc_04();
        }
    }
    if (mUnk_7000 != 0) {
        if (mUnk_7000 != 0) {
            mUnk_7000->vfunc_04();
        }
    }
    if (mUnk_6fb8 != 0) {
        func_020b20b0(mUnk_6fb8);
    }
    if (mUnk_6fbc != 0) {
        func_020b20b0(mUnk_6fbc);
    }
    if (mUnk_6fc0 != 0) {
        func_020b20b0(mUnk_6fc0);
    }
    if (mUnk_6fc4 != 0) {
        func_020b20b0(mUnk_6fc4);
    }
    if (mUnk_6fc8 != 0) {
        func_020b20b0(mUnk_6fc8);
    }
    if (mUnk_17e8 != 0) {
        func_020b20b0(mUnk_17e8);
    }
    if (mUnk_17ec != 0) {
        func_020b20b0(mUnk_17ec);
    }
    if (mUnk_1840 != 0) {
        func_020b20b0(mUnk_1840);
    }
    reg_G2S_DB_BLDCNT = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
}

UnkStruct_020fb98c::~UnkStruct_020fb98c() {}
