#include "types.h"
#include "Pokemon/pokemon_contact.h"
#include "Character/spawns_from_character.h"
#include "Map/map_and_party_access.h"
#include "Pokemon/pokemon.h"

#pragma thumb on

// Fades out, moves to the target and fades back in.
void Pokemon::UpdateFadeMoveState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SetCollisionEnabled(FALSE);
            mStateCounter = 64;
            SpawnNoticeEffect();
            mStep = 1;
            break;
        case 1:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                PickMoveTarget(this);
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                mStateCounter = 0;
                mStep = 3;
            }
            break;
        case 3:
            mStateCounter = mStateCounter + 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter >= 64) {
                mAlpha = 30;
                timer = mNoActionTimer;
                if (timer < 300) {
                    mNoActionTimer = 300;
                }
                SetCollisionEnabled(TRUE);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Heads through the air to a wandering point and takes up rest once it is down.
void Pokemon::UpdateLandingState(Vec3 *velocity) {
    s32 i;
    s32 j;
    s32 timer;
    Vec3 point;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            const Vec3 &destination = PickWanderPoint(this);
            mTarget.x = destination.x;
            mTarget.y = destination.y;
            mTarget.z = destination.z;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPosition()->y < 0x1000) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
    // Some Pokemon steer while moving: at the player, or else at an end of the line in sight.
    if (GetSightAction() == POKEMON_ACTION_LANDING) {
        if (mKind == POKEMON_KIND_FIELD) {
            Vec3 *playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
        } else if (FindLineEndInSight(this, &point, &i, &j) != FALSE) {
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
        }
    }
}
