#include "main/code_0207f60c.h"
#include "main/code_020834ec.h"
#include "main/code_02084888.h"
#include "main/code_02080a50.h"
#include "main/code_02073eb8.h"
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
#include "main/code_0208c954.h"
#include "main/code_020194b0.h"
#include "main/code_0208f75c.h"
#include "main/code_0208f830.h"
#include "main/code_0208f878.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_0207932c.h"
#include "main/code_020701d0.h"
#include "main/code_0208cc4c.h"
#include "main/code_0208eac8.h"
#include "main/code_0208f724.h"
#include "main/code_0208f7d4.h"
#include "main/code_020901d4.h"
#include "main/code_02090248.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020965c8.h"
#include "main/code_02096610.h"
#include "main/code_02022808.h"
#include "main/code_020756c4.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "main/code_020295fc.h"
#include "main/code_020964f8.h"
#include "main/code_02078df0.h"
#include "code_020c5034.h"
#include "main/code_02090c28.h"

#pragma thumb on

static inline s32 func_020834ec_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020834ec_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

MenuPokemon::MenuPokemon(const Unk020737c8D &a, s32 b, s32 c)
    : MenuPokemonBase(a), mUnk_5fc0(0), mUnk_5fc4(0), mUnk_5fe8(b), mUnk_5fec(c), mUnk_5ff0(0, 2), mUnk_6060(0, 1),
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
    func_0208cc78((MenuClearChecker *) this, 10);
    mUnk_5fbc = 0;
}

void MenuPokemonBase::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
}

void MenuPokemonBase::func_v10(s32 a) {
    if (a == 15) {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 30, 0);
    } else {
        func_0208ee58(&mUnk_50d8, a, 128, 96, 0, 0);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
}

s32 MenuPokemonBase::func_v9(s32 a, s32 b) {
    s32 r = func_0208ea70(&mUnk_50d8, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

s32 MenuPokemonBase::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0) {
        return 1;
    }
    return 0;
}

void MenuPokemonBase::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

