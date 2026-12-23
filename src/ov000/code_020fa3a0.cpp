#include "ov000/code_020fa3a0.h"
#include "main/code_0206fd84.h"
#include "main/code_020b1064.h"
#include "main/code_02006e80.h"
#include "main/code_0202c370.h"
#include "main/code_0201dba4.h"
#include "main/code_0201e754.h"
#include "main/code_0201f034.h"
#include "main/code_0201f150.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201f8d4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02096af4.h"
#include "main/code_02098a3c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_020aee8c.h"
#include "main/code_020b46fc.h"
#include "main/code_020b6508.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201cf54.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_020621d8.h"
#include "main/code_0201ce4c.h"
#include "main/code_020295fc.h"
#include "main/code_02096248.h"
#include "main/code_0201c968.h"
#include "main/code_02001afc.h"
#include "main/code_0200140c.h"
#include "main/code_020aef18.h"
#include "code_020c833c.h"
#include "cpu_copy_fill_2.h"
#include "main/code_02001418.h"
#include "main/code_02001af4.h"
#include "main/code_02029e68.h"
#include "main/code_02097f4c.h"
#include "main/code_0209abc0.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "code_020c4954.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

static const Unk0209a610B data_ov000_02100fb8 = {3, 5, 15};
static const Unk0209a610B data_ov000_02100fac = {1, 5, 15};
static UnkStruct_020e89dc data_ov000_021010f4[1] = {{0, "font10x11.dat", "ptbl10x11.dat", 0x0a, 0x0e}};
static Unk020fa3a0C data_ov000_02101154[4] = {
    {0, 4, 2, 0, 0, 0},
    {0, 4, 4, 3, 0x28, 0x38},
    {0, 4, 3, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static Unk020fa3a0C data_ov000_02101184[4] = {
    {0, 8, 1, 1, 0, 0x40},
    {0, 4, 2, 0, 0, 0},
    {0, 4, 4, 3, 0x68, 0x78},
    {0, 4, 3, 2, 0, 0},
};
static Unk020fa3a0C data_ov000_021011b4[4] = {
    {0, 4, 2, 0, 0, 0},
    {0, 4, 3, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static Unk020fa3a0C data_ov000_021011e4[4] = {
    {0, 8, 1, 1, 0, 0x40},
    {0, 4, 2, 0, 0, 0},
    {0, 4, 3, 2, 0, 0},
    {0, 0, 0, 0, 0, 0},
};
static Unk020fa3a0C *data_ov000_02101104[4] = {data_ov000_02101154, data_ov000_02101184, data_ov000_021011b4,
                                               data_ov000_021011e4};
static s32 data_ov000_02101128[5] = {0xd40080, 0xd40088, 0xd40082, 0xd40083, 0xd40084};
static ModeTitle *data_ov000_02101ec0;

s32 ModeTitleMsgWindow::func_ov000_020fc9e4(s32 a, s32 b) {
    if (mUnk_109 == 0) {
        u8 c = mUnk_52;
        u8 d = mUnk_51;
        if (a > d * 8 && a < (d + mUnk_55) * 8 && b > c * 8 && b < (c + mUnk_56) * 8) {
            return 1;
        }
    }
    return 0;
}

void func_ov000_020fc9cc() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

ModeTitleInit::ModeTitleInit() {
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, -16);
    func_0201ef40(*this);
    func_0201f0b4(*this, 3);
    func_0201f074(*this, 4);
    func_0201f094(*this, 0x70);
    func_0201f054(*this, 0x100);
    func_02020114(this, 0x11);
    func_020200cc(this, 0);
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 4, 1);
    QueueCallOneArg(gCallQueue, 0x55, 0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    QueueCallOneArg(gCallQueue, 0x79, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x108;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    QueueCallOneArg(gCallQueue, 0x7a, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x210;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    QueueCallOneArg(gCallQueue, 0x7b, 0);
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x31c;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    QueueCallOneArg(gCallQueue, 0x7c, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    SetRegionRangesEx(gRegionAllocator, 0, 0, 0, 0, 0, 0, 0, 0, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x1c000,
                      0x1c000, 0x20000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, func_ov000_020fc9cc);
}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = 0;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(a))), HeapExp((u32 *) get(), a) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

inline HSN::HeapExp::~HeapExp() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

ModeTitle::ModeTitle() : mUnk_15c(0x20000), mUnk_194(0), mUnk_198(-1), mUnk_19c(0) {
    func_ov000_020fc298(30, 1);
    data_020f18c8->mUnk_08.func_0201e754();
    data_020f18c8->mUnk_08.func_0201e590(3);
    data_020f18c8->mUnk_08.func_0201e590(2);
    data_020f18c8->mUnk_08.func_0201e584(6);
    data_020f18c8->mUnk_08.func_0201e54c(4);
    FadeInMainScreen(this, 60);
    data_ov000_02101ec0 = this;
}

ModeTitle::~ModeTitle() {
    SetIntrHandler(1, 0);
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2S_DB_BLDCNT = 0;
    data_020f18c8->mUnk_08.func_0201e754();
    data_020f18c8->mUnk_08.func_0201e590(3);
    data_020f18c8->mUnk_08.func_0201e590(2);
    data_020f18c8->mUnk_08.func_0201e584(6);
    if (mUnk_194 != 0) {
        delete mUnk_194;
        mUnk_194 = 0;
    }
    RemoveUnusedDataFiles(GetDataFileCache());
}

FactoryBase *ModeTitle::func_v118() {
    s32 r;
    s32 t;
    mAnimation.Update();
    func_02098b48(&mUnk_c0);
    {
        Unk020aef18E l(&mUnk_15c);
        r = mUnk_194->func_v2();
    }
    t = mUnk_194->func_v6();
    if (r != t) {
        if (r == 26) {
            switch (mUnk_194->func_v7()) {
                case 0:
                case 3:
                    break;
                case 1:
                    return data_020f18f8;
                case 2:
                    return data_020f18ec;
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

void ModeTitle::func_v119() {
    mAnimation.Draw();
}

void ModeTitle::func_ov000_020fc298(s32 a, s32 b) {
    Unk020737c8D u;
    func_0208ccec(&u);
    if (mUnk_194 != 0) {
        mUnk_194->func_v8(&u);
        delete mUnk_194;
    }
    {
        Unk020aef18E l(&mUnk_15c);
        switch (a) {
            case 21:
                mUnk_194 = new MenuSetUpSub(u);
                break;
            case 30:
                mUnk_194 = (MenuBase *) new MenuFileSelect(u, b);
                break;
        }
    }
}

void ModeTitle::func_ov000_020fc26c(s32 a, s32 b) {
    if (b != 0) {
        mUnk_198 = a;
        mUnk_19c = b;
    } else {
        mAnimation.StoreStreamVolume(a);
    }
}

void ModeTitle::func_ov000_020fc20c() {
    s32 a;
    s32 b;
    s32 c;
    if (mUnk_19c != 0) {
        a = mAnimation.GetStreamVolume();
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
        mAnimation.StoreStreamVolume(a);
    }
}

MenuFileSelect::MenuFileSelect(const Unk020737c8D &a, s32 b)
    : MenuBase(a), mUnk_17e8(0), mUnk_17ec(0), mUnk_17f0(0), mUnk_1818(0), mUnk_1844(0), mUnk_1848(0), mUnk_185c(0),
      mUnk_1860(32, 2), mUnk_6fb0(7), mUnk_6fb4(0), mUnk_6fb8(0), mUnk_6fbc(0), mUnk_6fc0(0), mUnk_6fc4(0),
      mUnk_6fc8(0), mUnk_6ff4(0), mUnk_6ff8(0), mUnk_6ffc(0), mUnk_7000(0), mUnk_7004(0), mUnk_7006(1200), mUnk_7008(0),
      mUnk_7009(60), mUnk_700a(2), mUnk_700b(0), mUnk_700c(5), mUnk_7050(1) {
    vu16 z;
    SaveData *g;
    s32 i;
    Unk0209a3a8 t;
    Unk020fa3a0C *p;
    Unk020fa3a0C *row;
    ModeTitleMsgWindow *o;
    ModeTitleMsgWindow *x;
    u8 c1 = 0;
    ModeTitleMsgWindow *c2 = 0;
    s32 c3 = 0;
    s32 c4 = 0;
    mUnk_1840 = AllocBlock(32);
    z = 0;
    MIi_CpuClear16(z, mUnk_1840, 32);
    mUnk_1848 = AllocInRange(gRangeAllocator, 32, 0);
    QueueCallThreeArgs(gCallQueue, 103, (s32) mUnk_1840, (s32) (*mUnk_1848)->mStart, 32);
    for (i = 0; i < 10; i++) {
        mUnk_6fcc[i] = 0;
    }
    g = GetSaveData(gGameData);
    mUnk_700d = g->mRank;
    mUnk_7010 = *(u64 *) &g->mPlayStats.mUnk_004 / 60;
    MI_CpuFill8(&mUnk_7018, 0, 0x38);
    for (i = 0; i < 27; i++) {
        if (i < 16) {
            u16 c = g->mName.mChars[i];
            if (c == 0 && i < 27) {
                mUnk_7018[i] = 32;
            } else {
                mUnk_7018[i] = c;
            }
        } else {
            mUnk_7018[i] = 32;
        }
    }
    if (IsRengerNetUnlocked(gGameData) == 0) {
        if (g->mPlayStats.mIsWritten != 0) {
            mUnk_700a = 3;
        } else {
            mUnk_700a = 2;
        }
    } else {
        if (g->mPlayStats.mIsWritten != 0) {
            mUnk_700a = 1;
        } else {
            mUnk_700a = 0;
        }
    }
    if (b != 0) {
        mUnk_6fb0 = ReadSaveFile(gSaveFileMgr, OFFSET_PTR(void, this, 0x3edc), 0x30d4, 2);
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
    t.mUnk_30 = gGameData->mMessageWindowStyle;
    p = data_ov000_02101104[mUnk_700a];
    for (i = 0; i < 4; i++) {
        row = &p[i];
        if (row->mUnk_01 != 0) {
            t.mUnk_08 += row->mUnk_00;
            t.mUnk_10 = row->mUnk_01 - 2;
            o = new ModeTitleMsgWindow(&t, row->mUnk_02, c1);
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

MenuFileSelect::~MenuFileSelect() {
    s32 i;
    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
        delete mUnk_185c;
    }
    if (mUnk_6fb4 != 0) {
        FreeBlock(mUnk_6fb4);
    }
    if (mUnk_1844 != 0) {
        func_0201c970(gRegionAllocator, mUnk_1844);
        mUnk_1844 = 0;
    }
    if (mUnk_1848 != 0) {
        FreeRangeBlock(gRangeAllocator, mUnk_1848);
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
            delete mUnk_6fcc[i];
            mUnk_6fcc[i] = 0;
        }
    }
    if (mUnk_6ff4 != 0) {
        delete mUnk_6ff4;
    }
    if (mUnk_6ff8 != 0) {
        delete mUnk_6ff8;
    }
    if (mUnk_6ffc != 0) {
        delete mUnk_6ffc;
    }
    if (mUnk_7000 != 0) {
        delete mUnk_7000;
    }
    if (mUnk_6fb8 != 0) {
        FreeBlock(mUnk_6fb8);
    }
    if (mUnk_6fbc != 0) {
        FreeBlock(mUnk_6fbc);
    }
    if (mUnk_6fc0 != 0) {
        FreeBlock(mUnk_6fc0);
    }
    if (mUnk_6fc4 != 0) {
        FreeBlock(mUnk_6fc4);
    }
    if (mUnk_6fc8 != 0) {
        FreeBlock(mUnk_6fc8);
    }
    if (mUnk_17e8 != 0) {
        FreeBlock(mUnk_17e8);
    }
    if (mUnk_17ec != 0) {
        FreeBlock(mUnk_17ec);
    }
    if (mUnk_1840 != 0) {
        FreeBlock(mUnk_1840);
    }
    reg_G2S_DB_BLDCNT = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
}

s32 MenuFileSelect::func_v2() {
    u32 r5 = GetPressedKeys(&gInputMgr->mUnk_1c);
    u16 r7 = gInputMgr->mUnk_1c.mTouchX;
    u16 r8 = gInputMgr->mUnk_1c.mTouchY;
    func_0208ea0c(&mUnk_1860);
    switch (mUnk_700c) {
        case 1:
            mUnk_6fb0 = AdvanceSaveRequests(gSaveFileMgr);
            switch (mUnk_6fb0) {
                case 0: {
                    u16 *p;
                    if (mUnk_3ee0 != 0) {
                        p = GetKindText(gMessageTextMgr, 7, mUnk_3ee0);
                    } else {
                        p = GetKindText(gMessageTextMgr, 5, mUnk_3ee4);
                    }
                    if (mUnk_6fb4 == 0) {
                        mUnk_6fb4 = (u16 *) AllocBlock(0x50);
                    }
                    MIi_CpuCopy16(p, mUnk_6fb4, 0x28);
                    gMessageTextMgr->mText1 = mUnk_6fb4;
                    mUnk_700c = 5;
                    break;
                }
                case 3:
                case 4:
                case 5:
                    mUnk_700c = 2;
                    break;
            }
            break;
        case 2:
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            data_ov000_02101ec0->func_ov000_020fc26c(0, 0x2d);
            func_ov000_020fab38(0);
            func_020200cc(this, 17);
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 3;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            break;
        case 3:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            if (mUnk_6fb0 == 4) {
                mUnk_185c = ShowMessageWithArgs(6, 0x012e0066, 0, 0, 0, 0);
            } else {
                mUnk_185c = ShowMessageWithArgs(6, 0x012e006e, 0, 0, 0, 0);
            }
            func_02099b40(mUnk_185c, 4);
            mUnk_7004 = 30;
            mUnk_700c = 4;
            break;
        case 4: {
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            if (mUnk_6fb0 == 4) {
                data_020f18c8->mUnk_14604 = 0;
                break;
            }
            if (IsMessageWindowBusy(6) != 0) {
                break;
            }
            CloseMessageWindow(6);
            if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                MessageWindow *p = mUnk_185c;
                if (p != 0) {
                    p->MessageWindow::~MessageWindow();
                    ::operator delete(p);
                }
            }
            StartSubFadeToBlack(this, 30);
            EraseHazelSaveFile(gSaveFileMgr);
            mUnk_6fb0 = 7;
            mUnk_700c = 7;
            data_ov000_02101ec0->func_ov000_020fc26c(TITLE_STREAM_VOLUME_MAX, 0);
            data_ov000_02101ec0->mAnimation.RequestStream();
            break;
        }
        case 5:
            if (mUnk_7050 != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    func_ov000_020fab38(0);
                    func_ov000_020fa3cc(0);
                    func_ov000_020fa3b4(0);
                    mUnk_700c = 6;
                    FadeInSubScreen(this, 30);
                }
            } else {
                func_ov000_020fab38(1);
                func_ov000_020fa448();
                func_ov000_020fa414(0);
                func_ov000_020fa3e4(0);
                FadeInSubScreen(this, 30);
                mUnk_700c = 8;
            }
            func_020200cc(this, 30);
            break;
        case 6:
            if (mUnk_7009 != 0) {
                mUnk_7009--;
                if (mUnk_7009 == 0) {
                    if (mUnk_6ff4 != 0) {
                        if (IsObjParked(mUnk_6ff4) == 1) {
                            func_ov000_020fa3cc(0);
                            mUnk_7009 = 60;
                        } else {
                            func_ov000_020fa3cc(1);
                            mUnk_7009 = 30;
                        }
                    }
                }
            }
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            r5 &= 0x4001;
            if (r5 == 0) {
                break;
            }
            if (mUnk_6fb0 == 0) {
                mUnk_700c = 11;
                mUnk_0004.func_v2(33);
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
                data_ov000_02101ec0->func_ov000_020fc26c(0, 0x2d);
            } else {
                mUnk_700c = 7;
                mUnk_0004.func_v2(33);
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
            }
            break;
        case 7:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            func_ov000_020fab38(1);
            func_ov000_020fa448();
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            func_ov000_020fa414(0);
            func_ov000_020fa3e4(0);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 8;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            mUnk_7006 = 0x4b0;
            func_020200cc(this, 30);
            break;
        case 8: {
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            if (mUnk_7004 != 0) {
                mUnk_7004--;
                break;
            }
            mUnk_7006--;
            if (mUnk_7006 == 0) {
                mUnk_700c = 9;
                StartMainFadeToBlack(this, 30);
                StartSubFadeToBlack(this, 30);
            }
            r5 &= 0x4000;
            if ((u16) r5 == 0) {
                break;
            }
            s32 i;
            for (i = 0; i < 4; i++) {
                if (mUnk_184c[i] != 0 && mUnk_184c[i]->func_ov000_020fc9e4(r7, r8) != 0) {
                    mUnk_700b = mUnk_184c[i]->mUnk_108;
                    func_ov000_020fac28(i, 1);
                    Unk020fa3a0C *row = &data_ov000_02101104[mUnk_700a][i];
                    u32 a = row->mUnk_04;
                    if (a != 0 || row->mUnk_08 != 0) {
                        u32 b = row->mUnk_08;
                        reg_G2S_DB_WIN0H = 255;
                        reg_G2S_DB_WIN0V = ((a << 8) & 0xff00) | (b & 255);
                        u32 w = (reg_G2S_DB_WININ & ~0x3f) | 0x1f;
                        reg_G2S_DB_WININ = w | 0x20;
                        reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x1f;
                        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
                        G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 16, -8);
                    }
                }
            }
            if (mUnk_700b == 0) {
                break;
            }
            mUnk_700c = 10;
            mUnk_0004.func_v2(33);
            switch (mUnk_700b) {
                case 2:
                    if (mUnk_700a == 1 || mUnk_700a == 3) {
                        func_0208cca4(this, 0, 1, 30, 0);
                        mUnk_700c = 21;
                        break;
                    }
                case 1:
                case 4:
                    data_ov000_02101ec0->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    break;
                case 3:
                    func_0208cca4(this, 0, 1, 30, 0);
                    break;
            }
            break;
        }
        case 9:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            func_ov000_020fab38(0);
            func_ov000_020fa3cc(0);
            func_ov000_020fa3b4(0);
            func_ov000_020fa414(1);
            func_ov000_020fa3e4(1);
            reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
            mUnk_700c = 6;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            mUnk_7009 = 60;
            mUnk_7004 = 30;
            break;
        case 10:
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            if (mUnk_700b == 3) {
                return 21;
            }
            return 26;
        case 11:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            func_020200cc(this, 19);
            func_ov000_020fa3cc(1);
            func_ov000_020fa3b4(1);
            mUnk_7004 = 30;
            reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
            mUnk_700c = 12;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            break;
        case 12:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_185c = ShowMessageWithArgs(6, 0x012e002f, 0, 0, 0, 0);
            func_02099b40(mUnk_185c, 4);
            mUnk_700c = 13;
            break;
        case 13:
            if (IsMessageWindowBusy(6) == 0) {
                break;
            }
            func_0208ee58(&mUnk_1860, 15, 128, 96, 30, 0);
            mUnk_700c = 14;
            break;
        case 14: {
            s32 t = func_v9(r7, r8);
            switch (t) {
                case 14:
                    mUnk_0004.func_v2(36);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 15;
                    CloseMessageWindow(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        MessageWindow *p = mUnk_185c;
                        if (p != 0) {
                            p->MessageWindow::~MessageWindow();
                            ::operator delete(p);
                        }
                    }
                    break;
                case 15:
                    mUnk_0004.func_v2(37);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 17;
                    CloseMessageWindow(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        MessageWindow *p = mUnk_185c;
                        if (p != 0) {
                            p->MessageWindow::~MessageWindow();
                            ::operator delete(p);
                        }
                    }
            }
            break;
        }
        case 15:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            data_ov000_02101ec0->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
            StartMainFadeToBlack(this, 60);
            StartSubFadeToBlack(this, 60);
            mUnk_700c = 16;
            break;
        case 16:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            ApplySaveData(gGameData, OFFSET_PTR(SaveData, this, 0x3edc));
            EraseHazelSaveFile(gSaveFileMgr);
            mUnk_700b = 1;
            mUnk_700c = 10;
            break;
        case 17:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_185c = ShowMessageWithArgs(6, 0x012e0031, 0, 0, 0, 0);
            func_02099b40(mUnk_185c, 4);
            mUnk_700c = 18;
            break;
        case 18:
            if (IsMessageWindowBusy(6) == 0) {
                break;
            }
            func_0208ee58(&mUnk_1860, 15, 128, 96, 30, 0);
            mUnk_700c = 19;
            break;
        case 19: {
            s32 t = func_v9(r7, r8);
            switch (t) {
                case 14:
                    mUnk_0004.func_v2(36);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 20;
                    CloseMessageWindow(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        MessageWindow *p = mUnk_185c;
                        if (p != 0) {
                            p->MessageWindow::~MessageWindow();
                            ::operator delete(p);
                        }
                    }
                    break;
                case 15:
                    mUnk_0004.func_v2(37);
                    func_0208e938(&mUnk_1860, (s8) (u8) t, 6, 6, 2, 10, 5);
                    mUnk_700c = 12;
                    CloseMessageWindow(6);
                    if (func_02098a3c(data_020f4754, mUnk_185c) != 0) {
                        MessageWindow *p = mUnk_185c;
                        if (p != 0) {
                            p->MessageWindow::~MessageWindow();
                            ::operator delete(p);
                        }
                    }
            }
            break;
        }
        case 20:
            if (func_0208e8e8(&mUnk_1860) != 0) {
                break;
            }
            mUnk_700c = 7;
            StartSubFadeToBlack(this, 30);
            EraseHazelSaveFile(gSaveFileMgr);
            mUnk_6fb0 = 7;
            data_ov000_02101ec0->func_ov000_020fc26c(TITLE_STREAM_VOLUME_MAX, 0);
            data_ov000_02101ec0->mAnimation.RequestStream();
            break;
        case 21:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            if (IsSubScreenFadeDone(this) == 0) {
                break;
            }
            mUnk_700c = 22;
            FadeInMainScreen(this, 30);
            FadeInSubScreen(this, 30);
            func_020200cc(this, 1);
            if (IsRengerNetUnlocked(gGameData) != 0) {
                mUnk_185c = ShowMessageWithArgs(6, 0x00d4008d, 0, 0, 0, 0);
            } else {
                mUnk_185c = ShowMessageWithArgs(6, 0x00d4008b, 0, 0, 0, 0);
            }
            func_02099b40(mUnk_185c, 4);
            break;
        case 22:
            if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
                mUnk_700c = 23;
            }
        case 23:
            if (IsMessageWindowBusy(6) != 0) {
                break;
            }
            r5 &= 0x4000;
            if ((u16) r5 == 0) {
                break;
            }
            mUnk_700c = 10;
            mUnk_700b = 2;
            data_ov000_02101ec0->mAnimation.FadeOutStream(TITLE_STREAM_FADE_FRAMES);
            StartMainFadeToBlack(this, 60);
            StartSubFadeToBlack(this, 60);
            break;
    }
    return 30;
}

static inline s32 func_020fa5ac_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fa5ac_inline2(CompressibleFile *f, s32 n) {
    return (((GetFileDataSize(f) >> 2) + 1) << 2) * n;
}

static inline Unk020f4fd0 *func_020fa448_inline() {
    CompressibleFile f;
    u32 n;
    const char *s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    FontData *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov000_021010f4;
        for (i = 0; i < 1; i++) {
            h = &data_ov000_021010f4[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (FontData *) ::operator new(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mCellWidth = e->mUnk_0c;
            r->mGlyphHeight = b;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            r->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&f, s);
            n = GetFileDataSize(&f);
            r->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (func_020fa5ac_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

s32 MenuFileSelect::func_v5() {
    return IsSubScreenFadeDone(this);
}

void MenuFileSelect::func_v4() {
    StartSubFadeToBlack(this, 10);
}

s32 MenuFileSelect::func_v9(s32 a, s32 b) {
    if (func_0208e8bc(&mUnk_1860)) {
        if (GetPressedKeys(&gInputMgr->mUnk_1c) & 0x4000) {
            s32 r = func_0208ea70(&mUnk_1860, a, b);
            if (r != 0) {
                return r;
            }
        }
        if (gMenuKeysEnabled == 1 && mUnk_1860.mUnk_6c == 0) {
            if (GetPressedKeys(&gInputMgr->mUnk_1c) & 1) {
                return 14;
            }
            if (GetPressedKeys(&gInputMgr->mUnk_1c) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void MenuFileSelect::func_ov000_020fac28(s32 a, s32 b) {
    Unk020fa3a0C *p = data_ov000_02101104[mUnk_700a];
    u16 c;
    u16 d;
    u16 e;
    ModeTitleMsgWindow **q;
    ModeTitleMsgWindow *r;
    s8 *t;
    s8 *u;
    s32 n;
    MessageArgs *f;
    if (mUnk_7010 >= 0x57e40) {
        d = 99;
        e = 59;
    } else {
        c = mUnk_7010 / 60;
        d = c / 60;
        e = c % 60;
    }
    q = (ModeTitleMsgWindow **) ((u8 *) mUnk_184c + a * 4);
    r = *q;
    if (r != 0) {
        n = a * 12;
        t = &p->mUnk_03 + n;
        u = t;
        if (*t == 1) {
            r->mUnk_1c.mText1 = mUnk_7018;
            (*q)->mUnk_1c.mNumber1 = d;
            (*q)->mUnk_1c.mNumber2 = e;
            f = &(*q)->mUnk_1c;
            f->mNoZeroPad = 0;
            f->mDigitCount = 2;
            ModeTitleMsgWindow *m = *q;
            m->mUnk_57 = 1;
            m->mUnk_58 = 1;
        } else {
            r->mUnk_57 = 1;
            r->mUnk_58 = 0;
        }
        func_02099c90(mUnk_184c[a], 5, 0);
        mUnk_184c[a]->Reset();
        func_02099e20(mUnk_184c[a], data_ov000_02101128[u[0]]);
        func_02098a58(data_020f4754, mUnk_184c[a]->mUnk_4e);
        if (b != 0) {
            func_0209a054(*q, 0);
        }
    }
}

void MenuFileSelect::func_ov000_020fab38(s32 a) {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    ClearDataFile(&u);
    InitFile(&f);
    if (mUnk_17e8 == 0) {
        mUnk_17e8 = AllocBlock(0x1400);
    }
    if (a == 0) {
        OpenCompressibleFile(&f, "mainmenu/menu_saveblack.dat");
    } else {
        OpenCompressibleFile(&f, "mainmenu/menu_save2.dat");
    }
    ReadFileData(&f, mUnk_17e8, 0);
    DC_FlushRange(mUnk_17e8, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_17e8, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    p->mChars->mSize = 0x60;
    SetBgScreenEntryCount(&mUnk_17f0, 0x400);
    SetBgScreenMap(&mUnk_17f0, mUnk_07e8);
    InitBg(&mUnk_17f0, 5, 0x8000, 0x60, 0x400);
    SetupBg(&mUnk_17f0, p, 5, 0, 0);
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFileSelect::func_ov000_020faa54() {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/menu_save.dat");
    if (mUnk_17ec == 0) {
        mUnk_17ec = AllocBlock(func_020fa5ac_inline2(&f, 1));
    }
    ReadFileData(&f, mUnk_17ec, 0);
    DC_FlushRange(mUnk_17ec, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_17ec, GetFileDataSize(&f));
    p = (BgDesc *) FindDataFileEntry(&u, "menu_saveDesc");
    SetBgScreenEntryCount(&mUnk_1818, 0x400);
    SetBgScreenMap(&mUnk_1818, mUnk_0fe8);
    InitBg(&mUnk_1818, 7, 0x1000, 0x20, 0x400);
    SetupBg(&mUnk_1818, p, 7, 0, 0);
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFileSelect::func_ov000_020fa5ac() {
    DataFile u;
    CompressibleFile f;
    s32 i;
    s32 k;
    u8 *p;
    const char *v1;
    ClearDataFile(&u);
    InitFile(&f);
    if (mUnk_700a == 3 || mUnk_700a == 1) {
        if (mUnk_700d != 0) {
            if (mUnk_6fb8 == 0) {
                OpenCompressibleFile(&f, "menu/icon_rangerrank.dat");
                mUnk_6fb8 = AllocBlock(func_020fa5ac_inline2(&f, 1));
                ReadFileData(&f, mUnk_6fb8, 0);
                DC_FlushRange(mUnk_6fb8, GetFileDataSize(&f));
                LoadDataFileData(&u, mUnk_6fb8, GetFileDataSize(&f));
                p = FindDataFileEntry(&u, v1 = "standObjDesc");
                mUnk_6fcc[0] = new Obj(32);
                SetObjDesc(mUnk_6fcc[0], (s32) p, 0, 1);
                SetObjAnim(mUnk_6fcc[0], 0);
                func_02029ee4(mUnk_6fcc[0], 2);
                SetObjPosition(mUnk_6fcc[0], 0x44, 0x2e);
                SetObjParked(mUnk_6fcc[0], 1);
                for (i = 1; i < mUnk_700d; i++) {
                    mUnk_6fcc[i] = new Obj(*mUnk_6fcc[0]);
                    SetObjAnim(mUnk_6fcc[i], i);
                    SetObjPosition(mUnk_6fcc[i], i * 18 + 0x44, 0x2e);
                }
            }
        }
    }
    if (mUnk_700a <= 1) {
        if (mUnk_6fc4 == 0) {
            OpenCompressibleFile(&f, "mainmenu/wireless_on.dat");
            mUnk_6fc4 = AllocBlock(func_020fa5ac_inline2(&f, 1));
            ReadFileData(&f, mUnk_6fc4, 0);
            DC_FlushRange(mUnk_6fc4, GetFileDataSize(&f));
            LoadDataFileData(&u, mUnk_6fc4, GetFileDataSize(&f));
            p = GetDataFileEntry(&u, 0);
            mUnk_6ffc = new Obj(32);
            SetObjDesc(mUnk_6ffc, (s32) p, 1, 1);
            SetObjAnim(mUnk_6ffc, 0);
            func_02029ee4(mUnk_6ffc, 2);
            if (mUnk_700a == 0) {
                SetObjPosition(mUnk_6ffc, 0xe0, 0x30);
            } else if (mUnk_700a == 1) {
                SetObjPosition(mUnk_6ffc, 0xe0, 0x70);
            }
            SetObjParked(mUnk_6ffc, 1);
        }
        for (i = 0; i < 7; i++) {
            k = i + DELIVERY_MISSION_FIRST_ID;
            if (IsDeliveryMissionUnlocked(gGameData, k) != 0 && IsDeliveryMissionNew(gGameData, k) != 0) {
                if (mUnk_6fc8 == 0) {
                    OpenCompressibleFile(&f, "mainmenu/icon_rnet_obj.dat");
                    mUnk_6fc8 = AllocBlock(func_020fa5ac_inline2(&f, 1));
                    ReadFileData(&f, mUnk_6fc8, 0);
                    DC_FlushRange(mUnk_6fc8, GetFileDataSize(&f));
                    LoadDataFileData(&u, mUnk_6fc8, GetFileDataSize(&f));
                    p = GetDataFileEntry(&u, 0);
                    mUnk_7000 = new Obj(32);
                    SetObjDesc(mUnk_7000, (s32) p, 2, 1);
                    SetObjAnim(mUnk_7000, 2);
                    func_02029ee4(mUnk_7000, 2);
                    if (mUnk_700a == 0) {
                        SetObjPosition(mUnk_7000, 0xc0, 0x30);
                    } else if (mUnk_700a == 1) {
                        SetObjPosition(mUnk_7000, 0xc0, 0x70);
                    }
                    SetObjParked(mUnk_7000, 1);
                }
                break;
            }
        }
    }
    if (mUnk_6fbc == 0) {
        OpenCompressibleFile(&f, "mainmenu/icon_save.dat");
        mUnk_6fbc = AllocBlock(func_020fa5ac_inline2(&f, 1));
        ReadFileData(&f, mUnk_6fbc, 0);
        DC_FlushRange(mUnk_6fbc, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_6fbc, GetFileDataSize(&f));
        p = FindDataFileEntry(&u, v1);
        mUnk_6ff4 = new Obj(32);
        SetObjDesc(mUnk_6ff4, (s32) p, 0, 1);
        SetObjAnim(mUnk_6ff4, 0);
        func_02029ee4(mUnk_6ff4, 1);
        SetObjParked(mUnk_6ff4, 1);
        SetObjPosition(mUnk_6ff4, 0x80, 0x57);
    }
    if (mUnk_6fc0 == 0) {
        OpenCompressibleFile(&f, "mainmenu/icon_save_select.dat");
        mUnk_6fc0 = AllocBlock(func_020fa5ac_inline2(&f, 1));
        ReadFileData(&f, mUnk_6fc0, 0);
        DC_FlushRange(mUnk_6fc0, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_6fc0, GetFileDataSize(&f));
        p = FindDataFileEntry(&u, v1);
        mUnk_6ff8 = new Obj(32);
        SetObjDesc(mUnk_6ff8, (s32) p, 0, 1);
        SetObjAnim(mUnk_6ff8, 0);
        func_02029ee4(mUnk_6ff8, 1);
        SetObjParked(mUnk_6ff8, 1);
        SetObjPosition(mUnk_6ff8, 0x80, 0x90);
        RewindObjAnim(mUnk_6ff8);
    }
    if (func_020fa5ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFileSelect::func_ov000_020fa448() {
    Unk020f4fd0 *g;
    u32 *q;
    SetTextBuffer(&mUnk_07c4, 20, 3, &mUnk_0044);
    g = func_020fa448_inline();
    SetTextFont(&mUnk_07c4, g->mUnk_00);
    SetTextColors(&mUnk_07c4, 1, 2, 3);
    mUnk_07c4.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_07c4, 0, 3);
    SetTextSpacing(&mUnk_07c4, 0, 3);
    ClearTextBuffer(&mUnk_07c4);
    PrintTextCentered(&mUnk_07c4, GetKindText(gMessageTextMgr, 22, 0xd40084));
    DC_FlushRange(mUnk_07c4.mPixels, mUnk_07c4.mPixelsSize);
    q = mUnk_07c4.mPixels;
    LoadBG1CharSub(q, GetBlockOffset(GetBgCharsBlock(&mUnk_17f0)) + 0x60, mUnk_07c4.mPixelsSize);
}

void MenuFileSelect::func_ov000_020fa414(s32 b) {
    s32 i;
    for (i = 0; i < mUnk_700d; i++) {
        if (mUnk_6fcc[i] != 0) {
            SetObjParked(mUnk_6fcc[i], b);
        }
    }
}

void MenuFileSelect::func_ov000_020fa3e4(s32 b) {
    if (mUnk_6ffc != 0) {
        SetObjParked(mUnk_6ffc, b);
    }
    if (mUnk_7000 != 0) {
        SetObjParked(mUnk_7000, b);
    }
}

void MenuFileSelect::func_ov000_020fa3cc(s32 b) {
    if (mUnk_6ff4 != 0) {
        SetObjParked(mUnk_6ff4, b);
    }
}

void MenuFileSelect::func_ov000_020fa3b4(s32 b) {
    if (mUnk_6ff8 != 0) {
        SetObjParked(mUnk_6ff8, b);
    }
}

s32 MenuFileSelect::func_v7() {
    return mUnk_700b;
}

s32 MenuFileSelect::func_v6() {
    return 30;
}

void MenuFileSelect::func_v3() {}
