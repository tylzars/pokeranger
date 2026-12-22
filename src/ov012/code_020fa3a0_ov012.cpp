#include "ov012/code_020fa3a0_ov012.h"
#include "ov013/code_02102000.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_02097160.h"
#include "main/code_02098a3c.h"
#include "main/code_0202c370.h"
#include "main/code_020346f0.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b494c.h"
#include "code_020c39b8.h"
#include "code_020c2078.h"
#include "code_020cc1b8.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0201cf54.h"
#include "main/code_0202c330.h"
#include "main/code_02047210.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202ad04.h"
#include "main/code_02088c34.h"
#include "main/code_0201f150.h"
#include "main/code_02097e70.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02085d20.h"
#include "ov015/code_02108400.h"
#include "main/code_0201950c.h"
#include "main/code_02001afc.h"
#include "main/code_020202dc.h"
#include "main/code_020201cc.h"
#include "main/code_02073eb8.h"
#include "main/code_0209abc0.h"
#include "main/code_0209ade8.h"
#include "ov015/code_02108000.h"
#include "main/code_02001418.h"
#include "main/code_020b45b8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

extern "C" char SDK_OVERLAY_OV015_ID[];

#pragma thumb on

ModeCheckSystem *data_ov012_020fb380;

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

void func_ov012_020faee4() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

inline ModeCheckSystemInit::~ModeCheckSystemInit() {}

ModeCheckSystemInit::ModeCheckSystemInit() {
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    func_0201ef40(OFFSET_PTR(ModeBank, this, 8));
    func_0201f074(OFFSET_PTR(ModeBank, this, 8), 4);
    func_0201f114(OFFSET_PTR(ModeBank, this, 8), 8);
    func_0201f0f4(OFFSET_PTR(ModeBank, this, 8), 0x60);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0xa00;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_0201ca90(data_020f18bc, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000, 0x8000,
                  0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov012_020faee4);
    func_020b1064(1);
    GX_VBlankIntr(1);
    u16 t = reg_OS_IME;
    reg_OS_IME = 1;
}

ModeCheckSystem::ModeCheckSystem() : mUnk_5808(0), mUnk_600c(0), mUnk_6010(0) {
    mUnk_6038 = 0;
    mUnk_603c = 0;
    mUnk_6040 = 0;
    mUnk_6044 = 1;
    mUnk_6046 = 0;
    func_ov012_020fa3a4();
    mUnk_603c = (void *) new Unk02097e70[func_ov015_02108424()];
    mUnk_6040 = func_020b20e8(0xf000);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    data_ov012_020fb380 = this;
}