void MenuPokemonBase::func_v2() {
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

MenuPokemonBase::~MenuPokemonBase() {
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

MenuPokemonBase::MenuPokemonBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_5028(0), mUnk_502c(0), mUnk_5030(0), mUnk_5034(0), mUnk_5038(0), mUnk_5060(0), mUnk_5088(0),
      mUnk_50b0(0), mUnk_50d8(0, 6), mUnk_5148(-1), mUnk_5fbc(1), mUnk_5fbd(0) {
    func_020200cc(this, 23);
    func_0208cc78((MenuClearChecker *) this, 10);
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
            func_020b45b8(&d, "menu/pokemon_zukan_csv.dat");
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_04 = (Unk0207e554C *) func_020b4fb0(&c, "pokemon_zukan");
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
            func_020b45b8(&d, "menu/yakumono_zukan_csv.dat");
            func_020b44a0(&d, a->mUnk_00, 0);
            DC_FlushRange(a->mUnk_00, func_020b4554(&d));
            func_020b5148(&c, a->mUnk_00, func_020b4554(&d));
            a->mUnk_08 = (Unk0207e554B *) func_020b4fb0(&c, "yakumono_zukan");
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

void MenuSetUpSub::func_02083e1c() {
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

s32 MenuSetUpSub::func_v26() {
    switch (mUnk_705b) {
        case 0:
            func_02084af8();
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

MenuSetUpSub::MenuSetUpSub(s32 *a) : MenuSetUpBase(a) {
    func_020200cc(this, 26);
    mUnk_7058 = 5;
    mUnk_7059 = 7;
    mUnk_705a = 32;
    mUnk_7060 = 30;
    func_02083e1c();
}

void MenuSetUp::func_0208405c() {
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
    func_0201d5c4(&(BgHandle &) *this);
    func_02084e0c();
    func_020845f4();
    if (func_020834ec_inline(&d) != 0) {
        FS_CloseFile(&d);
    }
}

s32 MenuSetUp::func_v26() {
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
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_705b = 4;
            break;
        case 4:
            return func_02084ec4();
    }
    return 21;
}

void MenuSetUp::vfunc_3() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
}

void MenuSetUp::vfunc_2() {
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

MenuSetUp::~MenuSetUp() {
    func_020b66c8(data_020f5008, 96, 0, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 1);
    func_0201d5a8(*this);
}

MenuSetUp::MenuSetUp(s32 *a) : MenuSetUpBase(a) {
    func_0201d5e0(*this, 2);
    mUnk_7060 = 3;
    mUnk_7058 = 1;
    mUnk_7059 = 2;
    mUnk_705a = 0;
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0208a028(this);
    func_020899f4((MenuPlayerSub *) this);
    func_02089a2c(this, 24, -32, 8);
}

s32 MenuSetUpBase::func_v9(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        for (i = 0; i < 5; i++) {
            if (func_0208fd3c((CursorObjBase *) mUnk_7044[i], a, b) != 0) {
                return i;
            }
        }
    }
    return -1;
}

void func_020845ac(MenuSetUpBase *a, s32 b, s32 c) {
    if (c != 0) {
        func_0208df44(a->mUnk_7044[b], 2, 2, 3, 1, 1);
    } else {
        func_0208df3c(a->mUnk_7044[b], 0);
        func_0208df2c(a->mUnk_7044[b]);
        func_0208df34(a->mUnk_7044[b], 0);
    }
}

void MenuSetUpBase::func_020845f4() {
    Unk020b4f84 c;
    FSFile d;
    s32 i;
    u8 e = 1;
    s32 f = 1;
    s32 g = -2;
    s32 h = 1;
    s32 j = 1;
    s32 k = 0;
    CursorObjBase **q;
    CursorObjBase *p;
    u8 *r;
    u8 v;
    if (mUnk_7038 == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menu/icon_create.dat");
        mUnk_7038 = func_020b20e8(func_020834ec_inline2(&d, 1));
        func_020b44a0(&d, mUnk_7038, 0);
        DC_FlushRange(mUnk_7038, func_020b4554(&d));
        func_020b5148(&c, mUnk_7038, func_020b4554(&d));
        r = func_020b4f84(&c, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, mUnk_705a | 0x800);
            *OFFSET_PTR(s32, p, 0x80) = 0;
        }
        q = &mUnk_7044[0];
        *q = p;
        func_0208e074(*q, (s32) r, 2, 2, 4, 1, 0);
        func_0208e020(*q, 0);
        func_0208e160(*q, 3);
        func_0208e140((CursorObjBase *) *q, 102, 56);
        func_0208df64(*q, 2, 2, 10);
        func_0208fdb4((CursorObjBase *) *q, 1, -2, -2, 34, 18);
        i = 1;
        *OFFSET_PTR(u8, *q, 0x69) = i;
        for (; i < 5; i++) {
            p = (CursorObjBase *) ::operator new(0xa4);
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
                func_0208e140((CursorObjBase *) *q, i * 45 + 102, 56);
                func_0208fdb4((CursorObjBase *) *q, f, g, g, 34, 18);
            } else {
                func_0208df64(*q, 2, 2, 11);
                if (i == 3) {
                    func_0208e140((CursorObjBase *) *q, 102, 90);
                    func_0208fdb4((CursorObjBase *) *q, h, g, g, 66, 18);
                } else if (i == 4) {
                    func_0208e140((CursorObjBase *) *q, 170, 120);
                    func_0208fdb4((CursorObjBase *) *q, j, g, g, 66, 18);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            mUnk_703c[i] = new ((void *) ::operator new(0x4c)) Obj(*(Obj *) mUnk_7044[0]);
            func_02029f5c((Obj *) mUnk_703c[i], k);
            func_0202a148(mUnk_703c[i], i * 2);
            func_02029f10((Obj *) mUnk_703c[i], 21, i * 34 + 59);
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
#pragma thumb off

#pragma thumb on

static inline s32 func_02081f78_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02081f78_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline void func_02082234_inline(Unk020f4fd0 *g) {
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *r;
    FSFile f;
    s32 i;
    s32 n;
    s32 s;
    const char *u;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02081f78_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

void MenuPokemon::func_v32() {
    if (mUnk_60ed != 4) {
        func_02070578(data_020f4724, mUnk_60d8, 0);
    }
}

void MenuPokemon::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    u8 i;
    s32 j;
    s32 r;
    s32 n;
    s32 k;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8(func_02081f78_inline2(&f, 1));
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        mUnk_5fdc[0] = new Obj(32);
        func_0202a088(mUnk_5fdc[0], t, 4, 1);
        for (i = 1; i < 3; i++) {
            mUnk_5fdc[i] = new Obj(*mUnk_5fdc[0]);
        }
    }
    r = -1;
    if (mUnk_60dc != 0) {
        r = func_0208cc4c(this, data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08);
    }
    if (r != -1 && mUnk_0014.mUnk_20 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1) {
        n = func_0202c408(data_020f398c, mUnk_60dc);
        k = 0;
        for (j = 0; j < 3; j++) {
            if (j < n) {
                func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
                func_0202a148(mUnk_5fdc[j], r);
                func_02029eb4(mUnk_5fdc[j]);
                func_02029f5c(mUnk_5fdc[j], k);
            } else {
                func_02029f5c(mUnk_5fdc[j], 1);
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            func_02029f5c(mUnk_5fdc[j], 1);
        }
    }
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemon::func_v30() {
    Unk02082178A s;
    s32 i;
    u8 j;
    for (j = 0; j < 3; j++) {
        if (mUnk_5fdc[j] != 0) {
            func_02029f10(mUnk_5fdc[j], (j * 16 + 194) - mUnk_60e8, 88);
        }
    }
    if (mUnk_60d8 != 0) {
        i = func_02083be0(&mUnk_514c, mUnk_60d8);
        if (i != -1) {
            s = ((Unk02082178A *) mUnk_514c.mUnk_04)[i];
            func_020701d0(data_020f4724, (s.mUnk_00[5] + 67 - mUnk_60e8) & 0x1ff, s.mUnk_00[6] + 114);
        } else {
            func_020701d0(data_020f4724, (67 - mUnk_60e8) & 0x1ff, 114);
        }
    }
}

void MenuPokemon::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8(&mUnk_2804, t);
    r = func_0208cc18(this, 0, b);
    r = func_02090248(r, b, 0xd40015, 0);
    func_02090248(func_020901d4(r, b, func_0208cb18(this), 1, 0, 0), b, 0xd40016, 1);
    mUnk_2804.mUnk_0b = 80;
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 32;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    p = (u32 *) ((u32) this + 0x12c4);
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_60d8);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    func_020b20b0(b);
}

enum Unk0208339cA { Unk0208339cA_0 };
enum Unk0208339cB { Unk0208339cB_0 };

void MenuPokemon::func_v28() {
    u16 *b = (u16 *) func_020b20e8(200);
    s32 i = func_02083be0(&mUnk_514c, mUnk_60d8);
    u32 *p;
    u16 *t;
    s32 r;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 16, 2, OFFSET_PTR(u32, this, 0x44));
    g = data_020f4fd0;
    func_02082234_inline(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_020901d4(func_02090248(func_02090248(0, b, 0xd40073, 0), b, 0xd4007e, 0), b, i, 3, 1, 1);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x100);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40079);
    func_020965c8(&mUnk_2804, t);
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        Unk0208339cA k1 = (Unk0208339cA) mUnk_60dc;
        t = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[(s32) k1].mUnk_00->mUnk_02]);
        func_020965c8(&mUnk_2804, t);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x200);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40075);
    func_020965c8(&mUnk_2804, t);
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 ||
        mUnk_0014.mUnk_20 == 1) {
        mUnk_2804.mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    } else if (mUnk_60dc != 0 && data_020f398c->mUnk_00[mUnk_60dc].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        mUnk_2804.mUnk_0b = 75;
        t = func_02097f74(data_020f474c, 22, 0xd40056);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 16, 2, p + 0x300);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40076);
    func_020965c8(&mUnk_2804, t);
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_60d8) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        Unk0208339cB k2 = (Unk0208339cB) mUnk_60dc;
        func_02090248(0, b, data_020e9560[data_020f398c->mUnk_00[(s32) k2].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(&mUnk_2804, b);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
        func_020965c8(&mUnk_2804, t);
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    p = OFFSET_PTR(u32, this, 0x44);
    func_02096610(&mUnk_2804, 10, 2, p + 0x400);
    if (mUnk_0014.mUnk_20 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_60d8, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(b);
}

void MenuPokemon::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202b6cc *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, b, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb300);
    b->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202b6cc *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 64, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, b, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8(func_02081f78_inline2(&f, 1));
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202b6cc *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 128, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, b, 6, 0, 0);
    if (func_02081f78_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuPokemon::func_v26() {
    s32 i;
    func_0208ea0c(&mUnk_5ff0);
    func_0208ea0c(&mUnk_6060);
    func_02081c00(this);
    func_02081d50(this);
    if (mUnk_60e0 != 214) {
        switch (mUnk_60ec) {
            case 0:
                if (mUnk_60e0 != 0) {
                    func_02081bc8(this, 3);
                } else {
                    func_02081bc8(this, 2);
                }
                break;
            case 1:
                if (mUnk_60e0 != 0) {
                    mUnk_60d8 = mUnk_60e0;
                    mUnk_60dc = mUnk_60e4;
                    func_v28();
                    func_v29();
                    func_v31();
                    func_v32();
                    mUnk_60ec = 4;
                    mUnk_5164.mUnk_0e4c = 3;
                    mUnk_5164.mUnk_0e50 = 8;
                    mUnk_5164.mUnk_0e52 = 0;
                    func_02065c30(data_020f458c, 16);
                }
                mUnk_60e0 = 214;
                mUnk_60e4 = 236;
                break;
        }
    }
    switch (mUnk_60ed) {
        case 0:
            if (func_0202025c(this) != 0) {
                mUnk_60ed = 1;
            }
            break;
        case 1:
            i = -1;
            if (func_0208e8e8(&mUnk_5ff0)) {
                i = func_02081b3c(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (i) {
                    case 14:
                        mUnk_5148 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_5148 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&mUnk_5ff0, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                }
            } else {
                if (func_0208e8bc(&mUnk_50d8)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_50d8, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                        i = 24;
                        mUnk_0014.mUnk_22 = 1;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                        i = 24;
                    }
                    if (i != -1 && i == 24) {
                        mUnk_5148 = 8;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(32);
                        func_0208e938(&mUnk_50d8, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        if (mUnk_5fe8 == 16) {
                            mUnk_60ed = 4;
                            func_v4();
                        }
                    }
                }
                if (func_0208e8bc(&mUnk_6060)) {
                    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        i = func_0208ea70(&mUnk_6060, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                        switch (i) {
                            case 13:
                                mUnk_5148 = 6;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                break;
                            case 34:
                                mUnk_5148 = 0;
                                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                                func_0208e938(&mUnk_6060, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                func_v4();
                                mUnk_60ed = 4;
                                break;
                        }
                    }
                }
            }
            break;
        case 4:
            if (func_v5() != 0) {
                if (mUnk_5fe8 == 16) {
                    data_020f18c8->vfunc_80(0);
                }
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return mUnk_5fec;
            }
            break;
    }
    return mUnk_5fe8;
}

s32 MenuPokemon::func_v9(s32 a, s32 b) {
    if (func_0208e8e8(&mUnk_50d8)) {
        s32 r = func_0208ea70(&mUnk_50d8, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_5ff0)) {
        s32 r = func_0208ea70(&mUnk_5ff0, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mUnk_6060)) {
        s32 r = func_0208ea70(&mUnk_6060, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

void MenuPokemon::func_v11(s32 a, s32 b, s32 c) {
    switch (a) {
        case 12:
            func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mUnk_5ff0, 0, 6, 6, 2, 10, 5);
            break;
        case 13:
        case 18:
            func_0208e938(&mUnk_6060, 0, 6, 6, 2, 10, 5);
            break;
    }
}

static inline void func_02083114_inline(UnkStruct_0208eebc *p, s32 i, s32 x) {
    UnkStruct_0208802cD **t = &p->mUnk_48[i];
    UnkStruct_0208802cD *q = p->mUnk_48[i];
    if (q != 0 && q->mUnk_cc1 == 1) {
        q->mUnk_ca0 = 1;
    }
    if (*t != 0) {
        func_0208f7d4(*t, 8, 0);
    }
    if (*t != 0) {
        func_0208f878((Unk0208f878 *) *t, 0);
    }
    if (*t != 0) {
        func_0208f848((Unk0208f830 *) *t, 1);
    }
    if (*t != 0) {
        func_0208f724(*t, 0x100);
    }
    if (*t != 0) {
        func_0208f75c((Unk0208f75c *) *t, x, 0x1000, -0x800);
    }
}

void MenuPokemon::func_v10(s32 a) {
    s32 i;
    switch (a) {
        case 12:
            i = func_0208eac8(&mUnk_50d8, 24);
            if (i == -1) {
                func_0208ee58(&mUnk_50d8, 12, 0x116, -24, 0, 0);
            } else {
                func_02083114_inline(&mUnk_50d8, i, 0x2000);
            }
            mUnk_5148 = -1;
            break;
        case 15:
            func_0208ee58(&mUnk_5ff0, 15, 128, 96, 30, 0);
            mUnk_5148 = -1;
            break;
        case 13:
            i = func_0208eac8(&mUnk_6060, 13);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 13, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
        case 18:
            i = func_0208eac8(&mUnk_6060, 34);
            if (i == -1) {
                func_0208ee58(&mUnk_6060, 18, 128, 96, 0, 0);
            } else {
                func_02083114_inline(&mUnk_6060, i, 0x5000);
            }
            mUnk_5148 = -1;
            break;
    }
}

s32 MenuPokemon::func_v5() {
    return func_02020430(this);
}

void MenuPokemon::func_v4() {
    func_0208cca4(this, 0, 1, 20, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

MenuPokemon::~MenuPokemon() {
    s32 i;
    func_020b66c8(data_020f5008, 128, 0, 0);
    for (i = 0; i < 5; i++) {
        if (mUnk_5fc8[i] != 0) {
            if (mUnk_5fc8[i] != 0) {
                mUnk_5fc8[i]->vfunc_04();
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fdc[i] != 0) {
            if (mUnk_5fdc[i] != 0) {
                mUnk_5fdc[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
    if (mUnk_5fc4 != 0) {
        func_020b20b0(mUnk_5fc4);
    }
}
#pragma thumb off

#pragma thumb on

static inline s32 func_02080a50_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02080a50_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline void func_02080a50_inline3(Unk020f4fd0 *g) {
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    Unk02096248B *r;
    FSFile f;
    s32 i;
    s32 n;
    s32 s;
    const char *u;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_02080a50_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
}

enum Unk02081964A { Unk02081964A_0 };

void MenuPokemonTap::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 k = 0;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc4 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc4 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc4, 0);
        DC_FlushRange(mUnk_5fc4, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc4, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fcc[0] = new Obj(32);
        func_0202a088(mUnk_5fcc[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fcc[j] = new Obj(*mUnk_5fcc[0]);
        }
    }
    Unk02081964A h = (Unk02081964A) mUnk_5fe0;
    e = func_0208cc4c(this, data_020f398c->mUnk_00[h].mUnk_00->mUnk_2c->mUnk_08);
    if (e != -1 && mUnk_0014.mUnk_20 == 0 &&
        func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1) {
        n = func_0202c408(data_020f398c, mUnk_5fe0);
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fcc[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fcc[i], e);
                func_02029eb4(mUnk_5fcc[i]);
                func_02029f5c(mUnk_5fcc[i], k);
            } else {
                func_02029f5c(mUnk_5fcc[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fcc[i], 1);
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, "menu/icon_unknown.dat");
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc8 = new Obj(32);
        func_0202a088(mUnk_5fc8, (s32) q, 1, 1);
        func_02029eb4(mUnk_5fc8);
        func_02029ee4(mUnk_5fc8, 1);
        func_02029f10(mUnk_5fc8, 0, 210);
        func_02029f5c(mUnk_5fc8, 1);
    }
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonTap::func_v32() {
    if (mUnk_0014.mUnk_20 != 0) {
        func_0207018c(data_020f4724, 1);
        func_02029f5c(mUnk_5fc8, 0);
    } else {
        func_02070578(data_020f4724, mUnk_5fdc, 0);
        func_02029f5c(mUnk_5fc8, 1);
    }
}

void MenuPokemonTap::func_v29() {
    u16 *b = (u16 *) func_020b20e8(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 15, 2, &mUnk_11d0 + 0x3d);
    func_02096524(&mUnk_2804);
    t = func_02097f74(data_020f474c, 22, 0xd40014);
    func_020965c8(&mUnk_2804, t);
    r = func_0208cc18(this, 0, b);
    r = func_02090248(r, b, 0xd40015, 0);
    func_02090248(func_020901d4(r, b, func_0208cb18(this), 1, 0, 0), b, 0xd40016, 1);
    mUnk_2804.mUnk_0b = 80;
    func_020965c8(&mUnk_2804, b);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 32;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    p = &mUnk_11d0 + 0x3d;
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        t = func_02097f74(data_020f474c, 20, mUnk_5fdc);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    r = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) mUnk_2804.mUnk_04, q, r);
    func_020b20b0(b);
}

enum Unk02081964B { Unk02081964B_0 };

void MenuPokemonTap::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, mUnk_5fdc);
    Unk020f4fd0 *g;
    Unk02081964B k;
    u16 *t;
    s32 z;
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044);
    g = data_020f4fd0;
    func_02080a50_inline3(g);
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    z = func_02090248(0, r, 0xd40073, 0);
    if (mUnk_0014.mUnk_20 == 0) {
        func_020901d4(func_02090248(z, r, 0xd4007e, 0), r, e, 3, 1, 1);
    } else {
        func_02090248(z, r, 0xd40070, 1);
    }
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40079));
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        k = (Unk02081964B) mUnk_5fe0;
        func_020965c8(&mUnk_2804,
                      func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[k].mUnk_00->mUnk_02]));
    } else {
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40075));
    if (func_02019250((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 ||
        mUnk_0014.mUnk_20 == 1) {
        mUnk_2804.mUnk_0b = 75;
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    } else {
        k = (Unk02081964B) mUnk_5fe0;
        if (data_020f398c->mUnk_00[k].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            mUnk_2804.mUnk_0b = 75;
            func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40056));
        }
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40076));
    mUnk_2804.mUnk_0b = 75;
    if (func_02019218((Unk020194b0 *) ((u8 *) data_020f18ac + 0x56ec + data_020f18ac->mUnk_56e6[0] * 0x9f0),
                      mUnk_5fdc) == 1 &&
        mUnk_0014.mUnk_20 == 0) {
        k = (Unk02081964B) mUnk_5fe0;
        func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[k].mUnk_00->mUnk_30->mUnk_0c], 1);
        func_020965c8(&mUnk_2804, r);
    } else {
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 10, 2, (u32 *) &mUnk_0044 + 0x400);
    if (mUnk_0014.mUnk_20 == 0) {
        t = func_02098000(data_020f474c, (u16) mUnk_5fdc, 0);
    } else {
        t = func_02097f74(data_020f474c, 22, 0xd40070);
    }
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(r);
}

