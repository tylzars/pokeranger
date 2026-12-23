#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct SegmentDefView {
    /* 0x00 */ u16 mPart;
    /* 0x02 */ u8 pad_02[10];
};

struct SegmentChainDataView {
    /* 0x00 */ u16 mSegmentCount;
    /* 0x02 */ u8 pad_02[0x6];
    /* 0x08 */ SegmentDefView *mSegmentDefs;
};

struct SegmentAnimatorView {
    /* 0x00 */ void *mBillboard;
    /* 0x04 */ void *mAnimation;
    /* 0x08 */ u8 pad_08[0x20];
};

struct SegmentChainView {
    /* 0x000 */ SegmentChainDataView *mData;
    /* 0x004 */ UnkStruct_020346f0 *mOwner;
    /* 0x008 */ void *mBillboards[10];
    /* 0x030 */ u8 mAnimations[0x20];
    /* 0x050 */ u16 mDistanceMoved;
    /* 0x052 */ u16 mUnk_052;
    /* 0x054 */ Vec3 mLastOwnerPos;
    /* 0x060 */ u8 mUnk_060[0x5];
    /* 0x065 */ u8 mFlags;
    /* 0x066 */ u8 mAnimSet;
    /* 0x067 */ u8 pad_067[0x1ad];
    /* 0x214 */ SegmentAnimatorView mSegments[1];
};

void SetSegmentAnimation(SegmentChainView *chain, s32 animSet, s32 index, s32 advance);
