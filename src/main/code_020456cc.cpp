#include "main/code_020456cc.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02006dbc.h"
#include "main/code_0200f410.h"
#include "main/code_02065300.h"
#include "main/code_020daa10.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

SegmentChain::~SegmentChain() {
    HitAreaList *hitAreas;
    u32 i;
    if (gMapMgr != NULL && gMapMgr->mCurrentMap != NULL &&
        (hitAreas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList) != NULL) {
        for (i = 0; i < 32; i++) {
            if (mHitAreaIds[i] != 0) {
                RequestHitAreaRemovalBySerial(hitAreas, mHitAreaIds[i]);
            }
        }
    }
    for (i = 0; i < mData->mSegmentCount; i++) {
        FreeBillboard(gBillboardPool, mBillboards[i]);
    }
}