void MenuPokemonTap::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb300);
    ((Unk0202ba08B *) q)->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuPokemonTap::func_v26() {
    s32 r;
    switch (mUnk_5fe4) {
        case 0:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
            }
            break;
        case 1:
            if (func_0202025c(this) != 0) {
                if (func_0208e8e8(&mUnk_50d8) == 0) {
                    func_0208ee58(&mUnk_50d8, 15, *OFFSET_PTR(s16, this, 0x18), *OFFSET_PTR(s16, this, 0x1a), 30, 0);
                } else {
                    r = func_020807f4(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    switch (r) {
                        case 14:
                            mUnk_5148 = 0;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            data_020f18c8->vfunc_35(0);
                            data_020f4724->mUnk_2dc = 1;
                            mUnk_5fe4 = 2;
                            break;
                        case 15:
                            mUnk_5148 = 1;
                            OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                            func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                            func_0208cca4(this, 0, 1, 10, 0);
                            mUnk_5fe4 = 2;
                            break;
                    }
                }
            }
            break;
        case 2:
            if (func_0208e8e8(&mUnk_50d8) == 0) {
                mUnk_5fbd = 0;
                mUnk_5fe4 = 3;
            }
            break;
        case 3:
            if (func_v5() != 0) {
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return 2;
            }
            break;
    }
    return mUnk_5fd8;
}

