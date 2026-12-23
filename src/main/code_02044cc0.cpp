#include "main/code_02044cc0.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_0204307c.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_02047210.h"

#pragma thumb on

// Keeps a hit area at each set spot along the chain, on only while its owner can be captured.
void UpdateSegmentHitAreas(SegmentChain *chain) {
    if (chain->mOwner->GetCharacterKind() == 5) {
        return;
    }
    SegmentHitAreaDef *areaDef = chain->mData->mHitAreaDefs;
    s32 i = 0;
    s32 distance = 0;
    s32 capturable = chain->mOwner->IsCapturableNow();
    s32 strength;
    if (chain->mOwner->mHitKind == HIT_KIND_KNOCKBACK) {
        strength = ~0;
    } else {
        strength = 0;
    }
    for (; areaDef != NULL && areaDef->mExtent != 0; areaDef++, i++) {
        HitArea *area;
        distance += areaDef->mSpacing;
        area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mHitAreaIds[i]);
        if (area == NULL) {
            chain->mHitAreaIds[i] = AddHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mOwner, 0, 0,
                                               areaDef->mExtent, 0x1000, strength);
            area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mHitAreaIds[i]);
        }
        if (area != NULL) {
            if ((chain->mFlags & SEGMENT_CHAIN_HIT_AREAS_ENABLED) != 0 && capturable != 0) {
                Vec3 position = *GetTrailPoint(chain, (distance - chain->mHeadDistance) >> 11);
                if (strength == ~0) {
                    if (chain->mOwner->GetCharacterKind() != 3) {
                        strength = chain->mOwner->mAttackStrength;
                    } else {
                        strength = 0;
                    }
                }
                area->mStrength = strength;
                area->mPos.x = position.x;
                area->mPos.y = position.y;
                area->mPos.z = position.z;
                area->mFlags |= HIT_AREA_FLAG_ENABLED;
                area->mKindBits = chain->mHitTypeBits;
                area->mTargetMask = chain->mHitTargetMask;
            } else {
                area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
            }
        }
    }
}
