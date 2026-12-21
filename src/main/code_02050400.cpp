#include "main/code_02050400.h"
#include "main/code_0205e7f4.h"
#include "main/code_0205f2c4.h"
#include "main/code_020649b8.h"
#include "main/code_020079d4.h"
#include "main/code_0202c6c8.h"
#include "main/code_0205f000.h"
#include "main/code_02058ebc.h"
#include "main/code_01ff8000.h"
#include "main/code_020b11c4.h"
#include "main/code_020b6714.h"
#include "main/code_020b20b0.h"
#include "fixed_vector_math.h"
#include "registers.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02074ad4.h"
#include "main/code_02058870.h"
#include "main/code_02065244.h"
#include "main/code_0206576c.h"
#include "main/code_020657c4.h"
#include "main/code_0206bfb4.h"
#include "main/code_020904dc.h"
#include "main/code_02090d04.h"
#include "main/code_020af688.h"

#pragma thumb off

inline UnkStruct_0205399c::~UnkStruct_0205399c() {}

UnkStruct_020519cc::~UnkStruct_020519cc() {
    if (mUnk_1a38 != 0) {
        func_020b20b0(mUnk_1a38);
    }
    if (mUnk_19dc != 0) {
        delete (Unk020519ccQ *) mUnk_19dc;
    }
    if (mUnk_19e0 != 0) {
        delete (Unk020519ccQ *) mUnk_19e0;
    }
    Unk02059db8E *p = mUnk_19e4;
    if (p != 0) {
        if (p != 0) {
            func_020599e4(p);
            func_020b20cc(p);
        }
    }
    Unk0205e7f4 *q = mUnk_0364;
    if (q != 0) {
        if (q != 0) {
            func_0205ed34(q);
            func_020b20cc(q);
        }
    }
    if (mUnk_1ae0 != 0) {
        delete mUnk_1ae0;
    }
    if (mUnk_1ae8 != 0) {
        func_020b20b0(mUnk_1ae8);
    }
    if (mUnk_1a34 != 0) {
        func_020b20b0(mUnk_1a34);
    }
    if (mUnk_1a40.func_v6() != 0) {
        mUnk_1a40.func_v4(0);
    }
    if (mUnk_1a70 != 0) {
        func_020b20b0(mUnk_1a70);
    }
    if (mUnk_1a78 != 0) {
        func_020b20b0(mUnk_1a78);
    }
}

s32 UnkStruct_020519cc::vfunc_82() {
    data_020f44d4 = &mUnk_036c;
    return 1;
}

void UnkStruct_020519cc::vfunc_83() {
    data_020f44d4 = 0;
}

void UnkStruct_020519cc::func_02051260(Unk020519ccB *a) {
    a->mUnk_1e48 = 1;
    a->mUnk_1e4c = mUnk_04;
    a->mUnk_1e50 = 0;
    if (mUnk_1948.mUnk_00 != 0 || mUnk_1948.mUnk_28 != 0) {
        s32 t = mUnk_1948.mUnk_28;
        if ((u32) (t - 5) <= 3) {
            a->mUnk_1e50 = t;
        }
    }
    if (mUnk_19e4 != 0) {
        func_020594d8(mUnk_19e4, a, this);
    }
    if (mUnk_1ae0 != 0) {
        mUnk_1ae0->func_v2(&a->mUnk_3060);
    }
    if (mUnk_1a2e != 0) {
        a->mUnk_1e49 = 1;
        a->mUnk_1e54 = mUnk_1a7c[1].mUnk_04;
    } else {
        a->mUnk_1e49 = 0;
        a->mUnk_1e54 = 0x7fff;
    }
}

void UnkStruct_020519cc::vfunc_8() {
    mUnk_19f8.x = mUnk_0324 << 12;
    mUnk_19f8.y = 0;
    mUnk_19f8.z = mUnk_0326 << 12;
    Vec3 v;
    func_02047d24(&v, data_020f44bc, &mUnk_19f8);
    mUnk_19ec.x = v.x;
    mUnk_19ec.y = v.y;
    mUnk_19ec.z = v.z;
}

void UnkStruct_020519cc::func_02051100() {
    if (mUnk_1a29 != 0) {
        reg_G2_BG3CNT |= 0x40;
        if (mUnk_1a33 < 43) {
            s32 q = (mUnk_1a33 / 3) & 7;
            func_020b66c8(data_020f5008, 93, q, q);
        } else {
            func_020b66c8(data_020f5008, 93, 0, 0);
        }
        u8 t = mUnk_1a33;
        if (t == 0) {
            func_0206576c(&mUnk_1948);
        } else if (t == 50) {
            mUnk_1a2a = 1;
        } else if (t == 60) {
            func_02065ac4(&mUnk_1948);
        } else if (t > 60) {
            mUnk_1a29 = 0;
            mUnk_1a2a = 0;
        }
        mUnk_1a33 = mUnk_1a33 + 1;
    }
}