void MenuPokemonTap::func_v11(s32 a, s32 b, s32 c) {
    func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    mUnk_5fe4 = 0;
}

void MenuPokemonTap::func_v10(s32 a) {
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
    mUnk_5148 = -1;
    mUnk_5fbd = 1;
    mUnk_5fe4 = 1;
}

s32 MenuPokemonTap::func_v5() {
    if (func_02020278(this) != 0 && func_02020430(this) != 0 && func_0208e8e8(&mUnk_50d8) == 0) {
        return 1;
    }
    return 0;
}

void MenuPokemonTap::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
    if (func_0208e8e8(&mUnk_50d8)) {
        func_0208e938(&mUnk_50d8, 0, 6, 6, 2, 10, 5);
    }
}

MenuPokemonTap::~MenuPokemonTap() {
    s32 i;
    if (mUnk_5fc8 != 0) {
        if (mUnk_5fc8 != 0) {
            mUnk_5fc8->vfunc_04();
        }
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5fcc[i] != 0) {
            if (mUnk_5fcc[i] != 0) {
                mUnk_5fcc[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
    if (mUnk_5fc4 != 0) {
        func_020b20b0(mUnk_5fc4);
    }
}

MenuPokemonTap::MenuPokemonTap(const Unk020737c8D &a, s32 b) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    mUnk_5fc4 = 0;
    mUnk_5fc8 = 0;
    mUnk_5fd8 = b;
    mUnk_5fdc = 0;
    mUnk_5fe0 = 0;
    mUnk_5fe4 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fcc[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v33();
    func_v34();
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), data_020ea990.mUnk_48);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

s32 func_02081b3c(MenuPokemon *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc(&a->mUnk_5ff0)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&a->mUnk_5ff0, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x605c) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void func_02081bc8(MenuPokemon *a, s32 b) {
    a->mUnk_60ec = b;
    a->mUnk_5164.mUnk_0e4c = 4;
    a->mUnk_5164.mUnk_0e50 = 8;
    a->mUnk_5164.mUnk_0e52 = 0;
    func_02065ccc(data_020f458c, 16);
}

void func_02081c00(MenuPokemon *a) {
    switch (a->mUnk_60ec) {
        case 3:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60d8 = a->mUnk_60e0;
                a->mUnk_60dc = a->mUnk_60e4;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->func_v28();
                a->func_v29();
                a->func_v31();
                a->func_v32();
                a->mUnk_60ec = 4;
                a->mUnk_5164.mUnk_0e4c = 3;
                a->mUnk_5164.mUnk_0e50 = 8;
                a->mUnk_5164.mUnk_0e52 = 0;
                func_02065c30(data_020f458c, 16);
            }
            break;
        case 4:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 < 0) {
                a->mUnk_60e8 = 0;
                a->mUnk_60ec = 0;
            }
            break;
        case 2:
            a->mUnk_60e8 -= 32;
            if (a->mUnk_60e8 <= 0) {
                a->mUnk_60e8 += 0x200;
            }
            if (a->mUnk_60e8 < 0x100) {
                a->mUnk_60e8 = 0x100;
                a->mUnk_60e0 = 214;
                a->mUnk_60e4 = 236;
                a->mUnk_60ec = 1;
            }
            break;
    }
    func_020b66c8(data_020f5008, 128, a->mUnk_60e8 & 0x1ff, 0);
}

