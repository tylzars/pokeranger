#include "main/code_020384c8.h"
#include "main/code_020a5c54.h"
#include "main/code_0203041c.h"
#include "main/code_0203ce74.h"
#include "main/code_02042e7c.h"
#include "main/code_020415d8.h"
#include "main/code_02047210.h"
#include "main/code_02042acc.h"
#include "main/code_020426a4.h"
#include "main/code_02041714.h"
#include "main/code_02041584.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203a618.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"
#include "main/code_0201dba4.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

// State handler for moving: turns to the target, moves, then picks the next state.
void Pokemon::AdvanceMoveState(Vec3 *move) {
    BOOL blocked;
    int nextState;
    int value;
    s32 sine;
    s32 probeX;
    s32 cosine;
    int speed;
    Vec3 position;
    Vec3 probe;
    UpdateOvershootTargetAndClearCount();
    switch (mStep) {
        case 0:
            mHeading = GetFacingHeading(GetFacing());
            mTurnOnly = FALSE;
            if (mState != POKEMON_STATE_MOVE_TO_POINT) {
                if (mKind == POKEMON_KIND_FOLLOWER) {
                    if (gModeMgr->IsDraggingOrHelping()) {
                        Map *view = mAccessMap;
                        if (IsBoxInMapView(view, GetPosition(), -32, -32)) {
                            SetState(POKEMON_STATE_GROUND_REST);
                            return;
                        }
                    }
                }
                if (mTargetSet == 0 && mKind != POKEMON_KIND_FOLLOWER) {
                    PickMoveTarget(this);
                }
            }
            if (mState == POKEMON_STATE_MOVE_ATTACK) {
                SpawnOverheadEffect();
                PlaySpeciesStreamSound();
                StopRecordEffect();
            }
            mTargetSet = FALSE;
            mStep = ShouldTurnFirst() ? 2 : 10;
            if (mTurnOnly != 0) {
                mStep = 20;
            }
            if (mMoveKind == POKEMON_MOVE_KIND_HIDE_WHILE_MOVING) {
                if (mHidesWhileMoving != 0) {
                    if (mStandWalkDesc != 0) {
                        if (GetAnimation() == POKEMON_ANIM_STAND) {
                            SetAnimation(POKEMON_ANIM_STAND_WALK);
                            mStep = 1;
                        }
                    }
                    SetCollisionEnabled(FALSE);
                    SpawnEffect9b();
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POP01));
                }
            } else if (mFlying != 0) {
                if (mStandFlyDesc != 0 && GetAnimation() != POKEMON_ANIM_FLY) {
                    SetAnimation(POKEMON_ANIM_STAND_FLY);
                    mStep = 1;
                } else {
                    SetAnimation(POKEMON_ANIM_FLY);
                }
            } else {
                if (mStandWalkDesc != 0 && GetAnimation() != POKEMON_ANIM_WALK) {
                    SetAnimation(POKEMON_ANIM_STAND_WALK);
                    mStep = 1;
                } else {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
            ResetMoveState();
            break;
        case 1:
            if (mHidesWhileMoving == 0) {
                TurnTowardTarget();
            }
            if (mAnim.IsAnimEnding(mData)) {
                if (GetAnimation() == POKEMON_ANIM_STAND_FLY) {
                    SetAnimation(POKEMON_ANIM_FLY);
                } else if (GetAnimation() == POKEMON_ANIM_STAND_ABILITY) {
                    SetAnimation(POKEMON_ANIM_ABILITY);
                } else if (GetAnimation() != POKEMON_ANIM_ABILITY) {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
                if (mHidesWhileMoving != 0) {
                    mHidden = TRUE;
                    if (ShouldTurnFirst()) {
                        mHeading = GetTargetHeading();
                        FaceHeading();
                    }
                    mStep = 10;
                } else {
                    mStep = ShouldTurnFirst() ? 2 : 10;
                }
                if (mTurnOnly != 0) {
                    mStep = 20;
                }
            }
            break;
        case 2:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (value < 0) {
                value = -value;
            }
            if (value < 0x648) {
                mStep = 10;
            }
            break;
        case 10:
            if (mKind == POKEMON_KIND_FIELD && mFlying == 0) {

                int heading;
                int angle;
                int k;
                s32 spread;
                heading = mHeading;
                position = *GetPosition();
                spread = -RADIANS_QUARTER_TURN;
                blocked = FALSE;
                k = 0;
                for (; k < 5; k++) {
                    angle = WrapRadians(heading + spread);
                    spread += RADIANS_EIGHTH_TURN;
                    sine = LookupSin(angle);
                    probeX = position.x + (-sine << 1);
                    cosine = LookupCos(angle);
                    SetVec(&probe, probeX, position.y, position.z + (-cosine << 1));
                    if (IsBlockedPosition(&probe)) {
                        blocked = TRUE;
                        break;
                    }
                }
                if (blocked != 0) {
                    mTurnHeading = GetTargetHeading();
                    value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
                    if (value < 0) {
                        value = -value;
                    }
                    if (value > 0) {
                        TurnTowardHeading(mTurnHeading);
                        break;
                    }
                }
            }
            mStep = 11;
        case 11:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                s32 x = mFollowPoint.x;
                s32 y = mFollowPoint.y;
                s32 z = mFollowPoint.z;
                mTarget.x = x;
                mTarget.y = y;
                mTarget.z = z;
            }
            if (mState == POKEMON_STATE_MOVE_TO_POINT) {
                speed = mMoveToSpeed;
            } else if (mRunning != 0) {
                speed = GetRunSpeed();
            } else {
                speed = GetWalkSpeed();
            }
            if (speed > 0) {
                nextState = AdvanceMove(move, speed);
                if (nextState == 0) {
                    break;
                }
                if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
                    StopActionEffect(this);
                }
                switch (mState) {
                    case POKEMON_STATE_RANDOM_TARGET_MOVE:
                        switch (nextState) {
                            case POKEMON_STATE_GROUND_REST:
                            case POKEMON_STATE_AIR_REST:
                                nextState = POKEMON_STATE_DECIDE;
                                break;
                        }
                        break;
                    case POKEMON_STATE_MOVE_ATTACK:
                        value = GetNoActionTime();
                        if (mNoActionTimer < value) {
                            mNoActionTimer = value;
                        }
                        break;
                    case POKEMON_STATE_MOVE_TO_POINT:
                        nextState = POKEMON_STATE_DECIDE;
                        break;
                }
                if (mFollowPointPicked != 0) {
                    mUnk_664 = TRUE;
                }
                SetState(nextState);
            } else {
                if (mFollowPointPicked != 0) {
                    mUnk_664 = TRUE;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 20:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            value = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (value < 0) {
                value = -value;
            }
            if (value == 0) {
                SetState((u16) GetRestState());
            }
            break;
    }
    if (mSpawnsEffect7a != 0) {
        if ((mUpdateFrames & 0x1f) == 0) {
            SpawnEffect7a();
        }
    }
    if (mFlying == 0) {
        if (mMoveKind != 6 && mMoveKind != 7 && mMoveKind != POKEMON_MOVE_KIND_HIGH_JUMP) {
            ApplyFall(move);
        }
    }
}
#pragma thumb off
