#include "main/code_02067d10.h"
#include "main/code_02068fa4.h"
#include "main/code_02065300.h"
#include "main/code_0206e858.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_02066e28.h"

#pragma thumb off

void RemovePolygonEffect(PolygonEffect *effect) {
    s32 i;

    if (effect->mKind != POLYGON_EFFECT_CURVE_BEAM) {
        if (effect->mKind == POLYGON_EFFECT_JAGGED_BEAM) {
            if (effect->mParams.mUseHitAreas != 0) {
                if (gMapMgr->mCurrentMap != NULL) {
                    for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
                        RequestHitAreaRemovalBySerial(&gMapMgr->mCurrentMap->mHitAreas.mActiveList,
                                                      effect->mParams.mHitAreaIds[i]);
                    }
                }
            }
        }
    } else {
        if (effect->mCurveBeamParams.mUseHitAreas != 0) {
            if (gMapMgr->mCurrentMap != NULL) {
                for (i = 0; i < POLYGON_EFFECT_HIT_AREA_COUNT; i++) {
                    if (effect->mCurveBeamParams.mHitAreaIds[i] != 0) {
                        RequestHitAreaRemovalBySerial(&gMapMgr->mCurrentMap->mHitAreas.mActiveList,
                                                      effect->mCurveBeamParams.mHitAreaIds[i]);
                    }
                }
            }
        }
    }
    StopEffect(&effect->mEffectHandle);
    effect->mPresent = 0;
    effect->mKind = POLYGON_EFFECT_NONE;
}
