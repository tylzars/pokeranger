#include "ov012/code_020fa3a0_ov012.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_02096af4.h"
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
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0202ad04.h"
#include "main/code_0206fd84.h"
#include "main/code_0201f150.h"
#include "main/code_02097e70.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201ce4c.h"
#include "ov015/code_02108400.h"
#include "main/code_0201950c.h"
#include "main/code_02001afc.h"
#include "main/code_020202dc.h"
#include "main/code_020201cc.h"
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
#define CHECK_STATE_STOPPED 0
#define CHECK_STATE_READ_DATA0 1
#define CHECK_STATE_WAIT_DATA0 2
#define CHECK_STATE_SHOW_ERROR0 3
#define CHECK_STATE_CLOSE_ERROR0 4
#define CHECK_STATE_REWRITE_DATA0 5
#define CHECK_STATE_WAIT_WRITE0 6
#define CHECK_STATE_READ_DATA1 7
#define CHECK_STATE_WAIT_DATA1 8
#define CHECK_STATE_SHOW_ERROR1 9
#define CHECK_STATE_CLOSE_ERROR1 10
#define CHECK_STATE_REWRITE_DATA1 11
#define CHECK_STATE_WAIT_WRITE1 12
#define CHECK_STATE_WRITE_FAILED 13
#define CHECK_STATE_LEAVE 15

#pragma thumb on

ModeCheckSystem *gModeCheckSystem;

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = NULL;
}

void ModeCheckSystemVBlank() {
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
    func_020b1074(1, ModeCheckSystemVBlank);
    EnableIntrWithVBlank(1);
    GX_VBlankIntr(1);
    u16 oldIme = reg_OS_IME;
    reg_OS_IME = 1;
}

ModeCheckSystem::ModeCheckSystem() : mMessageWindow(0), mSaveBlackFile(0), mSaveBlackBg(0) {
    mUnk_6038 = 0;
    mUnk_603c = NULL;
    mUnk_6040 = NULL;
    mState = CHECK_STATE_READ_DATA0;
    mDelayTimer = 0;
    LoadSaveBlackBg();
    mUnk_603c = (void *) new Unk02097e70[func_ov015_02108424()];
    mUnk_6040 = func_020b20e8(0xf000);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    gModeCheckSystem = this;
}