void MenuPokemon::func_v20(s32 a, s32 b) {
    mUnk_60e4 = a;
    mUnk_60e0 = b;
}

void func_02081d50(MenuPokemon *a) {
    UnkStruct_020f18c8 *g;
    s32 t;
    s32 r;
    s32 z;
    s32 d;
    s32 m;
    if (a->mUnk_5fc8[0] != 0) {
        g = data_020f18c8;
        t = func_0208cb8c(a);
        r = t - g->vfunc_114(0);
        z = func_0208cb18(a);
        if (a->mUnk_60d0 != r) {
            a->mUnk_60d0 = r;
            d = r / 10;
            m = r % 10;
            if (d != 0) {
                func_02029f10(a->mUnk_5fc8[0], 7, 12);
                func_0202a148(a->mUnk_5fc8[0], d);
                func_02029f5c(a->mUnk_5fc8[0], 0);
            } else {
                func_02029f5c(a->mUnk_5fc8[0], 1);
            }
            func_02029f10(a->mUnk_5fc8[1], 19, 12);
            func_0202a148(a->mUnk_5fc8[1], m);
            if (r > z) {
                a->mUnk_5fc8[0]->mUnk_2d = 1;
                a->mUnk_5fc8[1]->mUnk_2d = 1;
            } else {
                a->mUnk_5fc8[0]->mUnk_2d = 0;
                a->mUnk_5fc8[1]->mUnk_2d = 0;
            }
        }
        if (a->mUnk_60d4 != z) {
            a->mUnk_60d4 = z;
            func_02029f10(a->mUnk_5fc8[2], 39, 32);
            func_0202a148(a->mUnk_5fc8[2], z);
        }
    }
}

