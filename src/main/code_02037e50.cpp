#include "main/code_02037e50.h"
#include "main/code_020020d4.h"
#include "main/code_02038ecc.h"
#include "main/code_02039f10.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_02042b68.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_020043d8.h"
#include "code_020c1b28.h"

#pragma thumb on

static inline void RestAddHeadingStep(Vec3 *position, int step, int heading) {
    s32 trig;
    s32 index;

    trig = LookupSin(heading);
    position->x = position->x + (-(step * trig) >> 12);
    if (heading < 0) {
        heading = -heading;
    }
    index = (((heading << 16) / 0x6488) & 0xffff) >> 4;
    trig = gSinCosTable[(index << 1) + 1];
    position->z = position->z + (-(step * trig) >> 12);
}

// Keeps the sight action 48 target point beyond the found target.
void Pokemon::UpdateOvershootTargetAndClearCount() {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 angle;
    s32 deltaZ;

    if (mKind == 2 && GetSightAction() == 48) {
        if (FindLineEndInSight(this, &targetPos, &heading, &distance)) {
            angle = GetPosition()->x - targetPos.x;
            deltaZ = GetPosition()->z - targetPos.z;
            angle = WrapRadians(FX_Atan2(angle, deltaZ));
            Vec3 position = targetPos;
            RestAddHeadingStep(&position, 0xa000, angle);
            mTarget.x = position.x;
            mTarget.y = position.y;
            mTarget.z = position.z;
            TurnTowardTarget();
        }
    }
    if (mMoveKind == 36 && mKind == 2 && mState == POKEMON_STATE_MOVE_ATTACK) {
        mCaptureFrames = 0;
    }
}

// Rest state on the ground: waits until the rest ends.
void Pokemon::UpdateGroundRestState(Vec3 *move) {
    s32 moveKind;
    s32 minFrames;

    switch (mStep) {
        case 0:
            ResetActionFields();
            if (TryStartRestAction()) {
                return;
            }
            if (ShouldEndRest()) {
                minFrames = 30;
                if (mNoActionTimer < minFrames) {
                    mNoActionTimer = minFrames;
                }
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            moveKind = mMoveKind;
            if (moveKind == 9 && mHidesWhileMoving == 0) {
                SetAnimation(0);
                mStep = 2;
                break;
            }
            if (moveKind == 26) {
                SetAnimation(5);
                mStep = 2;
                break;
            }
            if (moveKind == 8) {
                ResetMoveState();
                SetAnimation(1);
                mStep = 2;
                break;
            }
            if (mFlyStandDesc) {
                if (GetAnimation() == 13 || GetAnimation() == 12) {
                    SetAnimation(14);
                    mStep = 1;
                    break;
                }
            }
            if (mAttack1StandDesc) {
                if (GetAnimation() == 3) {
                    SetAnimation(9);
                    mStep = 1;
                    break;
                }
            }
            if (mWalkStandDesc) {
                if (GetAnimation() == 1) {
                    SetAnimation(7);
                    if (mHidesWhileMoving) {
                        SpawnEffect9b();
                        mHidden = FALSE;
                        PlayWazaSound(gWazaSound, 0x205c);
                    }
                    mStep = 1;
                    break;
                }
            }
            SetAnimation(0);
            if (mHidesWhileMoving) {
                SetCollisionEnabled(1);
            }
            mStep = 2;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mData)) {
                SetAnimation(0);
                if (mHidesWhileMoving) {
                    SetCollisionEnabled(1);
                }
                mStep = 2;
            }
            break;
        case 2:
            if (mState == POKEMON_STATE_VIEW_EDGE_GROUND_REST) {
                mStateTimer = 1;
            } else if (mRestOverrideState == 1) {
                mRestOverrideState = 2;
                mStateTimer = mStateValue;
            } else {
                mStateTimer = GetRandomRestTime();
            }
            mStep = 3;
        case 3:
            if (mStateTimer == 0) {
                if (mHoldRest == 0) {
                    SetState(POKEMON_STATE_DECIDE);
                }
            } else if (mKind == 2) {
                if (ShouldLeaveMap(this)) {
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    if (mMoveKind == 8) {
        AdvanceJumpMove(move, 0);
    } else {
        ApplyFall(move);
    }
    if (mKind == 1) {
        TurnTowardPlayer();
    }
}

BOOL Pokemon::ShouldEndRest() {
    if (mKind == 0) {
        if (IsNoRestPosition(GetPosition())) {
            return TRUE;
        }
    } else if (mKind == 2) {
        if (IsInView() == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Pokemon::TryStartRestAction() {
    u32 roll;

    if (mKind == 2 && GetIdleAction() == 30 && mIdleActionTimer == 0) {
        roll = MapRandomBelow(100);
        if (roll < GetIdleActionChance()) {
            SetCollisionEnabled(0);
            if (mHidden) {
                mIdleActionTimer = GetIdleActionValue();
                SetState(POKEMON_STATE_EMERGE);
            } else {
                SetState(POKEMON_STATE_SINK);
            }
            return TRUE;
        }
    }
    if (mKind == 0 || mKind == 2) {
        if (mMoveKind == 30) {
            SetState(POKEMON_STATE_LEAP_OUT);
            return TRUE;
        }
        if (mNoActionTimer == 0 && GetIdleAction() == 19) {
            roll = MapRandomBelow(100);
            if (roll < GetIdleActionChance()) {
                SetState(POKEMON_STATE_LEAP_OUT);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Rest state in the air: bobs until the rest ends.
void Pokemon::UpdateAirRestState(Vec3 *move) {
    s32 heading;
    s32 limit;

    switch (mStep) {
        case 0:
            ResetActionFields();
            if (ShouldEndRest()) {
                limit = 30;
                if (mNoActionTimer < limit) {
                    mNoActionTimer = limit;
                }
                SetState(POKEMON_STATE_DECIDE);
                break;
            }
            if (mMoveKind == 22) {
                SetAnimation(13);
            } else {
                SetAnimation(12);
            }
            if (mState == POKEMON_STATE_VIEW_EDGE_AIR_REST) {
                mStateTimer = 1;
            } else if (mRestOverrideState == 1) {
                mRestOverrideState = 2;
                mStateTimer = mStateValue;
            } else {
                mStateTimer = GetRandomRestTime();
            }
            mStateCounter = 0;
            mTurnHeading = mHeading;
            mTargetHeight = GetRandomHeight();
            mStep = 1;
            break;
        case 1:
            move->y = NextBobOffset(GetWalkSpeed());
            if (move->y < 0) {
                if (move->y + GetPosition()->y <= 0) {
                    move->y = 0;
                }
            }
            if (move->y > 0) {
                if (move->y + GetPosition()->y > mTargetHeight) {
                    move->y = 0;
                }
            }
            if (mKind == 1) {
                TurnTowardPlayer();
                break;
            }
            if (mStateTimer == 0 && mHoldRest == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            if (mNoticedPlayer == 0) {
                if (mMoveKind != 2 && mMoveKind != 18 && mMoveKind != 19) {
                    limit = 45;
                    if (mStateTimer > limit) {
                        mStateCounter = mStateCounter + 1;
                        if (mStateCounter > 20) {
                            if (MapRandomBelow(20) == 0) {
                                mStateCounter = 0;
                                mTurnHeading = MapRandomSigned(0x3244);
                            }
                        }
                    }
                    heading = mHeading;
                    if (mTurnHeading != heading) {
                        mHeading = WrapRadians(heading + ComputeTurnStep(heading, mTurnHeading, GetTurnSpeed()));
                        FaceHeading();
                    }
                }
            }
            break;
    }
}
