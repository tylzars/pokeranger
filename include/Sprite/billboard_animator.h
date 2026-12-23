#pragma once

#include "types.h"
#include "Sprite/billboard.h"

struct Billboard;
struct ObjDescEntry;

struct BillboardAnimator;

void ResetBillboardAnimator(BillboardAnimator *anim);

// Steps a billboard's animation at its own rate and picks the direction from an angle.
struct BillboardAnimator {
    BillboardAnimator() {
        ResetBillboardAnimator(this);
    }
    ~BillboardAnimator() {}

    /* 0x00 */ Billboard *mBillboard;
    /* 0x04 */ ObjDescEntry **mDataTable;
    /* 0x08 */ u8 mIsDirectionSet;
    /* 0x09 */ u8 pad_09;
    /* 0x0a */ s16 mAnimId;
    /* 0x0c */ s16 mPrevAnimId;
    /* 0x0e */ s16 mFrameIndex;
    /* 0x10 */ s16 mPrevFrameIndex;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ s32 mPlayRate;
    /* 0x18 */ s32 mFrameFraction;
    /* 0x1c */ s32 mAngle;
    /* 0x20 */ u32 mDirectionMode;
    /* 0x24 */ s32 mUnk_24;
};

void AdvanceBillboardAnimator(BillboardAnimator *anim);

void UpdateBillboardDirection(BillboardAnimator *anim);
