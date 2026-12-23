#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_0201dba4.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_0200db4c.h"
#include "main/code_02007818.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_020029a8.h"
#include "main/code_02002e00.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"
#include "main/code_0201dba4.h"
#include "main/code_020b132c.h"

#pragma thumb off

s32 Player::StopAndEnterFallHideState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterFallHideState();
    return 1;
}

// The jump gravity is capped at twice the deceleration that the move speed is derived from.
s32 Player::StartLaunchToward(Vec3 *goal) {
    mVerticalVelocity = 0;
    ClearVelocity();
    Vec3 offset;
    offset.x = goal->x;
    offset.y = goal->y;
    offset.z = goal->z;
    SubtractVec(&offset, GetPosition());
    offset.y = 0;
    s32 distance = VEC_Mag(&offset);
    s32 deceleration = (mPlayerParams->mJumpMoveDecel << 9) / 3600;
    mJumpMoveSpeed = FX_Sqrt(MUL_FIXED12_ROUNDED(distance << 1, deceleration));
    mLandingPos.x = goal->x;
    mLandingPos.y = goal->y;
    mLandingPos.z = goal->z;
    mJumpRiseSpeed = mJumpMoveSpeed;
    PlayerParams *params = mPlayerParams;
    s32 maxGravity = (params->mJumpMoveDecel << 9) / 3600 * 2;
    s32 gravity = (params->mJumpMoveGravityMax << 9) / 3600;
    if (gravity >= maxGravity) {
        mJumpGravity = maxGravity;
    } else {
        mJumpGravity = gravity;
    }
    mJumpHeight = 0;
    SetDamageFlash(TRUE);
    EnterLaunchState(goal);
    return 1;
}

BOOL Player::StartRide(Character *pokemon) {
    s32 rideKind;
    s32 pokemonId = pokemon->GetCharacterId();
    if (pokemonId == SPECIES_DODO) {
        rideKind = PLAYER_RIDE_KIND_DODO;
    } else if (pokemonId == SPECIES_DODORIO) {
        rideKind = PLAYER_RIDE_KIND_DODORIO;
    } else if (pokemonId == SPECIES_LAPLACE) {
        rideKind = PLAYER_RIDE_KIND_LAPLACE;
    } else {
        rideKind = PLAYER_RIDE_KIND_NONE;
    }
    SetCharacterHandle(&mRideHandle, pokemon);
    if (rideKind != PLAYER_RIDE_KIND_LAPLACE) {
        Vec3 position = *GetPosition();
        position.z -= 0x200;
        SetRunControl(gCharacterMgr, pokemon, &position);
        pokemon->mDisabled = 1;
        pokemon->mFlags &= ~COLLISION_FLAG_SOLID;
    }
    mVerticalVelocity = 0;
    ClearVelocity();
    s32 heading;
    if (mAnimator.mAngle > 0) {
        heading = 0x25b3;
    } else {
        heading = -0x25b3;
    }
    if (rideKind != PLAYER_RIDE_KIND_LAPLACE) {
        EnterRideWaitState();
    } else {
        EnterLaplaceJumpOnState();
    }
    SetupRide(rideKind, TRUE);
    SetCharacterHeading(this, heading);
    SetRideHeading(heading);
    return TRUE;
}

Character *Player::PlaceRidePokemon() {
    Character *pokemon;
    pokemon = mRideHandle.GetCharacter();
    if (pokemon) {
        s32 index = FindMemberIndex(&gGameData->mParties[mPartyIndex], pokemon);
        Party *party = &gGameData->mParties[mPartyIndex];
        if (party->mMembers[index].mKind == 1) {
            party->mMembers[index].mData.mRidden = 0;
        }
        pokemon->LeaveOutOfPlayState();
        pokemon->SetPosition(GetPosition());
    } else {
        PokemonSpawnParams spawn;
        switch (mRideKind) {
            case PLAYER_RIDE_KIND_DODO:
                spawn.mSpecies = SPECIES_DODO;
                break;
            case PLAYER_RIDE_KIND_DODORIO:
                spawn.mSpecies = SPECIES_DODORIO;
                break;
        }
        spawn.mKind = POKEMON_KIND_FIELD;
        spawn.mPokemonFlags = 0;
        spawn.mPosition = *GetPosition();
        spawn.mPosition.z += 0x200;
        spawn.mHeading = 0;
        spawn.mSpawnMapId = 0;
        spawn.mSpawnId = -1;
        spawn.mPartyIndex = 0;
        spawn.mSourcePokemon = NULL;
        pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawn, mAccessMap);
        SetWaitControl(gCharacterMgr, pokemon);
    }
    return pokemon;
}

