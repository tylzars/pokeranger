#pragma once

#include "types.h"

class UnkStruct_020346f0;
struct Billboard;

struct SegmentDef {
    /* 00 */ u8 pad_00[4];
    /* 04 */ s32 mSpacing;
    /* 08 */ u8 pad_08[4];
};

struct SegmentHitAreaDef {
    /* 00 */ s32 mExtent;
    /* 04 */ s32 mSpacing;
};

struct SegmentChainData {
    /* 00 */ u16 mSegmentCount;
    /* 02 */ u8 pad_02[6];
    /* 08 */ SegmentDef *mSegmentDefs;
    /* 0c */ SegmentHitAreaDef *mHitAreaDefs;
};

struct SegmentAnimator {
    /* 00 */ Billboard *mBillboard;
    /* 04 */ u8 pad_04[0x24];
};

// Chain of billboard segments placed along a ring of past positions.
struct SegmentChain {
    /* 00 */ SegmentChainData *mData;
    /* 04 */ UnkStruct_020346f0 *mOwner;
    /* 08 */ struct Billboard *mBillboards[22];
    /* 60 */ s32 mHeadDistance;
    /* 64 */ u8 mTrailHead;
    /* 65 */ u8 mFlags;
    /* 66 */ u8 pad_66[0x1];
    /* 67 */ u8 mHitTargetMask;
    /* 68 */ s32 mHitTypeBits;
    /* 6c */ s32 mHitAreaIds[10];
    /* 94 */ Vec3 mTrailPoints[32];
    /* 214 */ SegmentAnimator mSegments[1];
};

Vec3 *GetOldestTrailPoint(SegmentChain *chain);
Vec3 *GetTrailPoint(SegmentChain *chain, u32 stepsBack);
void PushOldestTrailPoint(SegmentChain *chain, Vec3 *point);
void PushTrailPoint(SegmentChain *chain, Vec3 *point);
void FillTrail(SegmentChain *chain, Vec3 *point);
