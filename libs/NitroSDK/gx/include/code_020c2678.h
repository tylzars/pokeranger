#pragma once

#include "types.h"

typedef struct VramBankMasks {
    /* 00 */ u16 mLcdc;
    /* 02 */ u16 mBg;
    /* 04 */ u16 mObj;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mTex;
    /* 0a */ u16 mTexPltt;
    /* 0c */ u16 mClearImage;
    /* 0e */ u16 mBgExtPltt;
    /* 10 */ u16 mObjExtPltt;
    /* 12 */ u16 mSubBg;
    /* 14 */ u16 mSubObj;
    /* 16 */ u16 mSubBgExtPltt;
    /* 18 */ u16 mSubObjExtPltt;
} VramBankMasks;

#ifdef __cplusplus
extern "C" {
#endif

u32 resetBankForX_(u16 *group);

#ifdef __cplusplus
}
#endif
