#include "main/code_02044b28.h"
#include "main/code_02007048.h"

#pragma thumb on

Vec3 *GetSegmentPosition(SegmentChain *chain, u32 index) {
    if (chain->mData != NULL && index <= chain->mData->mSegmentCount) {
        Billboard *billboard = chain->mSegments[index].mBillboard;
        if (billboard != NULL) {
            return billboard->GetPosition();
        }
    }
    return NULL;
}
