#include "main/code_02072d54.h"
#include "main/code_0208cca4.h"
#include "main/code_0207208c.h"
#include "main/code_0207dae0.h"
#include "main/code_0207107c.h"
#include "main/code_020717f8.h"
#include "main/code_02018fcc.h"
#include "main/code_02020294.h"
#include "main/code_0202025c.h"
#include "main/code_0202a088.h"
#include "main/code_0202a140.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c330.h"
#include "main/code_02020470.h"
#include "main/code_02096248.h"
#include "main/code_02006e80.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0201d5c4.h"
#include "main/code_0208e140.h"
#include "main/code_0208fc40.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6508.h"
#include "main/code_020878ac.h"
#include "code_020c833c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "cpu_copy_fill_2.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_020701e4.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02072d54_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02072d54_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_02072d54(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    Obj *q;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7570[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_7570[0] = p;
        func_0208e074(a->mUnk_7570[0], a->mUnk_7558, 0, 0, 2, 1, 0);
        func_0208e140(a->mUnk_7570[0], 0x73, 0x31);
        func_0208e160(a->mUnk_7570[0], 0);
        func_0208e114(a->mUnk_7570[0], 3, 1);
        func_0208fdb4(a->mUnk_7570[0], 1, -100, -16, 100, 16);
        a->mUnk_7570[0]->mUnk_69 = 1;
    }
    for (i = 1; i < 6; i++) {
        if (a->mUnk_7570[i] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, a->mUnk_7570[0]);
                p->mUnk_80 = 0;
            }
            a->mUnk_7570[i] = p;
            func_0208e140(a->mUnk_7570[i], 0x73, i * 30 + 0x31);
            func_0208e160(a->mUnk_7570[i], i);
            func_0208e114(a->mUnk_7570[i], 3, 1);
            func_0208fdb4(a->mUnk_7570[i], 1, -100, -16, 100, 16);
            a->mUnk_7570[i]->mUnk_69 = 1;
        }
    }
    if (a->mUnk_7588[0] == 0) {
        a->mUnk_7588[0] = new Obj(0);
        func_0202a088(a->mUnk_7588[0], a->mUnk_755c, 1, 1);
        func_0202a148(a->mUnk_7588[0], 0);
        func_02029ee4(a->mUnk_7588[0], 2);
        func_02029f5c(a->mUnk_7588[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (a->mUnk_7588[i] == 0) {
            a->mUnk_7588[i] = new Obj(*a->mUnk_7588[0]);
        }
    }
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_02072f14(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7540 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict1.dat");
        a->mUnk_7540 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7540, 0);
        DC_FlushRange(a->mUnk_7540, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7540, func_020b4554(&f));
        a->mUnk_7558 = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_7544 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict4.dat");
        a->mUnk_7544 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7544, 0);
        DC_FlushRange(a->mUnk_7544, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7544, func_020b4554(&f));
        a->mUnk_755c = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_7548 == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict2.dat");
        a->mUnk_7548 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7548, 0);
        DC_FlushRange(a->mUnk_7548, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7548, func_020b4554(&f));
        a->mUnk_7560 = func_020b4fb0(&u, data_020ead1c);
    }
    if (a->mUnk_75a0 == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_75a0 = p;
        func_0208e074(a->mUnk_75a0, (s32) a->mUnk_7560, 0, 2, 2, 1, 1);
        func_0208e140(a->mUnk_75a0, 0xd7, 0x14);
        func_0208e160(a->mUnk_75a0, 0);
        func_0208e114(a->mUnk_75a0, 0, 1);
        func_0208fdb4(a->mUnk_75a0, 1, -40, -10, 40, 10);
        a->mUnk_75a0->mUnk_69 = 1;
    }
    func_02072390(a);
    if (a->mUnk_754c == 0) {
        func_020b45b8(&f, "mainmenu/icon_rangerdict5.dat");
        a->mUnk_754c = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_754c, 0);
        DC_FlushRange(a->mUnk_754c, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_754c, func_020b4554(&f));
        a->mUnk_7564 = (s32) func_020b4fb0(&u, data_020ead1c);
    }
    OFFSET_PTR(DictionaryScrollBarCtrl, a, 0x75b4)->func_v0();
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020731a0(MenuDictionary *a, s32 b) {
    Unk020b4f84 u;
    FSFile f;
    void *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7494 == 0) {
        a->mUnk_7494 = func_020b20e8(0x6400);
        func_0202b6f4((Unk0202ba08 *) &a->mUnk_7510, 0x400);
        func_0202b688((Unk0202ba08 *) &a->mUnk_7510, OFFSET_PTR(void, a, 0x6c84));
        func_0202b5c8((Unk0202ba08 *) &a->mUnk_7510, 6, 0x5000, 0x1e0, 0x400);
    }
    func_020b45b8(&f, "mainmenu/dictionary_filename_csv.dat");
    p = func_020b20e8(func_02072d54_inline2(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    func_020b45b8(&f, ((const char **) func_020b4fb0(&u, "dictionary_filename"))[b]);
    func_020b44a0(&f, a->mUnk_7494, 0);
    DC_FlushRange(a->mUnk_7494, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_7494, func_020b4554(&f));
    func_0202b708((Unk0202ba08 *) &a->mUnk_7510, (Unk0202ba08B *) func_020b4f84(&u, 0), 6, 0, 0);
    func_020b20b0(p);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020732d8(MenuDictionary *a) {
    func_0202b708((Unk0202ba08 *) &a->mUnk_74c0, (Unk0202ba08B *) a->mUnk_753c, 2, 0, 0);
}

void func_020732fc(MenuDictionary *a) {
    func_0202b708((Unk0202ba08 *) &a->mUnk_74c0, (Unk0202ba08B *) a->mUnk_7538, 2, 0, 0);
}

void func_02073320(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_7484 == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict1.dat");
        a->mUnk_7484 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7484, 0);
        DC_FlushRange(a->mUnk_7484, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7484, func_020b4554(&f));
        b = (Unk0202ba08B *) func_020b4fb0(&u, "menu_rangerdict1Desc");
        b->mUnk_04->mUnk_04 = 0x400;
        func_0202b6f4((Unk0202ba08 *) &a->mUnk_7498, 0x400);
        func_0202b688((Unk0202ba08 *) &a->mUnk_7498, OFFSET_PTR(void, a, 0x4484));
        func_0202b5c8((Unk0202ba08 *) &a->mUnk_7498, 1, 0x4000, 0x40, 0x400);
        func_0202b708((Unk0202ba08 *) &a->mUnk_7498, b, 1, 0, 0);
    }
    if (a->mUnk_7488 == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict2.dat");
        a->mUnk_7488 = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_7488, 0);
        DC_FlushRange(a->mUnk_7488, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_7488, func_020b4554(&f));
        a->mUnk_7538 = func_020b4fb0(&u, "menu_rangerdict2Desc");
    }
    if (a->mUnk_748c == 0) {
        func_020b45b8(&f, "mainmenu/menu_rangerdict3.dat");
        a->mUnk_748c = func_020b20e8(func_02072d54_inline2(&f, 1));
        func_020b44a0(&f, a->mUnk_748c, 0);
        DC_FlushRange(a->mUnk_748c, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_748c, func_020b4554(&f));
        a->mUnk_753c = func_020b4fb0(&u, "menu_rangerdict3Desc");
    }
    func_0201d5c4(OFFSET_PTR(BgHandle, a, 0x44));
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020734f4(MenuDictionary *a) {
    vu16 z;
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    z = 0;
    MIi_CpuClear16(z, a->mUnk_5c84, 0x1000);
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/ziten_TX.dat");
    a->mUnk_7490 = func_020b20e8(func_02072d54_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_7490, 0);
    DC_FlushRange(a->mUnk_7490, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_7490, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, "ziten_TXDesc");
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_74e8, 0x800);
    func_0202b688((Unk0202ba08 *) &a->mUnk_74e8, a->mUnk_5c84);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_74e8, 5, 0xe00, 0x20, 0x800);
    func_0202b708((Unk0202ba08 *) &a->mUnk_74e8, b, 5, 0, 0);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020735e8(MenuDictionary *a) {
    Unk020b4f84 u;
    FSFile f;
    if (a->mUnk_75ec == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/dictionary_csv.dat");
        if (a->mUnk_75e8 == 0) {
            a->mUnk_75e8 = func_020b20e8(func_02072d54_inline2(&f, 1));
        }
        func_020b44a0(&f, a->mUnk_75e8, 0);
        DC_FlushRange(a->mUnk_75e8, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_75e8, func_020b4554(&f));
        a->mUnk_75ec = (Unk020737c8B *) func_020b4fb0(&u, "dictionary_param");
        if (func_02072d54_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
}

s32 MenuDictionary::func_v5() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

void MenuDictionary::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
}

void MenuDictionary::func_v2() {
    u16 b = data_020f1878->mUnk_1c.mUnk_02;
    u16 c = data_020f1878->mUnk_1c.mUnk_04;
    if (mUnk_7648 == 0) {
        func_020717f8(b, c);
    } else {
        func_0207152c(this, b, c);
    }
}

void MenuDictionary::vfunc_3() {
    func_020b6674(data_020f5008, 0x27, 1, 5, 1);
    func_020b6618(data_020f5008, 0x4c, 2, 0, 1, 4);
}

void MenuDictionary::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b6674(data_020f5008, 0x27, 1, 3, 1);
    func_020b6618(data_020f5008, 0x4a, 1, 0, 1, 4);
    func_0202b6f4((Unk0202ba08 *) &mUnk_74c0, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_74c0, OFFSET_PTR(void, this, 0x4c84));
    func_0202b5c8((Unk0202ba08 *) &mUnk_74c0, 2, 0x4000, 0x20, 0x800);
    if (func_02072d54_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuDictionary::~MenuDictionary() {
    CursorObjBase *p;
    data_020f4724->mUnk_2dd = mUnk_764d;
    func_02072b4c(this);
    func_02072b10(this);
    p = mUnk_75a0;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    if (mUnk_75ac != 0) {
        if (mUnk_75ac != 0) {
            ((Unk020f4724C *) mUnk_75ac)->vfunc_1();
        }
    }
    if (mUnk_75b0 != 0) {
        if (mUnk_75b0 != 0) {
            ((Unk020f4724C *) mUnk_75b0)->vfunc_1();
        }
    }
    if (mUnk_7540 != 0) {
        func_020b20b0(mUnk_7540);
    }
    if (mUnk_7544 != 0) {
        func_020b20b0(mUnk_7544);
    }
    if (mUnk_7548 != 0) {
        func_020b20b0(mUnk_7548);
    }
    if (mUnk_754c != 0) {
        func_020b20b0(mUnk_754c);
    }
    if (mUnk_7550 != 0) {
        func_020b20b0(mUnk_7550);
    }
    if (mUnk_7554 != 0) {
        func_020b20b0(mUnk_7554);
    }
    if (mUnk_7484 != 0) {
        func_020b20b0(mUnk_7484);
    }
    if (mUnk_7488 != 0) {
        func_020b20b0(mUnk_7488);
    }
    if (mUnk_748c != 0) {
        func_020b20b0(mUnk_748c);
    }
    if (mUnk_7490 != 0) {
        func_020b20b0(mUnk_7490);
    }
    if (mUnk_7494 != 0) {
        func_020b20b0(mUnk_7494);
    }
    if (mUnk_75e8 != 0) {
        func_020b20b0(mUnk_75e8);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    func_0201d5a8(*this);
}

MenuDictionary::MenuDictionary(const Unk020737c8D &a)
    : MenuBase(a), mUnk_7484(0), mUnk_7488(0), mUnk_748c(0), mUnk_7490(0), mUnk_7494(0), mUnk_7498(0), mUnk_74c0(0),
      mUnk_74e8(0), mUnk_7510(0), mUnk_7540(0), mUnk_7544(0), mUnk_7548(0), mUnk_754c(0), mUnk_7550(0), mUnk_7554(0),
      mUnk_7558(0), mUnk_755c(0), mUnk_7560(0), mUnk_7564(0), mUnk_7568(0), mUnk_756c(0), mUnk_75a0(0), mUnk_75ac(0),
      mUnk_75b0(0), mUnk_75b4(5) {
    s32 i;
    u8 *p;
    mUnk_75e8 = 0;
    mUnk_75ec = 0;
    mUnk_7640 = 0;
    mUnk_7644 = -1;
    mUnk_7648 = 0;
    mUnk_764a = 0;
    mUnk_764b = 0;
    mUnk_764c = 0;
    mUnk_764d = 0;
    mUnk_764e = 0;
    func_0201d5e0(*this, 2);
    for (i = 0; i < 6; i++) {
        mUnk_7570[i] = 0;
        mUnk_7588[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mUnk_75a4[i] = 0;
    }
    MI_CpuFill8(mUnk_75f0, 0, 0x50);
    i = 1;
    p = &mUnk_7640;
    for (; i < 0x50; i++) {
        if (func_02019100(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0 ||
            func_020190dc(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], i) != 0) {
            u8 t = mUnk_7640;
            *p = *p + 1;
            mUnk_75f0[t] = i;
        }
    }
    func_020735e8(this);
    func_020734f4(this);
    func_02073320(this);
    func_02072f14(this);
    mUnk_764d = data_020f4724->mUnk_2dd;
    func_020714f8(this, 0);
}

void func_02073e00(MenuClearChecker *a, int b) {
    a->mUnk_a313 = b;
    if (b == 1) {
        a->mUnk_a310 = 0x30;
    }
    if (b == 2) {
        a->mUnk_a310 = 0;
    }
    func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
}

void func_02073e3c(MenuClearChecker *a) {
    switch (a->mUnk_a313) {
        case 1:
            a->mUnk_a310 = (a->mUnk_a310 - 16) & 0x1ff;
            func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
            if (a->mUnk_a310 == 0) {
                a->mUnk_a313 = 0;
            }
            break;
        case 2:
            a->mUnk_a310 = (a->mUnk_a310 + 16) & 0x1ff;
            func_020b66c8(data_020f5008, 0x61, 0, a->mUnk_a310);
            if (a->mUnk_a310 == 0x30) {
                a->mUnk_a313 = 0;
            }
            break;
    }
}

#pragma thumb off
