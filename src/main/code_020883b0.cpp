#include "main/code_020883b0.h"
#include "main/code_020899f4.h"
#include "main/code_02089a2c.h"
#include "main/code_02088c34.h"
#include "main/code_02073eb8.h"
#include "main/code_0201a5c8.h"
#include "main/code_02029e68.h"
#include "main/code_0202a088.h"
#include "main/code_020200cc.h"
#include "main/code_02048acc.h"
#include "main/code_0201c21c.h"
#include "main/code_02019218.h"
#include "registers.h"
#include "file_archive_access_7.h"
#include "main/code_0202b6cc.h"
#include "main/code_020147d4.h"
#include "main/code_02089174.h"
#include "main/code_02097b48.h"
#include "main/code_02098a3c.h"
#include "main/code_020756c4.h"
#include "main/code_02001afc.h"
#include "main/code_02001af4.h"
#include "main/code_02018fcc.h"
#include "main/code_02029ee4.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b708.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eb20.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

static inline u32 func_020883b0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_020883b0_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

MenuNoteBase::MenuNoteBase(s32 *a) : MenuBase(a), mUnk_0404(), mUnk_1c30(0), mUnk_1c58(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    u8 *q;
    s32 i;
    mUnk_1ce0[0] = 0;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, "menubg/menu_worldmap2.dat");
    mUnk_1c2c = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c2c, 0);
    DC_FlushRange(mUnk_1c2c, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c2c, func_020b4554(&d));
    mUnk_1c80 = (Unk0202ba08B *) func_020b4fb0(&c, "menu_worldmap2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_1c58, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1c58, OFFSET_PTR(u8, this, 0x1428));
    func_0202b5c8((Unk0202ba08 *) &mUnk_1c58, 6, 0x4c00, 0x100, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1c58, mUnk_1c80, 6, 0, 0);
    func_020b45b8(&d, "menubg/menu_worldmap.dat");
    mUnk_1c28 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c28, 0);
    DC_FlushRange(mUnk_1c28, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c28, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_worldmapDesc");
    *(u16 *) ((u8 *) e->mUnk_04 + 4) = 0xfa0;
    func_0202b6f4((Unk0202ba08 *) &mUnk_1c30, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_1c30, OFFSET_PTR(u8, this, 0x428));
    func_0202b5c8((Unk0202ba08 *) &mUnk_1c30, 5, 0x1400, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_1c30, e, 5, 0, 0);
    func_0208802c();
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    func_020b45b8(&d, "menu/icon_worldmap.dat");
    mUnk_1c84 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_1c84, 0);
    DC_FlushRange(mUnk_1c84, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c84, func_020b4554(&d));
    q = func_020b4f84(&c, 0);
    mUnk_1c88[0] = (UnkStruct_0208802cB *) new Obj(0x820);
    func_0202a088((Obj *) mUnk_1c88[0], (s32) q, 5, 1);
    func_02029f10(mUnk_1c88[0], data_020e95ac[0].mUnk_00, data_020e95ac[0].mUnk_02);
    func_0202a148(mUnk_1c88[0], 0);
    func_02029ee4((Obj *) mUnk_1c88[0], 1);
    func_02029f5c((Obj *) mUnk_1c88[0], 1);
    for (i = 1; i < 22; i++) {
        mUnk_1c88[i] = (UnkStruct_0208802cB *) new Obj(*(Obj *) mUnk_1c88[0]);
        if (i == 21) {
            Unk020f18ac *g = data_020f18ac;
            if (g->mUnk_56ec[g->mUnk_56e6[0]].mUnk_000 == 0) {
                func_0202a148(mUnk_1c88[i], 21);
            } else {
                func_0202a148(mUnk_1c88[i], 22);
            }
            s32 k = data_020e9074[data_020f44bc->mUnk_6f38[mUnk_0014.mUnk_00].mUnk_1c];
            func_02029f10(mUnk_1c88[i], data_020e95ac[k].mUnk_00, data_020e95ac[k].mUnk_02);
            func_02029f5c((Obj *) mUnk_1c88[i], 0);
        } else {
            func_0202a148(mUnk_1c88[i], i);
            func_02029f10(mUnk_1c88[i], data_020e95ac[i].mUnk_00, data_020e95ac[i].mUnk_02);
        }
    }
    for (i = 0; i < 29; i++) {
        s32 k = data_020e9074[i];
        if (func_02029e68((Obj *) mUnk_1c88[k]) == 1) {
            if (func_0201a5c8(data_020f18b0, 0x41000000, i) != 0) {
                func_02029f5c((Obj *) mUnk_1c88[k], 0);
            }
        }
    }
    func_020200cc(this, 30);
    func_0208cc78((MenuClearChecker *) this, 10);
    if (func_020883b0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuPlayerNoMenu::MenuPlayerNoMenu(s32 *a) : MenuPlayerSub(a), mUnk_4d18(0), mUnk_4d1c(0), mUnk_4d44(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020eb550);
    mUnk_4d18 = func_020b20e8(func_020883b0_inline(&d, 1));
    func_020b44a0(&d, mUnk_4d18, 0);
    DC_FlushRange(mUnk_4d18, func_020b4554(&d));
    func_020b5148(&c, mUnk_4d18, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, data_020eb568);
    func_0202b6f4((Unk0202ba08 *) &mUnk_4d1c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_4d1c, OFFSET_PTR(u8, this, 0x4516));
    func_0202b5c8((Unk0202ba08 *) &mUnk_4d1c, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_4d1c, e, 1, 0, 0);
    func_0208a028(this);
    func_02089a2c(this, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a, 8);
    if (func_020883b0_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

MenuPlayerNoMenu::~MenuPlayerNoMenu() {
    if (mUnk_4d18 != 0) {
        func_020b20b0(mUnk_4d18);
    }
}

s32 MenuPlayerNoMenu::func_v2() {
    if (mUnk_4d44 == 0) {
        func_020899f4(this);
        func_0208cc78((MenuClearChecker *) this, 10);
        mUnk_4d44 = 1;
    } else {
        func_0208a04c(this);
    }
    return 4;
}

void MenuPlayerNoMenu::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02089a0c(this);
}

s32 MenuPlayerNoMenu::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            return 1;
        }
    }
    return 0;
}

