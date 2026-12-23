#include "Pokemon/state_shrink_ring.h"
#include "Pokemon/capture_blocked_clear.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/state_set.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/state_captured.h"
#include "Character/character_mgr.h"
#include "Map/map.h"

#pragma thumb on
// Wobble, then shrink the ring around the character
void Pokemon::UpdateShrinkRingState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mCapturable = 0;
            mHidden = 0;
            if ((mPokemonFlags & POKEMON_FLAG_CAPTURE_BLOCKED) == 0) {
                SetAnimation(POKEMON_ANIM_STAND);
            }
            ClearCaptureBlockedFlag();
            StopEffects();
            mShrinkRingVisible = 1;
            mRingScale = 0x1000;
            mAngle = 0;
            s32 pivotY = mBodyOffsetZ;
            mPivotX = mBodyOffsetX;
            mPivotY = pivotY;
            mStateValue = 2;
            mStateExtraValue = 0;
            mStateTimer = 90;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mAngle = 0;
                mStateTimer = 20;
                mStep = 10;
            } else {
                UpdateWobble();
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                Vec3 shapePosition;
                Vec3 *position = GetShapePosition();
                s32 lineTypeValue;
                s32 lineType;
                shapePosition.x = position->x;
                shapePosition.y = position->y;
                shapePosition.z = position->z;
                lineTypeValue = GetLineTypeValue();
                lineType = GetLineType();
                if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                    SpawnCaptureLineTypeEffect(gMapMgr->mCurrentMap->mCaptureLine, this, &shapePosition, lineType,
                                               lineTypeValue);
                }
                mStep = 20;
            } else {
                mRingScale -= mRingScale / 20;
                if (mRingScale < 0) {
                    mRingScale = 0;
                }
            }
            break;
        case 20:
            mShrinkRingVisible = 0;
            SetCollisionEnabled(TRUE);
            ResetCaptureCount();
            ResetActionFields();
            if (DoesVanish() != FALSE) {
                SpawnEffectPairBelow();
                if (mCanHide != 0) {
                    mHidden = 1;
                }
            }
            if (GetLineType() == LINE_TYPE_NORMAL) {
                SetState(POKEMON_STATE_LOOK_AROUND);
            } else if (TryStartActionState() == FALSE) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}
#pragma thumb off
