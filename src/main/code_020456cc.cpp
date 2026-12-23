#include "main/code_020456cc.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02006dbc.h"
#include "main/code_0200f410.h"
#include "main/code_02065300.h"
#include "main/code_020daa10.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

SegmentChain *ReleaseSegmentChain(SegmentChain *chain) {
    HitAreaList *hitAreas;
    u32 i;
    if (data_020f44bc != NULL && data_020f44bc->mUnk_6f2c != NULL &&
        (hitAreas = &data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList) != NULL) {
        for (i = 0; i < 32; i++) {
            SegmentChain *entry = (SegmentChain *) ((u8 *) chain + i * 4);
            if (entry->mHitAreaIds[0] != 0) {
                RequestHitAreaRemovalBySerial(hitAreas, entry->mHitAreaIds[0]);
            }
        }
    }
    for (i = 0; i < chain->mData->mSegmentCount; i++) {
        FreeBillboard(gBillboardPool, chain->mBillboards[i]);
    }
    __cxa_vec_cleanup((u8 *) chain->mSegments, 10, 40, (void (*)(void *)) DestructSegmentAnimator);
    return chain;
}
