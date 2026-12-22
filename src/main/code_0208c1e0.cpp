#include "main/code_0208c1e0.h"
#include "main/code_02074ad4.h"
#include "main/code_02088c34.h"
#include "main/code_0200140c.h"
#include "main/code_02006e80.h"
#include "main/code_020200cc.h"
#include "main/code_02020470.h"
#include "main/code_02065c30.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c2e0.h"
#include "main/code_0207107c.h"
#include "main/code_0208e8bc.h"
#include "main/code_020179d8.h"
#include "main/code_02017b34.h"
#include "main/code_02016f20.h"
#include "main/code_020901d4.h"
#include "main/code_02001af4.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e938.h"
#include "main/code_0208ee74.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_02096248.h"
#include "registers.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0206facc.h"
#include "main/code_02077398.h"
#include "main/code_0201dba4.h"
#include "main/code_02047c6c.h"
#include "main/code_02097ef0.h"
#include "main/code_02098a3c.h"
#include "main/code_020756c4.h"
#include "main/code_02085d20.h"
#include "main/code_0208acc4.h"
#include "main/code_0208eb20.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_0208c1e0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208c1e0_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

MenuMiniMapBase::~MenuMiniMapBase() {
    s32 i;
    if (mUnk_57a8 != 0) {
        func_020b20b0(mUnk_57a8);
    }
    if (mUnk_57ac != 0) {
        func_020b20b0(mUnk_57ac);
    }
    if (mUnk_57b0 != 0) {
        func_020b20b0(mUnk_57b0);
    }
    if (mUnk_57b4 != 0) {
        func_020b20b0(mUnk_57b4);
    }
    for (i = 0; i < 21; i++) {
        if (mUnk_5860[i] != 0) {
            if (mUnk_5860[i] != 0) {
                ((Unk020f4724C *) mUnk_5860[i])->vfunc_1();
            }
            mUnk_5860[i] = 0;
        }
    }
    for (i = 0; i < 30; i++) {
        if (mUnk_58b4[i] != 0) {
            if (mUnk_58b4[i] != 0) {
                ((Unk020f4724C *) mUnk_58b4[i])->vfunc_1();
            }
            mUnk_58b4[i] = 0;
        }
    }
    if (mUnk_5858 != 0) {
        func_020b20b0(mUnk_5858);
    }
    if (mUnk_585c != 0) {
        func_020b20b0(mUnk_585c);
    }
    func_020b66c8(data_020f5008, 129, 0, 0);
    if (func_02098a3c(data_020f4754, mUnk_59a4) != 0) {
        MessageWindow *p = mUnk_59a4;
        if (p != 0) {
            p->~MessageWindow();
            ::operator delete(p);
        }
    }
}

MenuMiniMapBase::MenuMiniMapBase(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_57a8(0), mUnk_57ac(0), mUnk_57b0(0), mUnk_57b4(0), mUnk_57b8(0), mUnk_57e0(0),
      mUnk_5808(0), mUnk_5830(0), mUnk_592c(0, 4), mUnk_599c(-1), mUnk_59a0(-1), mUnk_59a8(0), mUnk_59ac(0),
      mUnk_59b0(0), mUnk_59b1(1) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, "menubg/menu_radarmes.dat");
    mUnk_57ac = func_020b20e8(func_0208c1e0_inline(&d, 1));
    func_020b44a0(&d, mUnk_57ac, 0);
    DC_FlushRange(mUnk_57ac, func_020b4554(&d));
    func_020b5148(&c, mUnk_57ac, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radarmesDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_57e0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_57e0, OFFSET_PTR(void, this, 0x37a8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_57e0, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_57e0, e, 4, 0, 0);
    func_020b45b8(&d, "menubg/menu_radar.dat");
    mUnk_57b0 = func_020b20e8(func_0208c1e0_inline(&d, 1));
    func_020b44a0(&d, mUnk_57b0, 0);
    DC_FlushRange(mUnk_57b0, func_020b4554(&d));
    func_020b5148(&c, mUnk_57b0, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radarDesc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5808, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_5808, OFFSET_PTR(void, this, 0x3fa8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5808, 5, 0x3000, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_5808, e, 5, 0, 0);
    func_020b45b8(&d, "menubg/menu_radar1x1.dat");
    u32 f = func_020b4554(&d);
    func_020b45b8(&d, "menubg/menu_radar2x2.dat");
    if (f < func_020b4554(&d)) {
        f = func_020b4554(&d);
    }
    mUnk_57b4 = func_020b20e8(((f >> 2) + 1) << 2);
    func_020b44a0(&d, mUnk_57b4, 0);
    DC_FlushRange(mUnk_57b4, func_020b4554(&d));
    func_020b5148(&c, mUnk_57b4, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_radar2x2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_5830, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_5830, OFFSET_PTR(void, this, 0x4fa8));
    func_0202b5c8((Unk0202ba08 *) &mUnk_5830, 6, 0x1000, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_5830, e, 6, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    func_020200cc(this, 23);
    mUnk_5858 = 0;
    mUnk_585c = 0;
    {
        s32 i;
        for (i = 0; i < 21; i++) {
            mUnk_5860[i] = 0;
        }
        for (i = 0; i < 30; i++) {
            mUnk_58b4[i] = 0;
        }
    }
    func_0208b800(this);
    func_0208b708(this);
    *OFFSET_PTR(s32, this, 0x28) = 0;
    *OFFSET_PTR(s32, this, 0x2c) = 0;
    if (((signed char *) this)[0x31] == 29) {
        mUnk_59b0 = 1;
    }
    func_0208b920(this);
    func_02065c30(data_020f458c, 16);
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_0208c1e0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void MenuMiniMapFirst::func_v10(s32 a) {
    if (a == 15) {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, 128, 96, 30, 0);
    } else {
        func_0208ee58(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, 128, 96, 0, 0);
    }
    mUnk_08e0 = -1;
}

s32 func_0208c744(MenuMiniMapFirst *a, s32 b, s32 c) {
    if (func_0208e8bc(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870)) != 0) {
        u8 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, a, 0x870), b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_0870.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

s32 MenuMiniMapFirst::func_v9(s32 a, s32 b) {
    u8 r = func_0208ea70(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), a, b);
    if (r == 0) {
        return -1;
    }
    return r;
}

s32 MenuMiniMapFirst::func_v5() {
    return mUnk_08e4;
}

void MenuMiniMapFirst::func_v4() {
    mUnk_0014.mUnk_1f = 1;
    mUnk_08e4 = 1;
}

s32 MenuMiniMapFirst::func_v2() {
    s32 r;
    func_0208ea0c(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870));
    if (mUnk_08e4 == 0) {
        r = func_0208c744(this, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        switch (r) {
            case 14:
                mUnk_08e0 = 0;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mUnk_08e0 = 1;
                OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                func_0208e938(OFFSET_PTR(UnkStruct_0208eebc, this, 0x870), (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 1;
}

MenuMiniMapFirst::~MenuMiniMapFirst() {
    if (mUnk_0844 != 0) {
        func_020b20b0(mUnk_0844);
    }
}
