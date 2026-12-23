#include "main/code_0203e1a8.h"
#include "main/code_0203041c.h"
#include "main/code_02003e88.h"
#include "main/code_02004768.h"
#include "main/code_02004238.h"
#include "main/code_0202cb30.h"
#include "main/code_0203bfa4.h"
#include "main/code_0203ce74.h"
#include "main/code_020384c8.h"
#include "main/code_02002398.h"

#pragma thumb on
void Pokemon::UpdateCurrentState() {
    Vec3 velocity;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    if (mCharacterFlags & 0x10) {
        if (mKind == 0 && (mCharacterFlags & 3) == 0) {
            UpdateCharacterInView((Character *) this);
            return;
        }
        UpdateCharacterTintAndEffects((UnkStruct_02007bc4 *) this);
        if (mOrbitEffectCount != 0) {
            SpawnOrbitEffects();
        }
        if (UpdateBeforeState(this) == 0) {
            SetVec(&velocity, 0, 0, 0);
            switch (mState) {
                case 0:
                    SetupInitialState(this);
                    break;
                case 1:
                    UpdateSteeredState(this, &velocity);
                    break;
                case 2:
                    UpdateDecideState(this);
                    break;
                case 3:
                    if (!TryReact(0)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case 4:
                    if (!TryReact(1)) {
                        UpdateGroundRestState(&velocity);
                    }
                    break;
                case 5:
                    if (!TryReact(1)) {
                        UpdateAirRestState(&velocity);
                    }
                    break;
                case 7:
                    UpdateAirRestState(&velocity);
                    break;
                case 6:
                    UpdateGroundRestState(&velocity);
                    break;
                case 8:
                case 9:
                    UpdateRecordEffectState(&velocity);
                    break;
                case 10:
                    UpdateTurnToFocusState(&velocity);
                    break;
                case 11:
                    AdvanceMoveState(&velocity);
                    break;
                case 12:
                case 13:
                    UpdateRecordEffectState(&velocity);
                    break;
                case 15:
                    UpdateFallState(&velocity);
                    break;
                case 16:
                case 17:
                case 18:
                    UpdateJumpState(&velocity);
                    break;
                case 19:
                    UpdatePeekOutState(&velocity);
                    break;
                case 20:
                    UpdatePeekDelayState(&velocity);
                    break;
                case 21:
                    UpdateHiddenWaitState(&velocity);
                    break;
                case 22:
                    UpdateChaseState(&velocity);
                    break;
                case 23:
                    UpdateRunToTargetState(&velocity);
                    break;
                case 24:
                    UpdateRunPastState(&velocity);
                    break;
                case 25:
                    UpdateRetreatState(&velocity);
                    break;
                case 26:
                    UpdateRunHalfwayState(&velocity);
                    break;
                case 27:
                    UpdateFadeMoveState(&velocity);
                    break;
                case 28:
                    if (!TryReact(1)) {
                        UpdateState28(&velocity);
                    }
                    break;
                case 29:
                    UpdateReturnHomeState(&velocity);
                    break;
                case 30:
                    UpdateFollowLeaderState(&velocity);
                    break;
                case 31:
                    UpdateFadeOutState(&velocity);
                    break;
                case 32:
                    UpdateState32(&velocity);
                    break;
                case 33:
                    UpdateGrowState(&velocity);
                    break;
                case 34:
                    UpdateState34(&velocity);
                    break;
                case 35:
                    UpdateActionEffectState(&velocity);
                    break;
                case 36:
                    UpdateRunAheadState(&velocity);
                    break;
                case 37:
                    UpdateState37(&velocity);
                    break;
                case 38:
                    if (!TryReact(1)) {
                        UpdateState37(&velocity);
                    }
                    break;
                case 39:
                    UpdateState39(&velocity);
                    break;
                case 14:
                    UpdatePolygonEffectState(&velocity);
                    break;
                case 40:
                    UpdateState40(&velocity);
                    break;
                case 41:
                    UpdateState41(&velocity);
                    break;
                case 42:
                    UpdateState42(&velocity);
                    break;
                case 43:
                    UpdateWarpState(&velocity);
                    break;
                case 44:
                    UpdateSinkState(&velocity);
                    break;
                case 45:
                    UpdateEmergeState(&velocity);
                    break;
                case 46:
                    UpdateLeapOutState(&velocity);
                    break;
                case 47:
                    UpdatePulseKiriOnState(&velocity);
                    break;
                case 48:
                    UpdatePulseKiriOffState(&velocity);
                    break;
                case 49:
                    UpdateTurningEffectState(&velocity);
                    break;
                case 50:
                    if (!TryReact(0)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case 51:
                    UpdateLandingState(&velocity);
                    break;
                case 52:
                    UpdateSpawnPairState(&velocity);
                    break;
                case 53:
                    UpdateCirclingState(&velocity);
                    break;
                case 54:
                    UpdateHiddenRunState(&velocity);
                    break;
                case 55:
                    UpdateTransformState(&velocity);
                    break;
                case 56:
                    UpdateOutAndBackState(&velocity);
                    break;
                case 57:
                    UpdateHopThenRunState(&velocity);
                    break;
                case 58:
                    UpdateHopBackState(&velocity);
                    break;
                case 59:
                    UpdateState59(&velocity);
                    break;
                case 60:
                    UpdateState60(&velocity);
                    break;
                case 61:
                    UpdateState61(&velocity);
                    break;
                case 62:
                    UpdateOrbitingEffectState(&velocity);
                    break;
                case 63:
                    UpdateState63(&velocity);
                    break;
                case 64:
                    UpdateState64(&velocity);
                    break;
                case 65:
                    UpdateState65(&velocity);
                    break;
                case 66:
                    UpdateState66(&velocity);
                    break;
                case 67:
                    UpdateFloatState(&velocity);
                    break;
                case 68:
                    UpdateKnockbackState(&velocity);
                    break;
                case 69:
                    UpdateState69(&velocity);
                    break;
                case 70:
                    UpdatePushSpinState(&velocity);
                    break;
                case 71:
                    UpdateState71(&velocity);
                    break;
                case 72:
                    UpdateState72(&velocity);
                    break;
                case 73:
                    UpdateState73(&velocity);
                    break;
                case 74:
                    UpdateState74(&velocity);
                    break;
                case 75:
                    UpdateFollowerTargetState(&velocity);
                    break;
                case 76:
                    UpdateState76(&velocity);
                    break;
                case 77:
                    UpdateRunToPlayerState(&velocity);
                    break;
                case 78:
                    UpdateRiseAwayState(&velocity);
                    break;
                case 79:
                    UpdateJumpSpinState(&velocity);
                    break;
                case 80:
                    UpdateApproachState(&velocity);
                    break;
                case 81:
                    UpdateForcedLeaveState(&velocity);
                    break;
                case 82:
                    UpdateHopState(&velocity);
                    break;
                case 83:
                    if (!TryReact(0)) {
                        AdvanceMoveState(&velocity);
                    }
                    break;
                case 84:
                    UpdateJumpThenRunOffState(&velocity);
                    break;
                case 85:
                    if (!TryReact(0)) {
                        UpdateGroundRestState(&velocity);
                    }
                    break;
                case 86:
                    if (!TryReact(1)) {
                        UpdateAirRestState(&velocity);
                    }
                    break;
                case 87:
                    UpdateShakeState(&velocity);
                    break;
                case 88:
                    UpdateDropShakeState(&velocity);
                    break;
                case 89:
                case 90:
                    UpdateSpinState(&velocity);
                    break;
                case 91:
                    UpdateLeaveState(&velocity);
                    break;
                case 92:
                    UpdateCapturedState(&velocity);
                    break;
                case 93:
                    UpdateShrinkRingState(&velocity);
                    break;
                case 94:
                    UpdateNewSpeciesState(&velocity);
                    break;
                case 95:
                    UpdateRandomEffectState(&velocity);
                    break;
                case 96:
                    UpdateStartEffectSeriesState(&velocity);
                    break;
                case 97:
                    UpdateSpawnFlanksState(&velocity);
                    break;
                case 98:
                    UpdateAimedEffectState(&velocity);
                    break;
                case 100:
                    UpdateFlyAwayState(&velocity);
                    break;
                case 101:
                    AdvanceMoveState(&velocity);
                    break;
                case 102:
                    UpdateCarryAwayState(&velocity);
                    break;
                case 103:
                    UpdateDeliverState(&velocity);
                    break;
                case 104:
                    UpdateChaseLineTailState(&velocity);
                    break;
                case 105:
                    UpdateCirclePointState(&velocity);
                    break;
                case 106:
                    UpdateState106(&velocity);
                    break;
                case 107:
                    UpdateState107(&velocity);
                    break;
                case 108:
                    UpdateState108(&velocity);
                    break;
                case 109:
                case 110:
                    UpdateCenterEffectState(&velocity);
                    break;
                case 111:
                    UpdateHealState(&velocity);
                    break;
                case 112:
                    UpdateHpToLineTypeState(&velocity);
                    break;
                case 113:
                    UpdateHoldOthersState(&velocity);
                    break;
                case 114:
                    UpdateAnimThenRestState(&velocity);
                    break;
                case 99:
                case 115:
                    break;
            }
            s32 z = velocity.z;
            s32 y = velocity.y;
            s32 x = velocity.x;
            mCharacterVelocity.x = x;
            mCharacterVelocity.y = y;
            mCharacterVelocity.z = z;
            UpdateActionEffect(&velocity);
            UpdateMoveEffects(&velocity);
        }
        UpdateAfterState(this);
    }
}
#pragma thumb off