s32 UnkStruct_020519cc::func_020510f8() {
    return mUnk_036c.mUnk_04;
}

// non-matching: size: in each of the three blocks the bl to func_020b11c4 follows the bl to func_020b11e8 directly and
// the and/asr/mul rows come after it; 16 bytes smaller
s32 UnkStruct_020519cc::vfunc_2() {
    if (mUnk_1a3c != 0) {
        if (mUnk_1a50[0].mUnk_00 != 0) {
            mUnk_1a50[0].mUnk_00 = mUnk_1a50[0].mUnk_00 - 1;
        } else {
            mUnk_1a40.func_v4(0);
            if (mUnk_1a50[0].mUnk_02 != -1) {
                mUnk_1a40.func_v2(mUnk_1a50[0].mUnk_02);
                for (s32 i = 0; i < 4; i++) {
                    mUnk_1a50[i].mUnk_00 = mUnk_1a50[i + 1].mUnk_00;
                    mUnk_1a50[i].mUnk_02 = mUnk_1a50[i + 1].mUnk_02;
                }
                mUnk_1a50[4].mUnk_00 = 0;
                mUnk_1a50[4].mUnk_02 = 0;
                if (mUnk_1a50[0].mUnk_02 == 0) {
                    mUnk_1a3c = 0;
                }
            } else {
                mUnk_1a3c = 0;
            }
        }
    }
    func_01ff90a0(&mUnk_1a7c[4]);
    func_01ff90a0(&mUnk_1a7c[0]);
    if (mUnk_1a7c[0].mUnk_0c == 0) {
        mUnk_1a2d = mUnk_1a2c;
    }
    u16 f = mUnk_1a7c[0].mUnk_00;
    func_01ff90a0(&mUnk_1a7c[1]);
    u16 g = mUnk_1a7c[1].mUnk_00;
    s32 h;
    s32 i;
    s32 m;
    s32 n;
    s32 o;
    func_020b11e8((f & 31) * (g & 31), 31);
    h = ((f & 0x3e0) >> 5) * ((g & 0x3e0) >> 5);
    m = func_020b11c4();
    func_020b11e8(h, 31);
    i = ((f & 0x7c00) >> 10) * ((g & 0x7c00) >> 10);
    n = func_020b11c4();
    o = FX_DivS32(i, 31);
    f = m | (n << 5) | (o << 10);
    func_01ff90a0(&mUnk_1a7c[2]);
    if (mUnk_1a7c[2].mUnk_0c == 0) {
        mUnk_1a30 = mUnk_1a2f;
    }
    g = mUnk_1a7c[2].mUnk_00;
    func_020b11e8((f & 31) * (g & 31), 31);
    h = ((f & 0x3e0) >> 5) * ((g & 0x3e0) >> 5);
    m = func_020b11c4();
    func_020b11e8(h, 31);
    i = ((f & 0x7c00) >> 10) * ((g & 0x7c00) >> 10);
    n = func_020b11c4();
    o = FX_DivS32(i, 31);
    func_01ff90a0(&mUnk_1a7c[3]);
    f = m | (n << 5) | (o << 10);
    g = mUnk_1a7c[3].mUnk_00;
    func_020b11e8((f & 31) * (g & 31), 31);
    h = ((f & 0x3e0) >> 5) * ((g & 0x3e0) >> 5);
    m = func_020b11c4();
    func_020b11e8(h, 31);
    i = ((f & 0x7c00) >> 10) * ((g & 0x7c00) >> 10);
    n = func_020b11c4();
    o = FX_DivS32(i, 31);
    u16 c = m | (n << 5) | (o << 10);
    if (mUnk_19dc != 0) {
        func_020541b8(mUnk_19dc, c);
    }
    if (mUnk_19e0 != 0) {
        func_020541b8(mUnk_19e0, c);
    }
    if (mUnk_1ae0 != 0) {
        mUnk_1ae0->func_v4();
    }
    if (mUnk_0364 != 0) {
        func_0205eab0(mUnk_0364);
    }
    func_02051100();
    return 0;
}