u8 func_02088990(MenuPlayer *a, s32 b, s32 c) {
    u8 r;
    if (func_0208e8bc(&a->mUnk_4d4c) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(&a->mUnk_4d4c, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_4d4c.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

void func_02088a1c(MenuPlayer *a) {
    Unk020f18ac *g;
    u8 r4 = 0;
    if (a->mUnk_0014.mUnk_21 != 0) {
        r4 = 20;
    }
    if (func_0201c21c(data_020f18b8, 0x10006a) != 2) {
        if (data_020f18c8->vfunc_107() == 0) {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 1, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 2, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        } else {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 3, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 4, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        }
    } else {
        if (data_020f18c8->vfunc_107() == 0) {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 5, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 6, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        } else {
            g = data_020f18ac;
            if (func_02018fcc(g->mUnk_56ec + g->mUnk_56e6[0]) == 0x1000) {
                func_0208ee58(&a->mUnk_4d4c, 7, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            } else {
                func_0208ee58(&a->mUnk_4d4c, 8, a->mUnk_0014.mUnk_04, a->mUnk_0014.mUnk_06, 0, r4);
            }
        }
    }
}

void MenuPlayer::func_v4() {
    func_0208cca4(this, 0, 1, 10, 0);
    func_02089a0c(this);
    func_0208e938(&mUnk_4d4c, 0, 6, 6, 2, 10, 5);
}

s32 MenuPlayer::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            if (func_0208e8e8(&mUnk_4d4c) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
