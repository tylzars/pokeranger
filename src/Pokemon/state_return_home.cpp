#include "Character/spawns_from_character.h"
#include "Math/wrap_radians.h"
#include "fixed_arctangent.h"
#include "Pokemon/pokemon.h"

#pragma thumb on

// Runs a Pokemon back to its home spot and hops it into place; gives up if the way is barred.
void Pokemon::UpdateReturnHomeState(Vec3 *velocity) {
    s32 speed = GetRunSpeed();
    s32 value;
    s32 result;
    s32 offsetZ;
    s32 offsetX;
    Vec3 *home;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            // Only head home if the player is not facing roughly from the home spot toward the Pokemon.
            result = GetPlayerHeading();
            offsetZ = GetPosition()->z - mHomePosition.z;
            offsetX = GetPosition()->x - mHomePosition.x;
            result = ComputeTurnStep(result, WrapRadians(FX_Atan2(offsetX, offsetZ)), 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result > 0xc7b) {
                home = &mHomePosition;
                mTarget.x = home->x;
                mTarget.y = home->y;
                mTarget.z = home->z;
                mTurnHeading = GetTargetHeading();
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                ResetMoveState();
                mStep = 1;
            } else {
                SetState(POKEMON_STATE_RETREAT);
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mStep = 2;
            }
            break;
        case 2:
            result = AdvanceMove(velocity, speed);
            if (GetHomeDistance() < 0x4000) {
                SetCollisionEnabled(FALSE);
                mVelocityY = 0x1000;
                mStep = 10;
            } else if (result != 0) {
                // Blocked: turn about and give up.
                mTurnHeading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
                mStep = 3;
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        // Jump the last stretch and settle on landing.
        case 10:
            result = ScaleBySpeedRate(0x400);
            if (GetHomeDistance() > result * 2) {
                AdvanceMove(velocity, result);
            }
            mVelocityY += ComputeFallAccel(0x1000);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SpawnTerrainEffect();
                value = mNoActionTimer;
                if (value < 240) {
                    mNoActionTimer = 240;
                }
                PlayLandingFgm();
                if (mUsesSpawnHeading != 0) {
                    SetHiddenWaitStateWithAngle(mSpawnHeading);
                } else {
                    SetHiddenWaitState();
                }
            }
            break;
    }
    value = mStep;
    if (value < 10 && (mUpdateFrames & 31) == 0) {
        SpawnEffect7a();
    }
}