s32 UnkStruct_020519cc::vfunc_3() {
    s32 r = vfunc_2();
    func_0205f42c(&mUnk_0374);
    if (mUnk_1a31 != 0) {
        return r;
    }
    func_02007b4c((Unk02003260G *) &mUnk_1920);
    func_02054598(mUnk_19dc);
    if (mUnk_19e0 != 0) {
        func_02054598(mUnk_19e0);
    }
    func_0202c984((Unk020346f0C *) &mUnk_1924);
    func_02090df4(&mUnk_19a0);
    func_020afaf4(&mUnk_19a4);
    func_0206c054(&mUnk_19b0);
    func_02065244(&mUnk_0798);
    func_020649c4(&data_020f44b8);
    func_020657c4(&mUnk_1948);
    func_02007b20((Unk02003260G *) &mUnk_1920);
    func_0202c90c((Unk020346f0C *) &mUnk_1924);
    func_02007afc((Unk02003260G *) &mUnk_1920);
    func_0202c8e0((Unk020346f0C *) &mUnk_1924);
    return r;
}

s32 UnkStruct_020519cc::vfunc_4() {
    UnkStruct_020f44bc_2 *p = data_020f44bc->mUnk_6f2c;
    data_020f44bc->mUnk_6f2c = (UnkStruct_020f44bc_2 *) this;
    if (mUnk_19e4 != 0) {
        func_02058ebc(mUnk_19e4, (Unk02040018E *) this, 0);
    }
    data_020f44bc->mUnk_6f2c = p;
    return 0;
}

void UnkStruct_020519cc::vfunc_5() {
    if (mUnk_19e4 != 0) {
        func_02058f48(mUnk_19e4, this);
    }
}

void UnkStruct_020519cc::vfunc_6() {
    func_02007ad0((Unk02003260G *) &mUnk_1920);
    func_0202c938((Unk020346f0C *) &mUnk_1924);
    func_02090dc8(&mUnk_19a0);
    func_020afacc(&mUnk_19a4);
    func_0206c018(&mUnk_19b0);
    func_0205f37c(&mUnk_0374);
    if (mUnk_0364 != 0) {
        func_0205e9fc(mUnk_0364);
    }
}

s32 UnkStruct_020519cc::func_02050bc4() {
    return 1;
}

