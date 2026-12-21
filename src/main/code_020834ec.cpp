#include "main/code_020834ec.h"
#include "main/code_02084888.h"
#include "main/code_02080a50.h"
#include "main/code_02074ad4.h"
#include "main/code_020899f4.h"
#include "main/code_02001af4.h"
#include "main/code_02006e80.h"
#include "main/code_020200cc.h"
#include "main/code_020203f8.h"
#include "main/code_02020470.h"
#include "main/code_02065c30.h"
#include "main/code_0207018c.h"
#include "main/code_020701e4.h"
#include "main/code_0207dae0.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e6f4.h"
#include "main/code_0208e938.h"
#include "main/code_0208e140.h"
#include "main/code_0208e074.h"
#include "main/code_0208fcd0.h"
#include "main/code_020878ac.h"
#include "main/code_02089a2c.h"
#include "main/code_0201d5c4.h"
#include "main/code_02019208.h"
#include "main/code_02019218.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c2e0.h"
#include "main/code_0202a088.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_02096248.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_020346f0.h"
#include "registers.h"
#include "code_020c1f28.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_02017a30.h"
#include "main/code_0207890c.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_0206facc.h"
#include "main/code_02081f78.h"
#include "main/code_02001afc.h"
#include "main/code_0208eb20.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_020834ec_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020834ec_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

