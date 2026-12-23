#include "main/code_0202ad04.h"
#include "main/code_0202c330.h"
#include "registers.h"

BgMgr *gBgMgr;

#pragma thumb off

BgMgrBase::BgMgrBase() {
    mBgListHead = NULL;
}

BgMgr::BgMgr() {
    gBgMgr = this;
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
    BgCntWord bg0Cnt;
    volatile BgCntWord bg0Read;
    BgCntWord bg1Read;
    BgCntWord bg1Cnt;
    bg0Read.mRaw = reg_G2_BG0CNT;
    bg0Read.mSignedRaw;
    bg0Cnt.mRaw = bg0Read.mRaw;
    LookupBg32To64Size(bg0Cnt.mFields.mScreenSize, &mBgSizes[0]);
    bg1Read.mRaw = reg_G2_BG1CNT;
    ((volatile BgCntWord &) bg1Read).mSignedRaw;
    bg1Cnt = bg1Read;
    LookupBg32To64Size(bg1Cnt.mFields.mScreenSize, &mBgSizes[1]);
}

void BgMgr::RefreshMainBg2Size() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3Size() {
    BgCntWord cnt = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SquareSize() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[2]);
}

void BgMgr::RefreshMainBg3SquareSize() {
    BgCntWord cnt = MakeBgCntWord(reg_G2_BG3CNT);
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[3]);
}

void BgMgr::RefreshMainBg2SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    volatile BgCntWord squareRead;
    volatile BgCntWord otherRead;
    if ((reg_G2_BG2CNT & 0x84) == 0) {
        squareRead.mRaw = reg_G2_BG2CNT;
        squareRead.mSignedRaw;
        squareCnt.mRaw = squareRead.mRaw;
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[2]);
    } else {
        otherRead.mRaw = reg_G2_BG2CNT;
        otherRead.mSignedRaw;
        otherCnt.mRaw = otherRead.mRaw;
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[2]);
    }
}

void BgMgr::RefreshMainBg3SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    if ((reg_G2_BG3CNT & 0x84) == 0) {
        squareCnt = MakeBgCntWord(reg_G2_BG3CNT);
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[3]);
    } else {
        otherCnt = MakeBgCntWord(reg_G2_BG3CNT);
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[3]);
    }
}

void BgMgr::RefreshSubBg01Sizes() {
    BgCntWord bg0Cnt;
    volatile BgCntWord bg0Read;
    BgCntWord bg1Read;
    BgCntWord bg1Cnt;
    bg0Read.mRaw = reg_G2S_DB_BG0CNT;
    bg0Cnt.mRaw = bg0Read.mRaw;
    LookupBg32To64Size(bg0Cnt.mFields.mScreenSize, &mBgSizes[4]);
    bg1Read.mRaw = reg_G2S_DB_BG1CNT;
    ((volatile BgCntWord &) bg1Read).mSignedRaw;
    bg1Cnt = bg1Read;
    LookupBg32To64Size(bg1Cnt.mFields.mScreenSize, &mBgSizes[5]);
}

void BgMgr::RefreshSubBg2Size() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2S_DB_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3Size() {
    BgCntWord cnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg32To64Size(cnt.mFields.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SquareSize() {
    BgCntWord cnt;
    volatile BgCntWord read;
    read.mRaw = reg_G2S_DB_BG2CNT;
    read.mSignedRaw;
    cnt.mRaw = read.mRaw;
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[6]);
}

void BgMgr::RefreshSubBg3SquareSize() {
    BgCntWord cnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
    LookupBg16To128Size(cnt.mFields.mScreenSize, &mBgSizes[7]);
}

void BgMgr::RefreshSubBg2SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    volatile BgCntWord squareRead;
    volatile BgCntWord otherRead;
    if ((reg_G2S_DB_BG2CNT & 0x84) == 0) {
        squareRead.mRaw = reg_G2S_DB_BG2CNT;
        squareRead.mSignedRaw;
        squareCnt.mRaw = squareRead.mRaw;
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[6]);
    } else {
        otherRead.mRaw = reg_G2S_DB_BG2CNT;
        otherRead.mSignedRaw;
        otherCnt.mRaw = otherRead.mRaw;
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[6]);
    }
}

void BgMgr::RefreshSubBg3SizeByCnt() {
    BgCntWord squareCnt;
    BgCntWord otherCnt;
    if ((reg_G2S_DB_BG3CNT & 0x84) == 0) {
        squareCnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        BgMgrLookupBg16To128Size(squareCnt.mFields.mScreenSize, &mBgSizes[7]);
    } else {
        otherCnt = MakeBgCntWord(reg_G2S_DB_BG3CNT);
        LookupBg16To64Size(otherCnt.mFields.mScreenSize, &mBgSizes[7]);
    }
}

// Rereads both display controls and works out each background's size.
void BgMgr::RefreshBgSizes() {
    u32 mainValue = reg_GX_DISPCNT;
    volatile u32 mainRead = mainValue;
    mainRead;
    mMainDispCnt.mRaw = mainValue;
    u32 subValue = reg_GXS_DB_DISPCNT;
    volatile u32 subRead = subValue;
    subRead;
    mSubDispCnt.mRaw = subValue;
    // The BG mode decides what kind of layers two and three are.
    switch (mMainDispCnt.mFields.mBgMode) {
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
    switch (mSubDispCnt.mFields.mBgMode) {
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