void UnkStruct_020519cc::func_02050a8c() {
    s32 b = 0;
    u16 c;
    if (mUnk_1a30 != 0 || mUnk_1a2f != 0) {
        if (func_02050bc4() == 0) {
            b = mUnk_1a7c[2].mUnk_06;
            c = mUnk_1a7c[2].mUnk_00;
        }
    }
    if (b > 0) {
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_MTX_MODE = 0;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        reg_G3_COLOR = c;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (b << 16);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

// non-matching: pool, order: the pool loads and the orr with lsl #16 sit at +0x4c to +0xb8 after the stores to the
// matrix registers vs the orr right after the fourth store with the pool loads between the stores; 21 words differ
// (first +0x4c)
s32 UnkStruct_020519cc::func_02050970() {
    s32 b = mUnk_1a7c[4].mUnk_06;
    if (b <= 0) {
        return 0;
    }
    u32 d = 0x160000c0 | (b << 16);
    u16 c = mUnk_1a7c[4].mUnk_00;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    reg_G3_MTX_IDENTITY = 0;
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    reg_G3_COLOR = c;
    reg_G3_POLYGON_ATTR = d;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0x1000f000;
    reg_G3_VTX_16 = 0xf00a;
    reg_G3_VTX_XY = 0x10001000;
    reg_G3_VTX_XY = 0xf0001000;
    reg_G3_VTX_XY = 0xf000f000;
    reg_G3_END_VTXS = 0;
    return 1;
}

void UnkStruct_020519cc::func_0205094c(s32 a, s32 b) {
    if (mUnk_19dc != 0) {
        func_020542f8(mUnk_19dc, a, b);
    }
}

void UnkStruct_020519cc::func_0205088c(s32 a, s32 b) {
    UnkStruct_020555a8 *p = mUnk_19e0;
    if (p == 0) {
        return;
    }
    Unk02003260P *q = mUnk_1a68;
    u16 c = q->mUnk_18;
    u16 d;
    if (c == 0 || (d = q->mUnk_1a) == 0) {
        func_020542f8(p, a, b);
        return;
    }
    s32 x = ((c * 8 - 256) << 12) / (mUnk_0324 * 8 - 256);
    s32 y = ((d * 8 - 192) << 12) / (mUnk_0326 * 8 - 192);
    func_020542f8(p, (((a - 128) * x) >> 12) + 128, (((b - 96) * y) >> 12) + 96);
}

void UnkStruct_020519cc::func_02050888() {}

void UnkStruct_020519cc::vfunc_7(UnkStruct_02053f40 *a) {
    s32 d = mUnk_1a10.x >> 9;
    s32 e = mUnk_1a10.z >> 9;
    func_0205094c(d, e);
    func_0205088c(d, e);
    func_01ffb8b4(mUnk_19dc);
    if (mUnk_19e0 != 0) {
        func_01ffb8b4(mUnk_19e0);
    }
    if (mUnk_1a28 == 0) {
        func_02050a8c();
        if (mUnk_1a2d == 0) {
            if (a->func_02053b5c(this) != 0) {
                func_020904dc(data_020f4730);
                func_02007a80((Unk02003260G *) &mUnk_1920);
                func_0202c7cc((Unk020346f0C *) &mUnk_1924);
                func_02090d78(&mUnk_19a0);
                func_020908d0(data_020f4730);
                a->func_02053b44();
            }
        }
        if (a->func_02053b5c(this) != 0) {
            func_02007aa4((Unk02003260G *) &mUnk_1920);
            func_0202c880((Unk020346f0C *) &mUnk_1924);
            func_02090d9c(&mUnk_19a0);
            func_020afaa8(&mUnk_19a4);
            func_0206bfcc(&mUnk_19b0, 0x7fff);
            a->func_02053b44();
        }
        if (a->func_02053b5c(this) != 0) {
            func_0202c7f0((Unk020346f0C *) &mUnk_1924);
            func_0206bfb4(&mUnk_19b0, 0x7fff);
            a->func_02053b44();
        }
        func_02050970();
        if ((mUnk_1a30 == 0 && mUnk_1a2f == 0) || mUnk_0374.mUnk_03c4.mUnk_1c != 0) {
            if (mUnk_1ae0 != 0) {
                mUnk_1ae0->func_v5();
            }
            func_0205f2cc(&mUnk_0374);
        }
        if (mUnk_1a30 == 0 && mUnk_1a2f == 0) {
            if (a->func_02053b5c(this) != 0) {
                if (mUnk_0364 != 0) {
                    func_0205e7f4(mUnk_0364);
                }
                a->func_02053b44();
            }
        }
        if (func_02050970() != 0) {
            if (a->func_02053b5c(this) != 0) {
                func_0202c838((Unk020346f0C *) &mUnk_1924);
                a->func_02053b44();
            }
        }
    }
}

void UnkStruct_020519cc::vfunc_9() {
    if (mUnk_1a1c == 2) {
        if (mUnk_1a20 <= 0) {
            mUnk_1a24 = 0;
            mUnk_1a1c = 0;
        } else if (mUnk_1a22 > 0) {
            mUnk_1a22 = mUnk_1a22 - 1;
        } else {
            mUnk_1a24 = mUnk_1a24 + (-mUnk_1a24) / mUnk_1a20;
            mUnk_1a20 = mUnk_1a20 - 1;
            if (mUnk_1a24 < 0) {
                mUnk_1a24 = 0;
            }
        }
    } else if (mUnk_1a1c == 1) {
        if (mUnk_1a20 <= 0) {
            mUnk_1a24 = 0x7f000;
            mUnk_1a1c = 0;
        } else if (mUnk_1a22 > 0) {
            mUnk_1a22 = mUnk_1a22 - 1;
        } else {
            mUnk_1a24 = mUnk_1a24 + (0x7f000 - mUnk_1a24) / mUnk_1a20;
            mUnk_1a20 = mUnk_1a20 - 1;
            if (mUnk_1a24 > 0x7f000) {
                mUnk_1a24 = 0x7f000;
            }
        }
    } else if (mUnk_1a1c == 3) {
        if (mUnk_1a20 <= 0) {
            mUnk_1a24 = 0x3f000;
            mUnk_1a1c = 0;
        } else if (mUnk_1a22 > 0) {
            mUnk_1a22 = mUnk_1a22 - 1;
        } else {
            mUnk_1a24 = mUnk_1a24 + (0x3f000 - mUnk_1a24) / mUnk_1a20;
            mUnk_1a20 = mUnk_1a20 - 1;
            if (mUnk_1a24 < 0) {
                mUnk_1a24 = 0;
            } else if (mUnk_1a24 > 0x7f000) {
                mUnk_1a24 = 0x7f000;
            }
        }
    }
    s32 r = mUnk_036c.mUnk_04;
    s32 b = mUnk_1a7c[4].mUnk_06;
    s32 v;
    if (b <= 0) {
        v = mUnk_1a24 >> 12;
    } else {
        v = (mUnk_1a24 * (30 - b) / 30) >> 12;
    }
    if (v < 0) {
        v = 0;
    } else if (v > 127) {
        v = 127;
    }
    if (r != v) {
        func_02058888(&mUnk_036c, v);
    }
}