void func_02081e50(MenuPokemon *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 t;
    s32 m = 1;
    u8 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_5fc0 == 0) {
        func_020b45b8(&f, "menu/icon_release.dat");
        a->mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, a->mUnk_5fc0, 0);
        DC_FlushRange(a->mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_5fc0, func_020b4554(&f));
        t = (s32) func_020b4f84(&u, 0);
        a->mUnk_5fc8[0] = new Obj(0);
        func_0202a088(a->mUnk_5fc8[0], t, 2, 1);
        func_02029f5c(a->mUnk_5fc8[0], 0);
        for (i = 1; i < 5; i++) {
            a->mUnk_5fc8[i] = new Obj(*a->mUnk_5fc8[0]);
        }
    }
    func_02081d50(a);
    func_02029f10(a->mUnk_5fc8[3], 29, 23);
    func_0202a148(a->mUnk_5fc8[3], 10);
    func_02029f10(a->mUnk_5fc8[4], 59, 37);
    func_0202a148(a->mUnk_5fc8[4], 11);
    if (func_02080a50_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off

#pragma thumb on

inline void *operator new(unsigned long a, Unk02096248B *b) {
    return b;
}

static inline s32 func_0207f60c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207f60c_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0207f60c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

enum Unk0207fbd0A { Unk0207fbd0A_0 };
enum Unk0207fbd0B { Unk0207fbd0B_0 };
enum Unk0207fbd0C { Unk0207fbd0C_0 };

void MenuYakumono::func_v28() {
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 14, 4, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 1, 14, 15);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    Unk0207fbd0A t = (Unk0207fbd0A) mUnk_2804.mUnk_08;
    u32 w = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1560;
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, w, (u16) t);
    func_02096610(&mUnk_2804, 13, 2, (u32 *) &mUnk_0044 + 0x1c0);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    Unk0207fbd0C k = (Unk0207fbd0C) *OFFSET_PTR(s32, this, 0x20);
    func_02096594(&mUnk_2804, func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[(s32) k].mUnk_04));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    Unk0207fbd0B t2 = (Unk0207fbd0B) mUnk_2804.mUnk_08;
    u32 w2 = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5088)) + 0x1c60;
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, w2, (u16) t2);
}

