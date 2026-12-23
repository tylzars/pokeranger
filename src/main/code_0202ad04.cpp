#include "main/code_0202ad04.h"
#include "main/code_0202c330.h"
#include "registers.h"

BgMgr *data_020f3988;

#pragma thumb off

BgMgrBase::BgMgrBase() {
    mUnk_04 = 0;
}

BgMgr::BgMgr() {
    data_020f3988 = this;
    RefreshBgSizes();
}

static inline BgCntWord MakeBgCntWord(u16 value) {
    BgCntWord word;
    word.mRaw = value;
    return word;
}

// Each lookup turns a layer's size code into its width, height and next block offset.
void LookupBg32To64Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 64;
            size->mHeight = 32;
            size->mNextBlockOffset = 1984;
            break;
        case 2:
            size->mWidth = 32;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 1984;
            break;
    }
}

void LookupBg16To128Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 128;
            size->mHeight = 128;
            size->mNextBlockOffset = 0;
            break;
    }
}

void BgMgrLookupBg16To128Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 128;
            size->mHeight = 128;
            size->mNextBlockOffset = 0;
            break;
    }
}

void LookupBg16To64Size(u32 sizeCode, BgMapSize *size) {
    switch (sizeCode) {
        case 0:
            size->mWidth = 16;
            size->mHeight = 16;
            size->mNextBlockOffset = 0;
            break;
        case 1:
            size->mWidth = 32;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 2:
            size->mWidth = 64;
            size->mHeight = 32;
            size->mNextBlockOffset = 0;
            break;
        case 3:
            size->mWidth = 64;
            size->mHeight = 64;
            size->mNextBlockOffset = 0;
            break;
    }
}

void BgMgr::RefreshMainBg01Sizes() {
    BgCntWord b1;
    volatile BgCntWord a1;
    BgCntWord a2;
    BgCntWord b2;
    a1.mRaw = reg_G2_BG0CNT;
    a1.mUnk_00S;
    b1.mRaw = a1.mRaw;
    LookupBg32To64Size(b1.mUnk_00C.mScreenSize, &mBgSizes[0]);
    a2.mRaw = reg_G2_BG1CNT;
    ((volatile BgCntWord &) a2).mUnk_00S;
    b2 = a2;
    LookupBg32To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[1]);
}