ModeCheckSystem::~ModeCheckSystem() {
    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
        MessageWindow *p = mUnk_5808;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
    if (mUnk_603c != 0) {
        func_020b20b0(mUnk_603c);
    }
    if (mUnk_6040 != 0) {
        func_020b20b0(mUnk_6040);
    }
    if (mUnk_600c != 0) {
        func_020b20b0(mUnk_600c);
    }
    func_020b1074(1, 0);
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

#pragma thumb on

UnkStruct_0201e8d0B *ModeCheckSystem::func_v118() {
    func_02098b48(&mUnk_579c);
    switch (mUnk_6044) {
        case 1:
            mUnk_5714 = func_02001f94(data_020f187c, mUnk_0034, 0x260c, 0);
            switch (mUnk_5714) {
                case 0:
                case 6:
                    mUnk_6044 = 2;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 3;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019fcc((Unk020f18ac *) mUnk_0034);
                    func_02019e10(&mUnk_2640);
                    func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    mUnk_6044 = 15;
                    break;
            }
            break;
        case 2:
            mUnk_5714 = func_02001d0c(data_020f187c);
            switch (mUnk_5714) {
                case 0:
                    func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                    mUnk_6044 = 7;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 3;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case 3:
            if (func_02020278(this) != 0) {
                switch (mUnk_5714) {
                    case 3:
                    case 5:
                        mUnk_5808 = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mUnk_6044 = 4;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mUnk_5808 = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mUnk_6044 = 0;
                        break;
                }
            }
            break;
        case 4:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mUnk_6044 = 5;
                mUnk_6046 = 2;
            }
            break;
        case 5:
            if (mUnk_6046 != 0) {
                mUnk_6046 = mUnk_6046 - 1;
                if (mUnk_6046 == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                        delete mUnk_5808;
                    }
                    mUnk_5808 = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019fcc((Unk020f18ac *) mUnk_0034);
                func_02015730(data_020f18ac, (Unk020f18ac *) mUnk_0034);
                r = func_02001dd8(data_020f187c, mUnk_0034, 0x260c, 0, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                    default:
                        mUnk_6044 = 6;
                        break;
                }
            }
            break;
        case 6: {
            s32 r = func_02001d0c(data_020f187c);
            if (r == 0) {
                func_02019e10(&mUnk_2640);
                func_02019d14(data_020f18ac, &mUnk_2640);
                r = func_02001dd8(data_020f187c, &mUnk_2640, 0x30d4, 1, 0);
                mUnk_6044 = 12;
            }
            switch (r) {
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 13;
                    break;
            }
            break;
        }
        case 7:
            data_020f18ac->mUnk_7440 = 0;
            mUnk_5714 = func_02001f94(data_020f187c, &mUnk_2640, 0x30d4, 1);
            switch (mUnk_5714) {
                case 0:
                case 6:
                    mUnk_6044 = 8;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 9;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019e10(&mUnk_2640);
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    mUnk_6044 = 15;
                    break;
            }
            break;
        case 8:
            mUnk_5714 = func_02001d0c(data_020f187c);
            switch (mUnk_5714) {
                case 0:
                    func_02019d14(data_020f18ac, &mUnk_2640);
                    data_020f18ac->mUnk_7440 = 1;
                    mUnk_6044 = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    mUnk_6044 = 9;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case 9:
            if (func_02020278(this) != 0) {
                switch (mUnk_5714) {
                    case 3:
                    case 5:
                        mUnk_5808 = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mUnk_6044 = 10;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mUnk_5808 = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mUnk_6044 = 0;
                        break;
                }
            }
            break;
        case 10:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mUnk_6044 = 11;
                mUnk_6046 = 2;
            }
            break;
        case 11:
            if (mUnk_6046 != 0) {
                mUnk_6046 = mUnk_6046 - 1;
                if (mUnk_6046 == 0) {
                    if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                        delete mUnk_5808;
                    }
                    mUnk_5808 = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019e10(&mUnk_2640);
                func_02019d14(data_020f18ac, &mUnk_2640);
                r = func_02001dd8(data_020f187c, &mUnk_2640, 0x30d4, 1, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                    default:
                        mUnk_6044 = 6;
                        break;
                }
                mUnk_6044 = 12;
            }
            break;
        case 12:
            if (func_0209ac08(6) == 0) {
                switch (func_02001d0c(data_020f187c)) {
                    case 0:
                        func_020201cc(this, 30);
                        mUnk_6044 = 15;
                        break;
                    case 3:
                    case 4:
                    case 5:
                        mUnk_6044 = 13;
                        break;
                }
            }
            break;
        case 13:
            if (func_02098a3c(data_020f4754, mUnk_5808) != 0) {
                delete mUnk_5808;
            }
            mUnk_5808 = func_0209ac38(6, 0x12e0069, 0, 0, 0, 0);
            mUnk_6044 = 0;
            break;
        case 15:
            if (func_02020278(this) != 0) {
                if (func_0209ae50() != 0) {
                    return (UnkStruct_0201e8d0B *) data_020f18d0;
                }
                return data_020f18e4;
            }
            break;
        case 16:
            if (mUnk_6046 != 0) {
                if (mUnk_6038 == 2) {
                    data_020f18ac->mUnk_56e0 = 1;
                    func_ov015_02108784();
                    mUnk_6044 = 17;
                }
                mUnk_6046 = mUnk_6046 - 1;
            } else {
                func_ov015_02108784();
                mUnk_6044 = 17;
            }
            break;
        case 17:
            if ((u32) (mUnk_6038 - 4) <= 2) {
                data_020f18c8->mUnk_14605 = 1;
                data_020f18c8->mUnk_14604 = 1;
                return data_020f18e4;
            }
            break;
    }
    return 0;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

static inline s32 func_ov012_020fa3a4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov012_020fa3a4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void ModeCheckSystem::func_ov012_020fa3a4() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/menu_saveblack.dat");
    if (mUnk_600c == 0) {
        mUnk_600c = func_020b20e8(func_ov012_020fa3a4_inline2(&f, 1));
    }
    func_020b44a0(&f, mUnk_600c, 0);
    DC_FlushRange(mUnk_600c, func_020b4554(&f));
    func_020b5148(&u, mUnk_600c, func_020b4554(&f));
    Unk0202ba08B *p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_6010, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6010, pad_580c);
    func_0202b5c8((Unk0202ba08 *) &mUnk_6010, 3, 0x4000, 64, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6010, p, 3, 0, 0);
    if (func_ov012_020fa3a4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCheckSystem::func_v119() {}