void MenuYakumono::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb170);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, "menu_yakuDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuYakumono::func_v26() {
    s32 r;
    if (func_0208e8e8(&mUnk_50d8)) {
        r = func_0207efd0(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (r) {
            case 14:
                mUnk_5148 = 0;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(36);
                func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mUnk_5148 = 1;
                OFFSET_PTR(Unk02022808G, this, 4)->vfunc_08(37);
                func_0208e938(&mUnk_50d8, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    } else {
        mUnk_5fbd = 0;
    }
    return 19;
}

MenuYakumono::~MenuYakumono() {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (mUnk_5fc4[i] != 0) {
            if (mUnk_5fc4[i] != 0) {
                mUnk_5fc4[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

MenuYakumono::MenuYakumono(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 12; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 12);
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), data_020ea990.mUnk_48);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

enum Unk020806b0A { Unk020806b0A_0 };

void MenuPokemonNewEntry::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new ((Unk02096248B *) ::operator new(0x4c)) Obj(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        for (j = 1; j < 3; j++) {
            mUnk_5fc4[j] = new ((Unk02096248B *) ::operator new(0x4c)) Obj(*mUnk_5fc4[0]);
        }
    }
    Unk020806b0A k = (Unk020806b0A) *OFFSET_PTR(s32, this, 0x24);
    e = func_0208cc4c(this, data_020f398c->mUnk_00[(s32) k].mUnk_00->mUnk_2c->mUnk_08);
    i = 0;
    if (e != -1) {
        n = func_0202c408(data_020f398c, *OFFSET_PTR(s32, this, 0x24));
        for (i = 0; i < 3; i++) {
            if (i < n) {
                func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
                func_0202a148(mUnk_5fc4[i], e);
                func_02029eb4(mUnk_5fc4[i]);
                func_02029f5c(mUnk_5fc4[i], 0);
            } else {
                func_02029f5c(mUnk_5fc4[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_5fc4[i], 1);
        }
    }
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonNewEntry::func_v32() {
    func_02070578(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void MenuPokemonNewEntry::func_v30() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, this, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
}

void MenuPokemonNewEntry::func_v29() {
    u16 *r = (u16 *) func_020b20e8(200);
    u32 *w;
    u16 v;
    s32 q;
    u32 *p;
    func_02096610(&mUnk_2804, 15, 2, &mUnk_11d0 + 0x3d);
    func_02096608(&mUnk_2804, 2, 4, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, *OFFSET_PTR(s32, this, 0x515c), 3, 0, 1);
    mUnk_2804.mUnk_0b = 95;
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20;
    func_020b6674(data_020f5008, 111, (s32) w, q, v);
    p = &mUnk_11d0 + 0x3d;
    func_02096610(&mUnk_2804, 28, 5, p + 0xf0);
    u16 *t = func_02097f74(data_020f474c, 20, *OFFSET_PTR(s32, this, 0x20));
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096608(&mUnk_2804, 2, 4, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0;
    func_020b6674(data_020f5008, 111, (s32) w, q, v);
    func_020b20b0(r);
}

enum Unk0207f60cA { Unk0207f60cA_0 };

void MenuPokemonNewEntry::func_v28() {
    u16 *r = (u16 *) func_020b20e8(200);
    s32 e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    Unk020f4fd0 *g;
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044);
    g = func_0207f60c_inline2();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_020901d4(func_02090248(func_02090248(0, r, 0xd40073, 0), r, 0xd4007e, 0), r, e, 3, 1, 1);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0xfa0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x100);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40079));
    mUnk_2804.mUnk_0b = 75;
    Unk0207f60cA l = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    func_020965c8(&mUnk_2804,
                  func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[l].mUnk_00->mUnk_02]));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x13a0, mUnk_2804.mUnk_08);
    mUnk_2804.mUnk_00 &= ~2;
    func_02096608(&mUnk_2804, 2, 3, 1);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x200);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40075));
    Unk0207f60cA m = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    if (data_020f398c->mUnk_00[m].mUnk_00->mUnk_2c->mUnk_08 == 0) {
        mUnk_2804.mUnk_0b = 75;
        func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40056));
    }
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x17a0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 16, 2, (u32 *) &mUnk_0044 + 0x300);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, func_02097f74(data_020f474c, 22, 0xd40076));
    Unk0207f60cA n = (Unk0207f60cA) *OFFSET_PTR(s32, this, 0x24);
    func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[n].mUnk_00->mUnk_30->mUnk_0c], 1);
    mUnk_2804.mUnk_0b = 75;
    func_020965c8(&mUnk_2804, r);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1ba0, mUnk_2804.mUnk_08);
    func_02096610(&mUnk_2804, 10, 2, (u32 *) &mUnk_0044 + 0x400);
    func_02096524(&mUnk_2804);
    func_02096594(&mUnk_2804, func_02098000(data_020f474c, *OFFSET_PTR(s32, this, 0x20), 0));
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    func_020b6674(data_020f5008, 112, (s32) mUnk_2804.mUnk_04, 0x1fa0, mUnk_2804.mUnk_08);
    func_020b20b0(r);
}

