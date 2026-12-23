#include "main/code_0203a618.h"
#include "main/code_020411d0.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020415d8.h"
#include "main/code_02041714.h"
#include "main/code_02042acc.h"
#include "main/code_02038a78.h"
#include "main/code_02038b44.h"
#include "main/code_02038fcc.h"
#include "main/code_020399c8.h"
#include "main/code_02039c4c.h"
#include "main/code_02039dac.h"
#include "main/code_02039ed8.h"
#include "main/code_02039f10.h"
#include "main/code_0203a368.h"

#pragma thumb on

// Moves a Pokemon one frame by its move kind and turns it to its target; returns the next state.
s32 Pokemon::AdvanceMove(Vec3 *move, s32 speed) {
    s32 nextState;
    BOOL movesWhileTurning = FALSE;
    s32 distance = GetTargetDistance();
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        speed = GetRunSpeed();
    }
    s32 turnSpeed = GetTurnSpeed();
    // One move kind goes four times as fast while out of view.
    if (IsInView() == FALSE && mMoveKind == 36) {
        turnSpeed = turnSpeed << 2;
        speed = speed << 2;
    }
    s32 moveKind = mMoveKind;
    if (mKind == 1 && moveKind == 12) {
        moveKind = 0;
    }
    switch (moveKind) {
        case 6:
        case 7:
        case 8:
            nextState = AdvanceJumpMove(move, speed);
            break;
        case 5:
            nextState = AdvanceSlowingMove(move, speed);
            break;
        case 14:
            nextState = AdvanceSwerveMove(move, speed);
            break;
        case 10:
            nextState = AdvanceFacingMove(move, speed);
            break;
        case 12:
            nextState = AdvanceWeaveMove(move, speed);
            break;
        case 13:
            nextState = AdvanceZigzagMove(move, speed);
            break;
        case 21:
        case 24:
            movesWhileTurning = TRUE;
            nextState = AdvanceGlideMove(move, speed);
            break;
        case 22:
            movesWhileTurning = TRUE;
            nextState = AdvanceSlopeMove(move, speed);
            break;
        case 16:
            movesWhileTurning = TRUE;
            nextState = AdvanceRiseAndFallMove(move, speed);
            break;
        case 20:
            movesWhileTurning = TRUE;
            nextState = AdvanceHoverMove(move, speed);
            break;
        case 15:
        case 17:
        case 18:
        case 19:
        case 23:
        case 37:
            movesWhileTurning = TRUE;
            nextState = AdvanceBobMove(move, speed);
            break;
        case 2:
            movesWhileTurning = TRUE;
            nextState = AdvanceSteadyHeightMove(move, speed);
            break;
        case 4:
            nextState = AdvancePlainMove(move, speed);
            break;
        default:
            movesWhileTurning = TRUE;
            nextState = AdvanceWalkMove(move, speed);
            break;
    }
    // Turn gradually; the picture's direction changes only after a short hold.
    if (mSteersToTarget != 0 && mNearTarget == 0) {
        mTargetHeading = GetTargetHeading();
        s32 angle = ComputeTurnStep(mHeading, mTargetHeading, turnSpeed);
        angle = WrapRadians(angle + mHeading);
        mHeading = angle;
        if (mFacingHoldTimer == 0) {
            FaceHeading();
            mFacingHoldTimer = 3;
        }
        s32 facing = GetFacing();
        if (facing != GetPokemonHeadingQuadrant(angle)) {
            if (mFacingHoldTimer != 0) {
                mFacingHoldTimer = mFacingHoldTimer - 1;
            }
        } else {
            mFacingHoldTimer = 3;
        }
        if (mTargetHeading == mHeading) {
            mReachedTargetHeading = TRUE;
        } else {
            mReachedTargetHeading = FALSE;
            // A Pokemon that may not move while turning stands until the heading is reached.
            if (movesWhileTurning == 0 || mTurnInPlaceTimer != 0) {
                move->z = 0;
                move->x = move->z;
            }
        }
    }
    if (mTurnInPlaceTimer != 0) {
        mTurnInPlaceTimer = mTurnInPlaceTimer - 1;
    }
    if (nextState != 0 && mState == POKEMON_STATE_RUN_TO_VIEW_EDGE && distance < 0x1000) {
        u16 restState = mTargetHeight > 0 ? POKEMON_STATE_VIEW_EDGE_AIR_REST : POKEMON_STATE_VIEW_EDGE_GROUND_REST;
        nextState = restState;
    } else if (nextState != 0 && mKind == 2 && GetNoInKind() == SPECIES_NO_BOOMANDA && mNoActionTimer == 0 &&
               mSpeciesTimerExpired != 0 && mFlying != 0) {
        mFlying = FALSE;
        nextState = POKEMON_STATE_DROP_SHAKE;
    }
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        if (mMoveKind != 36 && GetAnimation() == 8) {
            move->z = 0;
            move->x = move->z;
        }
        if (nextState != 0) {
            StopRecordEffect();
        }
    }
    return nextState;
}
