#pragma once

#include "types.h"
#include "Sprite/billboard_animator.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Character/character_mgr.h"
#include "Math/random.h"

struct SegmentChainSlot {
    /* 000 */ void *mChain;
    /* 004 */ u8 mStorage[0x3a4];
};

extern SegmentChainSlot gSegmentChainSlots[3];

void *AllocSegmentChain(u32 size);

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

Vec3 *GetSegmentPosition(SegmentChain *chain, u32 index);

void SetSegmentAnimation(SegmentChain *chain, s32 animSet, s32 index, BOOL advance);

void UpdateSegmentHitAreas(SegmentChain *chain);

void SampleTrail(SegmentChain *chain, s32 *distance, Vec3 *outPosition, s32 *outOctant);

void LayOutStartTrail(SegmentChain *chain, Vec3 *start);

void ExtendTrailOldEndTo(SegmentChain *chain, Vec3 *goal);

void ExtendTrailTo(SegmentChain *chain, Vec3 *goal);
s32 RecordTrailPoint(SegmentChain *chain, Vec3 *position);

void AdvanceSegmentChain(SegmentChain *chain);

void PlaceSegmentsAlongTrail(SegmentChain *chain);

void DrawSegmentChain(SegmentChain *chain);

s32 ComputeOctant(s32 vecX, s32 vecZ);
void AnimateSegmentChain(SegmentChain *chain, s32 animKind);

s32 GetSegmentAnimSet(s32 kind);

struct SegmentChainData;

const SegmentChainData *GetSegmentChainData(int kind);

BOOL HasSegmentChain(s32 kind);

u32 GetRandomAnimAdvanceCount();

char *BuildSegmentDescName(s32 animSet, s32 part);
