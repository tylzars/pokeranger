#include "main/code_020452c4.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_02007048.h"
#include "main/code_02044e20.h"
#include "main/code_020450c4.h"
#include "main/code_02007010.h"
#include "main/code_020021e8.h"

#pragma thumb on

void PlaceSegmentsAlongTrail(Unk02044bd4 *chain) {
    s32 distance;
    s32 octant;
    s32 headOctant;
    Vec3 *position;
    u32 i;

    if ((chain->mUnk_65 & 0x80) == 0) {
        position = chain->mUnk_04->vfunc_76();
        Vec3 ownerPosition = *position;
        chain->mUnk_60 = RecordTrailPoint(chain, &ownerPosition);
    }
    distance = 0;
    for (i = 0; i < chain->mUnk_00->mUnk_00; i++) {
        Vec3 segmentPos;
        distance += chain->mUnk_00->mSegmentDefs[i].mUnk_04;
        SampleTrail(chain, &distance, &segmentPos, &octant);
        SetBillboardPosition(chain->mUnk_214[i].mUnk_00, &segmentPos);
        func_020021e8(&chain->mUnk_214[i].mUnk_00->mUnk_2a0, (u32) chain->mUnk_214[i].mUnk_00->mUnk_30, octant);
    }
    if ((chain->mUnk_65 & 0x80) != 0) {
        Vec3 headPos;
        distance = chain->mUnk_60;
        SampleTrail(chain, &distance, &headPos, &headOctant);
        chain->mUnk_04->vfunc_74(headPos);
    }
}
