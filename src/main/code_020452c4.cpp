#include "main/code_020452c4.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_02007048.h"
#include "main/code_02044e20.h"
#include "main/code_020450c4.h"
#include "main/code_02007010.h"
#include "main/code_020021e8.h"

#pragma thumb on

void PlaceSegmentsAlongTrail(SegmentChain *chain) {
    s32 distance;
    s32 octant;
    s32 headOctant;
    Vec3 *position;
    u32 i;

    if ((chain->mFlags & SEGMENT_CHAIN_OLD_END_EXTENDED) == 0) {
        position = chain->mOwner->GetPosition();
        Vec3 ownerPosition = *position;
        chain->mHeadDistance = RecordTrailPoint(chain, &ownerPosition);
    }
    distance = 0;
    for (i = 0; i < chain->mData->mSegmentCount; i++) {
        Vec3 segmentPos;
        distance += chain->mData->mSegmentDefs[i].mSpacing;
        SampleTrail(chain, &distance, &segmentPos, &octant);
        SetBillboardPosition(*chain->mSegments[i].mBillboard, segmentPos);
        SetAnim(&chain->mSegments[i].mBillboard->mAnim, chain->mSegments[i].mBillboard->mData, octant);
    }
    if ((chain->mFlags & SEGMENT_CHAIN_OLD_END_EXTENDED) != 0) {
        Vec3 headPos;
        distance = chain->mHeadDistance;
        SampleTrail(chain, &distance, &headPos, &headOctant);
        chain->mOwner->SetPosition(&headPos);
    }
}