UnkStruct_0208339c::UnkStruct_0208339c(const Unk020737c8D &a, s32 b, s32 c)
    : UnkStruct_020837b4(a), mUnk_5fc0(0), mUnk_5fc4(0), mUnk_5fe8(b), mUnk_5fec(c), mUnk_5ff0(0, 2), mUnk_6060(0, 1),
      mUnk_60d0(-1), mUnk_60d4(-1), mUnk_60d8(0), mUnk_60dc(0), mUnk_60e0(214), mUnk_60e4(236), mUnk_60e8(0x100),
      mUnk_60ec(1), mUnk_60ed(0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mUnk_5fdc[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mUnk_5fc8[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v27();
    if (mUnk_5fe8 != 16) {
        func_02081e50(this);
    }
    func_v31();
    func_v32();
    func_0208e818(&mUnk_5164, data_020ea990.mUnk_48);
    func_02029f10(&mUnk_5164.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    func_02029f5c(&mUnk_5164.mUnk_0e00, 0);
    if (mUnk_5fe8 == 13) {
        data_020f18c8->vfunc_88(0, 0);
    }
    if (mUnk_5fe8 == 16) {
        func_v10(12);
    }
    func_02065ccc(data_020f458c, 16);
    func_0208cc78((UnkStruct_02074ad4 *) this, 10);
    mUnk_5fbc = 0;
}

s32 UnkStruct_020837b4::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
}

void UnkStruct_020837b4::func_v10(s32 a) {
    if (a == 15) {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 30, 0);
    } else {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 0, 0);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
}

s32 UnkStruct_020837b4::func_v9(s32 a, s32 b) {
    s32 r = func_0208ea70(&mUnk_50d8, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

s32 UnkStruct_020837b4::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0) {
        return 1;
    }
    return 0;
}

void UnkStruct_020837b4::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

void UnkStruct_020837b4::func_v2() {
    if (mUnk_5fbc == 1) {
        func_v28();
        func_v29();
        func_02065c30(data_020f458c, 16);
        mUnk_5fbc = 0;
    }
    func_0208ea0c(&mUnk_50d8);
    func_0208e6f4(&mUnk_5164);
    func_v30();
    func_v26();
}

UnkStruct_020837b4::~UnkStruct_020837b4() {
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (mUnk_5028 != 0) {
        func_020b20b0(mUnk_5028);
    }
    if (mUnk_502c != 0) {
        func_020b20b0(mUnk_502c);
    }
    if (mUnk_5030 != 0) {
        func_020b20b0(mUnk_5030);
    }
    if (mUnk_5034 != 0) {
        func_020b20b0(mUnk_5034);
    }
}

UnkStruct_020837b4::UnkStruct_020837b4(const Unk020737c8D &a)
    : UnkStruct_02071058(a), mUnk_5028(0), mUnk_502c(0), mUnk_5030(0), mUnk_5034(0), mUnk_5038(0), mUnk_5060(0),
      mUnk_5088(0), mUnk_50b0(0), mUnk_50d8(0, 6), mUnk_5148(-1), mUnk_5fbc(1), mUnk_5fbd(0) {
    func_020200cc(this, 23);
    func_0208cc78((UnkStruct_02074ad4 *) this, 10);
}

s32 func_02083bac(Unk02083c0c *a, s32 b) {
    s32 i;
    for (i = 0; i < 47; i++) {
        Unk0207e554B *e = &a->mUnk_08[i];
        if (b == e->mUnk_00) {
            return i;
        }
        if (b == e->mUnk_02 && e->mUnk_02 != 0) {
            return i;
        }
    }
    return -1;
}

s32 func_02083be0(Unk02083c0c *a, s32 b) {
    s32 i;
    for (i = 0; i < 214; i++) {
        if (b == a->mUnk_04[i].mUnk_02) {
            return i;
        }
    }
    return -1;
}

BOOL func_02083c0c(Unk02083c0c *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    s32 i;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (a->mUnk_00 == 0) {
        a->mUnk_00 = func_020b20e8(0x1880);
    }
    if (b == 10 || b == 11) {
        if (a->mUnk_04 == 0 || a->mUnk_14 == 0) {
            a->mUnk_14 = 1;
            func_020b45b8(&d, data_020eb340);
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_04 = (Unk0207e554C *) func_020b4fb0(&c, data_020eb35c);
            a->mUnk_0c = 0;
            a->mUnk_10 = 0;
            for (i = 1; i < 214; i++) {
                if (func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_04[i].mUnk_02) == 1) {
                    a->mUnk_0c++;
                }
                if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_04[i].mUnk_02) == 1) {
                    a->mUnk_10++;
                    a->mUnk_0c++;
                }
            }
            if (func_020834ec_inline(&d) != 0) {
                FS_CloseFile(&d);
            }
            return 1;
        }
    }
    if (b == 12) {
        if (a->mUnk_08 == 0 || a->mUnk_14 == 1) {
            a->mUnk_14 = 0;
            func_020b45b8(&d, data_020eb36c);
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_08 = (Unk0207e554B *) func_020b4fb0(&c, data_020eb388);
            a->mUnk_0c = 0;
            a->mUnk_10 = 0;
            for (i = 1; i < 47; i++) {
                if (func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_08[i].mUnk_00) == 1) {
                    a->mUnk_0c++;
                }
                if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_08[i].mUnk_00) == 1) {
                    a->mUnk_10++;
                }
            }
            if (func_020834ec_inline(&d) != 0) {
                FS_CloseFile(&d);
            }
            return 1;
        }
    }
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
    return 0;
}

Unk02083c0c::~Unk02083c0c() {
    if (mUnk_00 != 0) {
        func_020b20b0(mUnk_00);
    }
}

