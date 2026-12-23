#include "main/code_020452a0.h"
#include "main/code_020452c4.h"
#include "main/code_02044cc0.h"

#pragma thumb on

void AdvanceSegmentChain(SegmentChain *chain) {
    s32 enabled = (chain->mFlags & 1) != 0;
    if (enabled) {
        PlaceSegmentsAlongTrail(chain);
        UpdateSegmentHitAreas(chain);
    }
}
