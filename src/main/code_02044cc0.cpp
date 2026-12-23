#include "main/code_02044cc0.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_0204307c.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_02047210.h"

#pragma thumb on

void UpdateSegmentHitAreas(SegmentChain *chain) {
    if (chain->mOwner->func_02002290() == 5) {
        return;
    }
    SegmentHitAreaDef *areaDef = chain->mData->mHitAreaDefs;
    s32 i = 0;
    s32 distance = 0;
    s32 capturable = chain->mOwner->IsCapturableNow();
    s32 strength;
    if (chain->mOwner->mUnk_06 == 2) {
        strength = ~0;
    } else {
        strength = 0;
    }
    for (; areaDef != 0 && areaDef->mExtent != 0; areaDef++, i++) {
        HitArea *area;
        distance += areaDef->mSpacing;
        SegmentChain *indexedChain = (SegmentChain *) ((u8 *) chain + i * 4);
        area = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList, indexedChain->mHitAreaIds[0]);
        if (area == 0) {
            indexedChain->mHitAreaIds[0] = AddHitArea(&data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList, chain->mOwner,
                                                      0, 0, areaDef->mExtent, 0x1000, strength);
            area = FindHitArea(&data_020f44bc->mUnk_6f2c->mUnk_0798.mActiveList, indexedChain->mHitAreaIds[0]);
        }
        if (area != 0) {
            if ((chain->mFlags & 0x10) != 0 && capturable != 0) {
                Vec3 position = *GetTrailPoint(chain, (distance - chain->mHeadDistance) >> 11);
                if (strength == ~0) {
                    if (chain->mOwner->func_02002290() != 3) {
                        strength = chain->mOwner->mUnk_6a0;
                    } else {
                        strength = 0;
                    }
                }
                area->mStrength = strength;
                area->mPosX = position.x;
                area->mPosY = position.y;
                area->mPosZ = position.z;
                area->mFlags |= 1;
                area->mKindBits = chain->mHitTypeBits;
                area->mTargetMask = chain->mHitTargetMask;
            } else {
                area->mFlags &= ~1;
            }
        }
    }
}
