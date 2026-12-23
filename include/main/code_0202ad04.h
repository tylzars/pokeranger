#pragma once

#include "types.h"

struct Bg;

struct BgCntBits {
    /* 00 */ u16 : 14;
    /* 00 */ u16 mScreenSize : 2;
};

union BgCntWord {
    /* 00 */ u16 mRaw;
    /* 00 */ BgCntBits mFields;
    /* 00 */ s16 mSignedRaw;
};

typedef struct BgMapSize {
    /* 00 */ u16 mWidth;
    /* 02 */ u16 mHeight;
    /* 04 */ s32 mNextBlockOffset;
} BgMapSize;

void LookupBg16To64Size(u32 sizeCode, BgMapSize *size);
void BgMgrLookupBg16To128Size(u32 sizeCode, BgMapSize *size);
void LookupBg16To128Size(u32 sizeCode, BgMapSize *size);
void LookupBg32To64Size(u32 sizeCode, BgMapSize *size);

class BgMgrBase {
public:
    BgMgrBase();
    virtual ~BgMgrBase();

    /* 04 */ Bg *mBgListHead;
};

struct DispCntBits {
    /* 00 */ u32 mBgMode : 3;
    /* 00 */ u32 : 29;
};

union DispCntWord {
    /* 00 */ u32 mRaw;
    /* 00 */ DispCntBits mFields;
};

class BgMgr : public BgMgrBase {
public:
    BgMgr();
    virtual ~BgMgr();
    void RefreshBgSizes();
    void RefreshSubBg3SizeByCnt();
    void RefreshSubBg2SizeByCnt();
    void RefreshSubBg3SquareSize();
    void RefreshSubBg2SquareSize();
    void RefreshSubBg3Size();
    void RefreshSubBg2Size();
    void RefreshSubBg01Sizes();
    void RefreshMainBg3SizeByCnt();
    void RefreshMainBg2SizeByCnt();
    void RefreshMainBg3SquareSize();
    void RefreshMainBg2SquareSize();
    void RefreshMainBg3Size();
    void RefreshMainBg2Size();
    void RefreshMainBg01Sizes();

    /* 08 */ BgMapSize mBgSizes[8];
    /* 48 */ DispCntWord mMainDispCnt;
    /* 4c */ DispCntWord mSubDispCnt;
};

extern BgMgr *gBgMgr;