static inline BOOL IsMemberRidden(Party *party, s32 index) {
    s32 found = 0;
    if (party->mMembers[index].mKind == 1 && party->mMembers[index].mData.mRidden != 0) {
        found = 1;
    }
    return found;
}

BOOL Player::StopRide(Vec3 *goal, BOOL isAnimated, s32 ridePokemonLeaves) {
    mRidePokemonLeaves = ridePokemonLeaves;
    SetCharacterHandle(&mRideHandle, NULL);
    if (mKind == 1) {
        Party *party = &gGameData->mParties[mPartyIndex];
        s32 count = party->mMemberCount;
        s32 i;
        for (i = 0; i < count; i++) {
            if (IsMemberRidden(&gGameData->mParties[mPartyIndex], i)) {
                SetCharacterHandle(&mRideHandle, GetMemberCharacter(party, i));
                break;
            }
        }
    }
    if (isAnimated) {
        if (mRideKind == PLAYER_RIDE_KIND_LAPLACE) {
            EnterLaplaceJumpOffState(goal);
        } else {
            EnterRideJumpOffState();
        }
    } else {
        PlaceRidePokemon();
        ReleaseRide();
        EnterRestState();
    }
    return TRUE;
}

void Player::StartPose(BOOL isHeld) {
    EnumInt state = (EnumInt) mState;
    if (gPlayerStateFlags[state].mFlags[11] != 0) {
        if (isHeld) {
            TryEnterState(PLAYER_STATE_HELD_POSE);
        } else {
            TryEnterState(PLAYER_STATE_POSE);
        }
    }
}

void Player::StopPose() {
    if ((u32) (mState - PLAYER_STATE_POSE) > 1) {
        return;
    }
    ReleaseExtraBillboard();
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    EnterRestState();
}

void Player::SetSecondPose(BOOL isOn) {
    if (isOn) {
        TryEnterState(PLAYER_STATE_SECOND_POSE);
    } else {
        TryEnterState(PLAYER_STATE_REST);
    }
}

s32 Player::StartCharacterJump() {
    return EnterCharacterJumpState();
}

void Player::StopCharacterJump() {
    EnterLandingState(10);
}

BOOL Player::HasMapIcon() {
    if (mKind == 1) {
        return TRUE;
    }
    if (mKind == 2) {
        if (GetMemberIndex() == 0xff) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::StartHover(s32 param_1) {
    if (param_1 == 0) {
        param_1 = 0x2000;
    }
    EnterHoverState();
    mUnk_6e8 = param_1;
    return TRUE;
}

void Player::StartPendingLadderClimb() {
    s32 state = mState;
    if (state == PLAYER_STATE_LADDER_WAIT) {
        FaceDownAndDisableTurn();
        EnterLadderState();
        mFgmHandles[0].Play(GetLadderStepFgm(GetProbeTerrainAt(*this, GetPosition())));
    } else if (state == PLAYER_STATE_LADDER_DOWN_WAIT) {
        FaceDownAndDisableTurn();
        EnterLadderDownState();
    }
}

BOOL ModeBase::TryRequestCaptureAt(s32 player, Vec3 *position, Character *character) {
    return FALSE;
}

BOOL ModeMgr::TryRequestCaptureAt(s32 player, Vec3 *position, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->TryRequestCaptureAt(player, position, character);
    }
    return FALSE;
}

BOOL ModeBase::ForceCaptureAt(s32 player, Vec3 *position, Character *character) {
    return FALSE;
}

BOOL ModeMgr::ForceCaptureAt(s32 player, Vec3 *position, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ForceCaptureAt(player, position, character);
    }
    return FALSE;
}

