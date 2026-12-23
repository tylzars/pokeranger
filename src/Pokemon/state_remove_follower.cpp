#include "types.h"
#include "Pokemon/pokemon_contact.h"
#include "Character/character_handle.h"
#include "Party/party_and_map_shake_calls.h"
#include "Effect/effect_handle.h"
#include "Pokemon/pokemon.h"
#include "Save/game_data.h"

// Attacks while the player is close; an attack that runs long enough also sends away the nearest follower.
void Pokemon::UpdateRemoveFollowerState(Vec3 *velocity) {
    Pokemon *follower;
    s32 distance;
    s32 step;
    Vec3 position;
    Vec3 direction;
    EffectHandle effect;
    TurnTowardPlayer();
    step = mStep;
    // The countdown to that only runs after the shot, while the attack animations still play.
    if (step >= 10 && mStateCounter > 0) {
        mStateCounter = mStateCounter - 1;
        if (mStateCounter == 0) {
            follower = StateFindNearestFollower();
            if (follower != NULL) {
                follower->StartHopThenRemove();
                RemovePartyCharacter(follower->GetCharacterPartyIndex(), follower);
            }
        }
    }
    switch (mStep) {
        case 0:
            mStateTimer = 0;
            SetAnimation(POKEMON_ANIM_STAND);
            SpawnOverheadEffect();
            mStep = 1;
        case 1:
            distance = GetPlayerDistance();
            if (distance < GetFarDistance()) {
                if (distance < GetNearDistance()) {
                    if (mStateTimer == 0) {
                        if (mStandAttack1Desc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                            mStep = 2;
                        } else {
                            SetAnimation(POKEMON_ANIM_ATTACK1);
                            mStep = 3;
                        }
                    }
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStep = 3;
            }
            break;
        case 3:
            PlaySpeciesStreamSound();
            mStateTimer = 240;
            position = GetFacingPointPosition(GetFacing());
            direction = GetAngleVector(mHeading);
            SpawnKindFlagEffect(&effect, this, 0x140, &position, &direction, 0xffff);
            mStateCounter = 30;
            mStep = 10;
            break;
        case 10:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (mAttack1StandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                    mStep = 11;
                } else {
                    SetAnimation(POKEMON_ANIM_STAND);
                    mStep = 1;
                }
            }
            break;
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 1;
            }
            break;
    }
}

// Finds the nearest kind 1 Pokemon of a species not excluded, within the far distance; else NULL.
Pokemon *Pokemon::StateFindNearestFollower() {
    Pokemon *object;
    Pokemon *nearest = NULL;
    s32 nearestDist = 0x7fffffff;
    for (object = mList->mFirst; object != NULL; object = object->mNext) {
        if (object != this && (object->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
            object->mKind == POKEMON_KIND_FOLLOWER) {
            PokemonDataTable *speciesTable = gPokemonDataTable;
            if (speciesTable->IsExcludedSpecies(object->GetCharacterId()) == FALSE) {
                Vec3 *pos = GetPosition();
                Vec3 *otherPos = object->GetPosition();
                Vec3 *pos2 = GetPosition();
                Vec3 *otherPos2 = object->GetPosition();
                s32 dist = ComputeLength2D(pos->x - otherPos->x, pos2->z - otherPos2->z);
                if (dist < nearestDist) {
                    nearest = object;
                    nearestDist = dist;
                }
            }
        }
    }
    if (nearestDist > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}