void UnkStruct_0206ffec::func_02083e1c() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb398);
    mUnk_6fd8 = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fd8, 0);
    DC_FlushRange(mUnk_6fd8, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fd8, func_020b4554(&d));
    mUnk_7030 = func_020b4fb0(&c, data_020eb3b0);
    ((Unk0202ba08B *) mUnk_7030)->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fe0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fe0, OFFSET_PTR(void, this, 0x57d8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fe0, mUnk_7058, 0x1000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fe0, (Unk0202ba08B *) mUnk_7030, mUnk_7058, 0, 0);
    func_020b45b8(&d, data_020eb3c4);
    mUnk_6fdc = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fdc, 0);
    DC_FlushRange(mUnk_6fdc, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fdc, func_020b4554(&d));
    mUnk_7034 = (s32) func_020b4fb0(&c, data_020eb3dc);
    func_0202b6f4((Unk0202ba08 *) &mUnk_7008, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_7008, OFFSET_PTR(void, this, 0x5fd8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_7008, mUnk_7059, 0x2200, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_7008, (Unk0202ba08B *) mUnk_7034, mUnk_7059, 0, 0);
    func_02084e0c();
    func_020845f4();
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

s32 UnkStruct_0206ffec::func_v26() {
    switch (mUnk_705b) {
        case 0:
            func_02084af8();
            func_0208cc78((UnkStruct_02074ad4 *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

UnkStruct_0206ffec::UnkStruct_0206ffec(s32 *a) : UnkStruct_02085060(a) {
    func_020200cc(this, 26);
    mUnk_7058 = 5;
    mUnk_7059 = 7;
    mUnk_705a = 32;
    mUnk_7060 = 30;
    func_02083e1c();
}

void UnkStruct_02084328::func_0208405c() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb398);
    mUnk_6fd8 = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fd8, 0);
    DC_FlushRange(mUnk_6fd8, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fd8, func_020b4554(&d));
    mUnk_7030 = func_020b4fb0(&c, data_020eb3b0);
    ((Unk0202ba08B *) mUnk_7030)->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fe0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fe0, OFFSET_PTR(void, this, 0x57d8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fe0, mUnk_7058, 0x1000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fe0, (Unk0202ba08B *) mUnk_7030, mUnk_7058, 0, 0);
    func_0201d5c4(&(UnkStruct_0201d69c &) *this);
    func_02084e0c();
    func_020845f4();
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

s32 UnkStruct_02084328::func_v26() {
    func_0208a04c(this);
    switch (mUnk_705b) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            GX_SetGraphicsMode(1, 3, 1);
            func_0208405c();
            mUnk_705b = 3;
            break;
        case 3:
            func_02084af8();
            func_0208cc78((UnkStruct_02074ad4 *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

void UnkStruct_02084328::func_v28() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
}

void UnkStruct_02084328::func_v27() {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&d, data_020eb3c4);
    mUnk_6fdc = func_020b20e8(func_020834ec_inline2(&d, 1));
    func_020b44a0(&d, mUnk_6fdc, 0);
    DC_FlushRange(mUnk_6fdc, func_020b4554(&d));
    func_020b5148(&c, mUnk_6fdc, func_020b4554(&d));
    mUnk_7034 = (s32) func_020b4fb0(&c, data_020eb3dc);
    func_0202b6f4((Unk0202ba08 *) &mUnk_7008, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_7008, OFFSET_PTR(void, this, 0x5fd8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_7008, mUnk_7059, 0x2200, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_7008, (Unk0202ba08B *) mUnk_7034, mUnk_7059, 0, 0);
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

UnkStruct_02084328::~UnkStruct_02084328() {
    func_020b66c8(data_020f5008, 96, 0, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e7f8(0, 1);
    func_0201d5a8(*this);
}

UnkStruct_02084328::UnkStruct_02084328(s32 *a) : UnkStruct_02085060(a) {
    func_0201d5e0(*this, 2);
    mUnk_7060 = 3;
    mUnk_7058 = 1;
    mUnk_7059 = 2;
    mUnk_705a = 0;
    ((UnkStruct_0201ea2c *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0208a028(this);
    func_020899f4((UnkStruct_0208a0b4 *) this);
    func_02089a2c(this, 24, -32, 8);
}

s32 UnkStruct_02085060::func_v9(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        for (i = 0; i < 5; i++) {
            if (func_0208fd3c((Unk0208fc40 *) mUnk_7044[i], a, b) != 0) {
                return i;
            }
        }
    }
    return -1;
}

void func_020845ac(UnkStruct_02085060 *a, s32 b, s32 c) {
    if (c != 0) {
        func_0208df44(a->mUnk_7044[b], 2, 2, 3, 1, 1);
    } else {
        func_0208df3c(a->mUnk_7044[b], 0);
        func_0208df2c(a->mUnk_7044[b]);
        func_0208df34(a->mUnk_7044[b], 0);
    }
}

void UnkStruct_02085060::func_020845f4() {
    Unk020b4f84 c;
    FSFile d;
    s32 i;
    u8 e = 1;
    s32 f = 1;
    s32 g = -2;
    s32 h = 1;
    s32 j = 1;
    s32 k = 0;
    Unk0208fc40 **q;
    Unk0208fc40 *p;
    u8 *r;
    u8 v;
    if (mUnk_7038 == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, data_020eb3ec);
        mUnk_7038 = func_020b20e8(func_020834ec_inline2(&d, 1));
        func_020b44a0(&d, mUnk_7038, 0);
        DC_FlushRange(mUnk_7038, func_020b4554(&d));
        func_020b5148(&c, mUnk_7038, func_020b4554(&d));
        r = func_020b4f84(&c, 0);
        p = (Unk0208fc40 *) func_020b2118(0xa4);
        if (p != 0) {
            func_0208e698(p, mUnk_705a | 0x800);
            *OFFSET_PTR(s32, p, 0x80) = 0;
        }
        q = &mUnk_7044[0];
        *q = p;
        func_0208e074(*q, (s32) r, 2, 2, 4, 1, 0);
        func_0208e020(*q, 0);
        func_0208e160(*q, 3);
        func_0208e140((Unk0208fc40 *) *q, 102, 56);
        func_0208df64(*q, 2, 2, 10);
        func_0208fdb4((Unk0208fc40 *) *q, 1, -2, -2, 34, 18);
        i = 1;
        *OFFSET_PTR(u8, *q, 0x69) = i;
        for (; i < 5; i++) {
            p = (Unk0208fc40 *) func_020b2118(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_7044[0]);
                *OFFSET_PTR(s32, p, 0x80) = 0;
            }
            mUnk_7044[i] = p;
            q = &mUnk_7044[i];
            func_0208e020(*q, 0);
            if (i < 3) {
                func_0208e160(*q, i + 3);
            } else {
                func_0208e160(*q, i + 5);
            }
            *OFFSET_PTR(u8, *q, 0x69) = e;
            if (i < 3) {
                func_0208df64(*q, 2, 2, 10);
                func_0208e140((Unk0208fc40 *) *q, i * 45 + 102, 56);
                func_0208fdb4((Unk0208fc40 *) *q, f, g, g, 34, 18);
            } else {
                func_0208df64(*q, 2, 2, 11);
                if (i == 3) {
                    func_0208e140((Unk0208fc40 *) *q, 102, 90);
                    func_0208fdb4((Unk0208fc40 *) *q, h, g, g, 66, 18);
                } else if (i == 4) {
                    func_0208e140((Unk0208fc40 *) *q, 170, 120);
                    func_0208fdb4((Unk0208fc40 *) *q, j, g, g, 66, 18);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            mUnk_703c[i] = new ((void *) func_020b2118(0x4c)) Unk020295fc(*(Unk020295fc *) mUnk_7044[0]);
            func_02029f5c((Unk020295fc *) mUnk_703c[i], k);
            func_0202a148(mUnk_703c[i], i * 2);
            func_02029f10((Unk020295fc *) mUnk_703c[i], 21, i * 34 + 59);
        }
        func_02084888();
        if (func_020834ec_inline(&d) != 0) {
            FS_CloseFile(&d);
        }
    }
    v = data_020f18ac->mUnk_0000;
    for (i = 0; i < 5; i++) {
        if (i == v) {
            func_020845ac(this, i, 1);
        } else {
            func_020845ac(this, i, 0);
        }
    }
}

#pragma thumb off

#pragma thumb on
