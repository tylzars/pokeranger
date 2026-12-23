#include "Pokemon/face_heading.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/state_set.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Player/player_position.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "types.h"
#include "Math/wrap_radians.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"

#pragma thumb on

// Runs to a point away from the player or target, then turns around.
void Pokemon::UpdateRetreatState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 goal;
    Vec3 probe;
    Vec3 position;
    int i = 0;
    int angle;
    int length;
    int sine;
    Vec3 *target;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            if (mKind == POKEMON_KIND_FIELD) {

                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            angle = GetPlayerHeading();
                            heading = WrapRadians(angle + RADIANS_HALF_TURN + MapRandomSigned(RADIANS_EIGHTH_TURN));
                            break;
                        case 1:
                            heading = WrapRadians(GetPlayerHeading() + 0x4b66);
                            break;
                        case 2:
                            heading = WrapRadians(GetPlayerHeading() + RADIANS_QUARTER_TURN);
                            break;
                        case 3:
                            angle = GetPlayerHeading();
                            heading = WrapRadians(angle + RADIANS_HALF_TURN + MapRandomSigned(RADIANS_QUARTER_TURN));
                            break;
                    }
                    goal = *GetPlayerPosition();
                    length = (GetNearDistance() >> 9) * 2;
                    sine = LookupSin(heading);
                    goal.x = goal.x - ((length * sine) >> 3);
                    goal.z = goal.z - ((length * LookupCos(heading)) >> 3);
                    mTarget.x = goal.x;
                    mTarget.y = goal.y;
                    mTarget.z = goal.z;
                    if (IsBlockedPosition(&goal) != FALSE) {
                        continue;
                    }
                    if (mIgnoresHomeArea != 0) {
                        break;
                    }
                    probe = goal;
                    if (IsInHomeArea(&probe) != FALSE) {
                        break;
                    }
                }
                if (i >= 4) {
                    SetState(POKEMON_STATE_RUN_HALFWAY);
                    return;
                }
            } else {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                    mTarget.x = targetPos.x;
                    mTarget.y = targetPos.y;
                    mTarget.z = targetPos.z;
                    angle = GetTargetHeading();
                    heading = WrapRadians(angle + RADIANS_HALF_TURN + MapRandomSigned(RADIANS_EIGHTH_TURN));
                    target = &mTarget;
                    goal = *target;
                    length = (GetFarDistance() >> 9) * 2 / 8;
                    sine = LookupSin(heading);
                    goal.x = goal.x - length * sine;
                    goal.z = goal.z - length * LookupCos(heading);
                    mTarget.x = goal.x;
                    mTarget.y = goal.y;
                    mTarget.z = goal.z;
                } else {
                    SetState(POKEMON_STATE_DECIDE);
                    return;
                }
            }
            SetMoveAnimation();
            mTurnHeading = GetTargetHeading();
            mAnim.mStepsPerCall = 2;
            mRunning = TRUE;
            ResetMoveState();
            if (mMoveKind == POKEMON_MOVE_KIND_PLAIN) {
                mStep = 10;
            } else {
                mAnim.mStepsPerCall = 2;
                mStep = 1;
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            angle = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mStateTimer = 60;
                mStep = 2;
            }
            break;
        case 2:
            if (mKind == POKEMON_KIND_FIELD && mIgnoresHomeArea == 0) {
                position = *GetPosition();
                if (IsInHomeArea(&position) == FALSE) {
                    i = 1;
                }
            }
            if (AdvanceMove(move, GetRunSpeed()) != 0 || i != 0) {
                mTurnHeading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
                mStep = 3;
            } else if (mStateTimer == 0) {
                if (mFlying != 0 || GetPosition()->y == 0) {
                    mTurnHeading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
                    mStep = 3;
                }
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            angle = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 10:
            heading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
            TurnTowardHeading(heading);
            angle = ComputeTurnStep(mHeading, heading, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x648) {
                mHeading = GetTargetHeading();
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 11;
            }
            break;
        case 11:
            AdvanceMove(move, GetRunSpeed());
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                heading = WrapRadians(mHeading + RADIANS_HALF_TURN);
                mHeading = heading;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    if (mSpawnsEffect7a != 0 && (mUpdateFrames & 0x1f) == 0 && mHidden == 0) {
        SpawnEffect7a();
    }
}