void BgMgr::RefreshMainBg2Size() {
    BgCntWord b;
    volatile BgCntWord a;
    a.mRaw = reg_G2_BG2CNT;
    a.mUnk_00S;
    b.mRaw = a.mRaw;
    LookupBg32To64Size(b.mUnk_00C.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3Size() {
    BgCntWord b = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg32To64Size(b.mUnk_00C.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SquareSize() {
    BgCntWord b;
    volatile BgCntWord a;
    a.mRaw = reg_G2_BG2CNT;
    a.mUnk_00S;
    b.mRaw = a.mRaw;
    LookupBg16To128Size(b.mUnk_00C.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3SquareSize() {
    BgCntWord b = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg16To128Size(b.mUnk_00C.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SizeByCnt() {
    BgCntWord b1;
    BgCntWord b2;
    volatile BgCntWord a1;
    volatile BgCntWord a2;
    if ((reg_G2_BG2CNT & 0x84) == 0) {
        a1.mRaw = reg_G2_BG2CNT;
        a1.mUnk_00S;
        b1.mRaw = a1.mRaw;
        BgMgrLookupBg16To128Size(b1.mUnk_00C.mScreenSize, &mBgSizes[2]);
    } else {
        a2.mRaw = reg_G2_BG2CNT;
        a2.mUnk_00S;
        b2.mRaw = a2.mRaw;
        LookupBg16To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[2]);
    }
}

void BgMgr::RefreshMainBg3SizeByCnt() {
    BgCntWord b1;
    BgCntWord b2;
    if ((reg_G2_BG3CNT & 0x84) == 0) {
        b1 = MakeBgCntWord(reg_G2_BG3CNT);
        BgMgrLookupBg16To128Size(b1.mUnk_00C.mScreenSize, &mBgSizes[3]);
    } else {
        b2 = MakeBgCntWord(reg_G2_BG3CNT);
        LookupBg16To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[3]);
    }
}

void BgMgr::RefreshSubBg01Sizes() {
    BgCntWord b1;
    volatile BgCntWord a1;
    BgCntWord a2;
    BgCntWord b2;
    a1.mRaw = reg_G2S_DB_BG0CNT;
    b1.mRaw = a1.mRaw;
    LookupBg32To64Size(b1.mUnk_00C.mScreenSize, &mBgSizes[4]);
    a2.mRaw = reg_G2S_DB_BG1CNT;
    ((volatile BgCntWord &) a2).mUnk_00S;
    b2 = a2;
    LookupBg32To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[5]);
}

void BgMgr::RefreshSubBg2Size() {
    BgCntWord b;
    volatile BgCntWord a;
    a.mRaw = reg_G2S_DB_BG2CNT;
    a.mUnk_00S;
    b.mRaw = a.mRaw;
    LookupBg32To64Size(b.mUnk_00C.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3Size() {
    BgCntWord b = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg32To64Size(b.mUnk_00C.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SquareSize() {
    BgCntWord b;
    volatile BgCntWord a;
    a.mRaw = reg_G2S_DB_BG2CNT;
    a.mUnk_00S;
    b.mRaw = a.mRaw;
    LookupBg16To128Size(b.mUnk_00C.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3SquareSize() {
    BgCntWord b = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg16To128Size(b.mUnk_00C.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SizeByCnt() {
    BgCntWord b1;
    BgCntWord b2;
    volatile BgCntWord a1;
    volatile BgCntWord a2;
    if ((reg_G2S_DB_BG2CNT & 0x84) == 0) {
        a1.mRaw = reg_G2S_DB_BG2CNT;
        a1.mUnk_00S;
        b1.mRaw = a1.mRaw;
        BgMgrLookupBg16To128Size(b1.mUnk_00C.mScreenSize, &mBgSizes[6]);
    } else {
        a2.mRaw = reg_G2S_DB_BG2CNT;
        a2.mUnk_00S;
        b2.mRaw = a2.mRaw;
        LookupBg16To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[6]);
    }
}

void BgMgr::RefreshSubBg3SizeByCnt() {
    BgCntWord b1;
    BgCntWord b2;
    if ((reg_G2S_DB_BG3CNT & 0x84) == 0) {
        b1 = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        BgMgrLookupBg16To128Size(b1.mUnk_00C.mScreenSize, &mBgSizes[7]);
    } else {
        b2 = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        LookupBg16To64Size(b2.mUnk_00C.mScreenSize, &mBgSizes[7]);
    }
}

void BgMgr::RefreshBgSizes() {
    u32 mainValue = reg_GX_DISPCNT;
    volatile u32 mainRead = mainValue;
    mainRead;
    mMainDispCnt.mRaw = mainValue;
    u32 subValue = reg_GXS_DB_DISPCNT;
    volatile u32 subRead = subValue;
    subRead;
    mSubDispCnt.mRaw = subValue;
    switch (mMainDispCnt.mUnk_00C.mBgMode) {
        case 0:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3Size();
            break;
        case 1:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3SquareSize();
            break;
        case 2:
            RefreshMainBg01Sizes();
            RefreshMainBg2SquareSize();
            RefreshMainBg3SquareSize();
            break;
        case 3:
            RefreshMainBg01Sizes();
            RefreshMainBg2Size();
            RefreshMainBg3SizeByCnt();
            break;
        case 4:
            RefreshMainBg01Sizes();
            RefreshMainBg2SquareSize();
            RefreshMainBg3SizeByCnt();
            break;
        case 5:
            RefreshMainBg01Sizes();
            RefreshMainBg2SizeByCnt();
            RefreshMainBg3SizeByCnt();
            break;
    }
    switch (mSubDispCnt.mUnk_00C.mBgMode) {
        case 0:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3Size();
            break;
        case 1:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3SquareSize();
            break;
        case 2:
            RefreshSubBg01Sizes();
            RefreshSubBg2SquareSize();
            RefreshSubBg3SquareSize();
            break;
        case 3:
            RefreshSubBg01Sizes();
            RefreshSubBg2Size();
            RefreshSubBg3SizeByCnt();
            break;
        case 4:
            RefreshSubBg01Sizes();
            RefreshSubBg2SquareSize();
            RefreshSubBg3SizeByCnt();
            break;
        case 5:
            RefreshSubBg01Sizes();
            RefreshSubBg2SizeByCnt();
            RefreshSubBg3SizeByCnt();
            break;
    }
}

void Bg::func_v3() {}

void Bg::func_v2() {}
