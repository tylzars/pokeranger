#pragma once

#include "types.h"
#include "Sprite/billboard_animator_reset.h"
#include "Pokemon/segment_chain_alloc.h"

class Pokemon;
struct Billboard;
struct SegmentChain;
struct ObjDescEntry;

void FreeSegmentChain(SegmentChain *chain);

struct SegmentDef {
    /* 00 */ u16 mPart;
    /* 02 */ u8 pad_02[2];
    /* 04 */ s32 mSpacing;
    /* 08 */ s32 mScale;
};

struct SegmentHitAreaDef {
    /* 00 */ s32 mExtent;
    /* 04 */ s32 mSpacing;
};

struct SegmentChainData {
    /* 00 */ u16 mSegmentCount;
    /* 02 */ u8 mFlags;
    /* 03 */ u8 pad_03[5];
    /* 08 */ const SegmentDef *mSegmentDefs;
    /* 0c */ SegmentHitAreaDef *mHitAreaDefs;
};

// SegmentChain::mFlags
#define SEGMENT_CHAIN_ENABLED 1
#define SEGMENT_CHAIN_RANDOM_ANIM_START 2
#define SEGMENT_CHAIN_ANIM_PAUSED 4
#define SEGMENT_CHAIN_HIT_AREAS_ENABLED 0x10
#define SEGMENT_CHAIN_FILL_TRAIL 0x40
#define SEGMENT_CHAIN_OLD_END_EXTENDED 0x80
// Chain of billboard segments placed along a ring of past positions.
struct SegmentChain {
    SegmentChain(Pokemon *character, s32 kind);
    ~SegmentChain();
    static void *operator new(unsigned long size) {
        return AllocSegmentChain(size);
    }
    static void operator delete(void *block) {
        FreeSegmentChain((SegmentChain *) block);
    }

    /* 000 */ const SegmentChainData *mData;
    /* 004 */ Pokemon *mOwner;
    /* 008 */ Billboard *mBillboards[10];
    /* 030 */ ObjDescEntry *mAnimations[2][4];
    /* 050 */ u16 mDistanceMoved;
    /* 052 */ u16 mOwnerAnimStepCount;
    /* 054 */ Vec3 mLastOwnerPos;
    /* 060 */ s32 mHeadDistance;
    /* 064 */ u8 mTrailHead;
    /* 065 */ u8 mFlags;
    /* 066 */ u8 mAnimSet;
    /* 067 */ u8 mHitTargetMask;
    /* 068 */ s32 mHitTypeBits;
    /* 06c */ s32 mHitAreaIds[10];
    /* 094 */ Vec3 mTrailPoints[32];
    /* 214 */ BillboardAnimator mSegments[10];
};

Vec3 *GetOldestTrailPoint(SegmentChain *chain);
Vec3 *GetTrailPoint(SegmentChain *chain, u32 stepsBack);
void PushOldestTrailPoint(SegmentChain *chain, Vec3 *point);
void PushTrailPoint(SegmentChain *chain, Vec3 *point);
void FillTrail(SegmentChain *chain, Vec3 *point);