ModeCheckSystem::~ModeCheckSystem() {
    if (func_02098a3c(data_020f4754, mMessageWindow) != 0) {
        MessageWindow *p = mMessageWindow;
        if (p != NULL) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
    if (mUnk_603c != NULL) {
        func_020b20b0(mUnk_603c);
    }
    if (mUnk_6040 != NULL) {
        func_020b20b0(mUnk_6040);
    }
    if (mSaveBlackFile != NULL) {
        func_020b20b0(mSaveBlackFile);
    }
    func_020b1074(1, NULL);
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

#pragma thumb on

FactoryBase *ModeCheckSystem::func_v118() {
    func_02098b48(&mWindowMgr);
    switch (mState) {
        case CHECK_STATE_READ_DATA0:
            mSaveResult = func_02001f94(data_020f187c, mSaveData0, 0x260c, 0);
            switch (mSaveResult) {
                case 0:
                case 6:
                    mState = CHECK_STATE_WAIT_DATA0;
                    break;
                case 3:
                case 4:
                case 5:
                    mState = CHECK_STATE_SHOW_ERROR0;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019fcc((Unk020f18ac *) mSaveData0);
                    func_02019e10(&mSaveData1);
                    func_02015730(data_020f18ac, (Unk020f18ac *) mSaveData0);
                    func_02019d14(data_020f18ac, &mSaveData1);
                    mState = CHECK_STATE_LEAVE;
                    break;
            }
            break;
        case CHECK_STATE_WAIT_DATA0:
            mSaveResult = func_02001d0c(data_020f187c);
            switch (mSaveResult) {
                case 0:
                    func_02015730(data_020f18ac, (Unk020f18ac *) mSaveData0);
                    mState = CHECK_STATE_READ_DATA1;
                    break;
                case 3:
                case 4:
                case 5:
                    mState = CHECK_STATE_SHOW_ERROR0;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case CHECK_STATE_SHOW_ERROR0:
            if (func_02020278(this) != 0) {
                switch (mSaveResult) {
                    case 3:
                    case 5:
                        mMessageWindow = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mState = CHECK_STATE_CLOSE_ERROR0;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mMessageWindow = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mState = CHECK_STATE_STOPPED;
                        break;
                }
            }
            break;
        case CHECK_STATE_CLOSE_ERROR0:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mState = CHECK_STATE_REWRITE_DATA0;
                mDelayTimer = 2;
            }
            break;
        case CHECK_STATE_REWRITE_DATA0:
            if (mDelayTimer != 0) {
                mDelayTimer = mDelayTimer - 1;
                if (mDelayTimer == 0) {
                    if (func_02098a3c(data_020f4754, mMessageWindow) != 0) {
                        delete mMessageWindow;
                    }
                    mMessageWindow = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019fcc((Unk020f18ac *) mSaveData0);
                func_02015730(data_020f18ac, (Unk020f18ac *) mSaveData0);
                r = func_02001dd8(data_020f187c, mSaveData0, 0x260c, 0, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                    default:
                        mState = CHECK_STATE_WAIT_WRITE0;
                        break;
                }
            }
            break;
        case CHECK_STATE_WAIT_WRITE0: {
            s32 r = func_02001d0c(data_020f187c);
            if (r == 0) {
                func_02019e10(&mSaveData1);
                func_02019d14(data_020f18ac, &mSaveData1);
                r = func_02001dd8(data_020f187c, &mSaveData1, 0x30d4, 1, 0);
                mState = CHECK_STATE_WAIT_WRITE1;
            }
            switch (r) {
                case 3:
                case 4:
                case 5:
                    mState = CHECK_STATE_WRITE_FAILED;
                    break;
            }
            break;
        }
        case CHECK_STATE_READ_DATA1:
            data_020f18ac->mUnk_7440 = 0;
            mSaveResult = func_02001f94(data_020f187c, &mSaveData1, 0x30d4, 1);
            switch (mSaveResult) {
                case 0:
                case 6:
                    mState = CHECK_STATE_WAIT_DATA1;
                    break;
                case 3:
                case 4:
                case 5:
                    mState = CHECK_STATE_SHOW_ERROR1;
                    func_020202dc(this, 30);
                    break;
                default:
                    func_02019e10(&mSaveData1);
                    func_02019d14(data_020f18ac, &mSaveData1);
                    mState = CHECK_STATE_LEAVE;
                    break;
            }
            break;
        case CHECK_STATE_WAIT_DATA1:
            mSaveResult = func_02001d0c(data_020f187c);
            switch (mSaveResult) {
                case 0:
                    func_02019d14(data_020f18ac, &mSaveData1);
                    data_020f18ac->mUnk_7440 = 1;
                    mState = CHECK_STATE_LEAVE;
                    break;
                case 3:
                case 4:
                case 5:
                    mState = CHECK_STATE_SHOW_ERROR1;
                    func_020202dc(this, 30);
                    break;
            }
            break;
        case CHECK_STATE_SHOW_ERROR1:
            if (func_02020278(this) != 0) {
                switch (mSaveResult) {
                    case 3:
                    case 5:
                        mMessageWindow = func_0209ac38(6, 0x12e0064, 0, 0, 0, 0);
                        mState = CHECK_STATE_CLOSE_ERROR1;
                        break;
                    case 4:
                        data_020f18c8->mUnk_14604 = 0;
                        mMessageWindow = func_0209ac38(6, 0x12e0066, 0, 0, 0, 0);
                        mState = CHECK_STATE_STOPPED;
                        break;
                }
            }
            break;
        case CHECK_STATE_CLOSE_ERROR1:
            if (func_0209ac08(6) == 0) {
                func_0209abe0(6);
                mState = CHECK_STATE_REWRITE_DATA1;
                mDelayTimer = 2;
            }
            break;
        case CHECK_STATE_REWRITE_DATA1:
            if (mDelayTimer != 0) {
                mDelayTimer = mDelayTimer - 1;
                if (mDelayTimer == 0) {
                    if (func_02098a3c(data_020f4754, mMessageWindow) != 0) {
                        delete mMessageWindow;
                    }
                    mMessageWindow = func_0209ac38(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 r;
                func_02019e10(&mSaveData1);
                func_02019d14(data_020f18ac, &mSaveData1);
                r = func_02001dd8(data_020f187c, &mSaveData1, 0x30d4, 1, 0);
                switch (r) {
                    case 3:
                    case 4:
                    case 5:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                    default:
                        mState = CHECK_STATE_WAIT_WRITE0;
                        break;
                }
                mState = CHECK_STATE_WAIT_WRITE1;
            }
            break;
        case CHECK_STATE_WAIT_WRITE1:
            if (func_0209ac08(6) == 0) {
                switch (func_02001d0c(data_020f187c)) {
                    case 0:
                        func_020201cc(this, 30);
                        mState = CHECK_STATE_LEAVE;
                        break;
                    case 3:
                    case 4:
                    case 5:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                }
            }
            break;
        case CHECK_STATE_WRITE_FAILED:
            if (func_02098a3c(data_020f4754, mMessageWindow) != 0) {
                delete mMessageWindow;
            }
            mMessageWindow = func_0209ac38(6, 0x12e0069, 0, 0, 0, 0);
            mState = CHECK_STATE_STOPPED;
            break;
        case CHECK_STATE_LEAVE:
            if (func_02020278(this) != 0) {
                if (func_0209ae50() != 0) {
                    return data_020f18d0;
                }
                return data_020f18e4;
            }
            break;
        case 16:
            if (mDelayTimer != 0) {
                if (mUnk_6038 == 2) {
                    data_020f18ac->mUnk_56e0 = 1;
                    func_ov015_02108784();
                    mState = 17;
                }
                mDelayTimer = mDelayTimer - 1;
            } else {
                func_ov015_02108784();
                mState = 17;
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
    return NULL;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

static inline BOOL IsSaveBlackFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetSaveBlackBufferSize(FSFile *file, s32 count) {
    return (((func_020b4554(file) >> 2) + 1) << 2) * count;
}

void ModeCheckSystem::LoadSaveBlackBg() {
    Unk020b4f84 pack;
    FSFile file;
    func_020b5124(&pack);
    func_020cbe2c(&file);
    func_020b45b8(&file, "mainmenu/menu_saveblack.dat");
    if (mSaveBlackFile == NULL) {
        mSaveBlackFile = func_020b20e8(GetSaveBlackBufferSize(&file, 1));
    }
    func_020b44a0(&file, mSaveBlackFile, 0);
    DC_FlushRange(mSaveBlackFile, func_020b4554(&file));
    func_020b5148(&pack, mSaveBlackFile, func_020b4554(&file));
    BgDesc *bgDesc = (BgDesc *) func_020b4f84(&pack, 0);
    SetBgScreenEntryCount((Unk0202ba08 *) &mSaveBlackBg, 0x400);
    SetBgScreenMap((Unk0202ba08 *) &mSaveBlackBg, mScreenMap);
    InitBg((Unk0202ba08 *) &mSaveBlackBg, 3, 0x4000, 64, 0x400);
    SetupBg((Unk0202ba08 *) &mSaveBlackBg, bgDesc, 3, 0, 0);
    if (IsSaveBlackFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void ModeCheckSystem::func_v119() {}