// Reacts to a shape that touches the player; what happens depends on the attack's hit kind.
void Player::OnCollide(CollCommon *other) {
    Player *self = this;
    u8 type = other->mKindBits;
    s32 knockbackSpeed;
    Vec3 push;
    Vec3 midpoint;
    Vec3 selfPos;
    Vec3 hitPos;
    if (self->mKind == 1) {
        if (self->mInvincible != 0) {
            return;
        }
        if (self->mHitDisabled != 0) {
            return;
        }
        if (self->mNoHitTimer != 0) {
            return;
        }
        // Only an attack shape that is allowed to hit players counts.
        if (type == 2) {
            if (other->CanCollideWithPlayer() != FALSE) {
                return;
            }
        }
        if (type != 32) {
            return;
        }
        if (other->CanCollideWithPlayer() == FALSE) {
            return;
        }
        if (self->mAccessMap == NULL) {
            return;
        }
        MapParams *mapRecord = self->mAccessMap->mParams;
        s32 isHitIgnored;
        if (mapRecord) {
            isHitIgnored = mapRecord->mPlayerActionsDisabled != 0;
        } else {
            isHitIgnored = 0;
        }
        if (isHitIgnored) {
            return;
        }
        u8 hitKind = other->mHitKind;
        Character *source = other->mOwner;
        // Each kind of hit is taken only in the states that allow it.
        if (hitKind == HIT_KIND_CAPTURE) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[7] == 0) {
                return;
            }
            if (self->mCharacterFlags & 0x80000) {
                return;
            }
            if (source->mCharacterFlags & 0x80000) {
                return;
            }
            Party *party = &gGameData->mParties[self->mPartyIndex];
            gModeMgr->TryRequestCaptureAt(self->mPartyIndex, &party->mCameraGoal, source);
            self->mNoHitTimer = 60;
        } else if (hitKind == HIT_KIND_KNOCKBACK) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[8] == 0) {
                return;
            }
            push.z = 0;
            push.y = 0;
            push.x = 0;
            // Push away along the attacker's direction, or from the shape when there is no attacker.
            if (source) {
                source->GetStoredOrPlayerDirection(&push, &knockbackSpeed);
                knockbackSpeed =
                    MUL_FIXED12_ROUNDED(knockbackSpeed, (self->mPlayerParams->mKnockbackScalePercent << 12) / 100);
            } else {
                Vec3 *selfShapePos = self->GetShapePosition();
                selfPos.x = selfShapePos->x;
                selfPos.y = selfShapePos->y;
                selfPos.z = selfShapePos->z;
                CopyVec(&push, &selfPos);
                Vec3 *otherShapePos = other->GetShapePosition();
                hitPos.x = otherShapePos->x;
                hitPos.y = otherShapePos->y;
                hitPos.z = otherShapePos->z;
                SubtractFromVec(&push, hitPos);
                push.y = 0;
                knockbackSpeed = (self->mPlayerParams->mKnockbackSpeed << 12) / 100;
            }
            if (IsZeroVec(&push) == FALSE) {
                ResizeVec(&push, knockbackSpeed);
                push.y = (self->mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
                if (self->mRideKind != PLAYER_RIDE_KIND_NONE) {
                    self->EnterRideDamageState(&push, (self->mPlayerParams->mKnockbackGravity << 9) / 3600);
                } else {
                    self->EnterDamageState(&push, (self->mPlayerParams->mKnockbackGravity << 9) / 3600);
                }
            } else {
                if (self->mRideKind != PLAYER_RIDE_KIND_NONE) {
                    self->EnterRideDamageStateStill();
                } else {
                    self->EnterDamageStateStill();
                }
            }
            self->SetDamageFlash(TRUE);
            self->mUpdateHoldTimer = self->mPlayerParams->mKnockbackHoldFrameCount;
            s32 invincibleFrameCount = self->mPlayerParams->mKnockbackInvincibleFrameCount;
            self->mInvincibleTimer = invincibleFrameCount;
            if (invincibleFrameCount > 0) {
                self->mInvincible = TRUE;
            } else {
                self->mInvincible = FALSE;
            }
        } else if (hitKind == HIT_KIND_FORCED_CAPTURE) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[9] == 0) {
                return;
            }
            if (source == NULL) {
                return;
            }
            Vec3 *selfShapePos = self->GetShapePosition();
            midpoint.x = selfShapePos->x;
            midpoint.y = selfShapePos->y;
            midpoint.z = selfShapePos->z;
            // Start the capture halfway between the player and the shape.
            AddCopyToVec(&midpoint, *other->GetShapePosition());
            ScaleVec(&midpoint, 0x800);
            gModeMgr->ForceCaptureAt(self->mPartyIndex, &midpoint, source);
            self->mNoHitTimer = 3;
        } else if (hitKind == HIT_KIND_PLAYER_LAUNCH) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[10] == 0) {
                return;
            }
            if (source == NULL) {
                return;
            }
            if (source->TryStartPlayerLaunch(self) != FALSE) {
                self->StopAndEnterFallHideState();
            }
        }
    } else if (self->mKind == 2) {
        // A non-player character only starts captures, and only when flagged for it.
        if ((self->mCharacterFlags & 0x80000) == 0) {
            return;
        }
        if (self->mInvincible != 0) {
            return;
        }
        if (self->mHitDisabled != 0) {
            return;
        }
        if (self->mNoHitTimer != 0) {
            return;
        }
        if (type != 32) {
            return;
        }
        if (other->CanCollideWithPlayer() == FALSE) {
            return;
        }
        u8 hitKind = other->mHitKind;
        Character *source = other->mOwner;
        if (hitKind != HIT_KIND_CAPTURE) {
            if (hitKind != HIT_KIND_KNOCKBACK) {
                return;
            }
        }
        {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[7] != 0) {
                ModeMgr *modeMgr = gModeMgr;
                modeMgr->TryRequestCaptureAt(self->mPartyIndex, self->GetPosition(), source);
            }
        }
    }
}