void MenuPokemonNewEntry::func_v27() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_502c = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_502c, 0);
    DC_FlushRange(mUnk_502c, func_020b4554(&f));
    func_020b5148(&u, mUnk_502c, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4((Unk0202ba08 *) &mUnk_5060, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5060, OFFSET_PTR(void, this, 0x3028));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5060, 4, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5060, (Unk0202ba08B *) q, 4, 0, 0);
    func_020b45b8(&f, data_020eb158);
    mUnk_5030 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5030, 0);
    DC_FlushRange(mUnk_5030, func_020b4554(&f));
    func_020b5148(&u, mUnk_5030, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb300);
    ((Unk0202ba08B *) q)->mUnk_04->mUnk_04 = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_5088, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5088, OFFSET_PTR(void, this, 0x3828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5088, 5, 0x3c00, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5088, (Unk0202ba08B *) q, 5, 0, 0);
    func_020b45b8(&f, data_020eb2d8);
    mUnk_5034 = func_020b20e8((((func_020b4554(&f) >> 2) + 1) << 2) * m);
    func_020b44a0(&f, mUnk_5034, 0);
    DC_FlushRange(mUnk_5034, func_020b4554(&f));
    func_020b5148(&u, mUnk_5034, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_50b0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_50b0, OFFSET_PTR(void, this, 0x4828));
    func_0202b5c8((Unk0202ba08 *) &mUnk_50b0, 6, 0x400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_50b0, (Unk0202ba08B *) q, 6, 0, 0);
    if (func_0207f60c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuPokemonNewEntry::~MenuPokemonNewEntry() {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            if (mUnk_5fc4[i] != 0) {
                mUnk_5fc4[i]->vfunc_04();
            }
        }
    }
    if (mUnk_5fc0 != 0) {
        func_020b20b0(mUnk_5fc0);
    }
}

MenuPokemonNewEntry::MenuPokemonNewEntry(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mUnk_5fc0 = 0;
    for (i = 0; i < 3; i++) {
        mUnk_5fc4[i] = 0;
    }
    func_02083c0c(&mUnk_514c, 10);
    func_v27();
    func_v31();
    func_v32();
    func_0208e818(OFFSET_PTR(UnkStruct_0208e818, this, 0x5164), data_020ea990.mUnk_48);
    func_02029f10(OFFSET_PTR(void, this, 0x5f64), *OFFSET_PTR(s16, this, 0x1c), *OFFSET_PTR(s16, this, 0x1e));
    func_02029f5c(OFFSET_PTR(Obj, this, 0x5f64), 0);
    mUnk_5164.mUnk_0e4c = 3;
    mUnk_5164.mUnk_0e50 = 8;
    mUnk_5164.mUnk_0e52 = 0;
}

s32 func_020807f4(MenuPokemonTap *a, s32 b, s32 c) {
    s32 r;
    if (func_0208e8bc(&a->mUnk_50d8)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && *OFFSET_PTR(s32, a, 0x5144) == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                return 14;
            }
            if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void MenuPokemonTap::func_v34() {
    s32 v;
    if (mUnk_5fd8 == 14) {
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            v = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
        } else {
            v = 0;
        }
        mUnk_5fe0 = v;
    } else {
        mUnk_5fe0 = *OFFSET_PTR(s32, this, 0x24);
    }
}

void MenuPokemonTap::func_v33() {
    s32 n;
    s32 i;
    s32 k;
    func_0208c9d4(this, 0);
    if (mUnk_5fd8 == 14) {
        n = func_0201795c(data_020f18ac->mUnk_60dc);
        for (i = 0; i < n; i++) {
            if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
                k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
            } else {
                k = 0;
            }
            if (*OFFSET_PTR(s32, this, 0x20) == data_020f398c->mUnk_00[k].mUnk_00->mUnk_22) {
                break;
            }
            func_0208c9d4(this, 1);
        }
        if (func_0201795c(data_020f18ac->mUnk_60dc) != 0) {
            k = *OFFSET_PTR(s32, OFFSET_PTR(u8, data_020f18ac, mUnk_0040 * 0x68), 0x6134);
        } else {
            k = 0;
        }
        mUnk_5fdc = data_020f398c->mUnk_00[k].mUnk_00->mUnk_22;
    } else {
        mUnk_5fdc = *OFFSET_PTR(s32, this, 0x20);
    }
}

void MenuPokemonTap::func_v30() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fcc[i] != 0) {
            func_02029f10(mUnk_5fcc[i], i * 16 + 194, 88);
        }
    }
    e = func_02083be0(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207fe9cA *, this, 0x5150))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
    if (mUnk_5fc8 != 0) {
        func_02029f10(mUnk_5fc8, 65, 80);
    }
}
#pragma thumb off
