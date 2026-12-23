#include "main/code_02037290.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020413cc.h"
#include "main/code_02042b4c.h"
#include "main/code_02041324.h"
#include "main/code_02042b68.h"
#include "main/code_02040d7c.h"
#include "main/code_02041714.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_0203a91c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02042d84.h"
#include "main/code_02044934.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_020020d4.h"
#include "main/code_02042e7c.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

// Turns toward the focused spot, then moves on to its effect.
void Pokemon::UpdateTurnToFocusState(Vec3 *velocity) {
    Vec3 point;
    Vec3 focus;
    s32 difference;
    s32 heading;

    switch (mStep) {
        case 0:
            focus = GetFocusPosition(this);
            point.x = focus.x;
            point.y = focus.y;
            point.z = focus.z;
            mTurnHeading = WrapRadians(GetPointHeading(&point));
            // A certain animation is let finish first, then it snaps round.
            if (GetAnimation() == POKEMON_ANIM_STAND_ATTACK1) {
                mStep = 2;
            } else {
                mStep = 1;
            }
            break;
        case 1:
            difference = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (difference < 0) {
                difference = -difference;
            }
            if (difference < 0x648) {
                SetState(POKEMON_STATE_RECORD_EFFECT);
                break;
            }
            heading = mHeading;
            mHeading = WrapRadians(heading + ComputeTurnStep(heading, mTurnHeading, GetTurnSpeed()));
            FaceHeading();
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData)) {
                mHeading = mTurnHeading;
                FaceHeading();
                SetState(POKEMON_STATE_RECORD_EFFECT);
            }
            break;
    }
}

// After landing and a short wait, kind 0 heads for the player and other kinds decide.
void Pokemon::UpdateFallState(Vec3 *velocity) {
    u32 flags;

    switch (mStep) {
        case 0:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SetCollisionEnabled(TRUE);
                mUsesFlyingCollision = 0;
                flags = mPokemonFlags;
                if (flags & POKEMON_FLAG_REVEAL_FALL_ATTACK) {
                    mFgmHandle[0].Play(SE_ROCK_PEN02);
                } else if (flags & POKEMON_FLAG_REVEAL_FALL) {
                    mFgmHandle[0].Play(SE_GLASS04);
                }
                mStateTimer = 10;
                mStep = 1;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                if (mKind == POKEMON_KIND_FIELD) {
                    ResetActionFields();
                    Vec3 *playerPosition = GetPlayerPosition();
                    mTarget.x = playerPosition->x;
                    mTarget.y = playerPosition->y;
                    mTarget.z = playerPosition->z;
                    mTargetSet = 1;
                    SetState(POKEMON_STATE_MOVE);
                } else {
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// Leaps toward its target; after a jump ahead it also turns the way the player faces.
void Pokemon::UpdateJumpState(Vec3 *velocity) {
    s32 difference;

    switch (mStep) {
        case 0:
            SetMoveAnimation();
            PlaySpeciesStreamSound();
            mHeading = GetTargetHeading();
            FaceHeading();
            if (mState == 16 || mState == POKEMON_STATE_JUMP_AHEAD) {
                if (mState == 16) {
                    mVelocityY = 0;
                } else {
                    mVelocityY = 0x1000;
                }
                mFallAccel = ComputeFallAccel(0x1000);
                mStateValue = ScaleBySpeedRate(0x400);
            } else {
                mVelocityY = GetJumpVelocity();
                mFallAccel = mBaseFallAccel;
                mStateValue = GetRunSpeed();
            }
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            AddHeadingStep(velocity, mStateValue, mHeading);
            mVelocityY += mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SetCollisionEnabled(TRUE);
                mUsesFlyingCollision = 0;
                if (mState == POKEMON_STATE_JUMP_AHEAD) {
                    mTurnHeading = GetPlayerHeading();
                    mStep = 2;
                } else {
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
        case 2:
            mHeading = mTurnHeading;
            FaceHeading();
            difference = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (difference < 0) {
                difference = -difference;
            }
            if (difference < 0x648) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}
