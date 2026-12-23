#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon.h"
#include "Player/player_states_and_movement.h"
#include "Collision/map_collision.h"
#include "Sound/sound_mgr.h"
#include "Character/character.h"
#include "Character/character_mgr.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "fixed_arctangent.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"
#include "Pokemon/pokemon_record_values.h"

void Pokemon::PlayLandingFgm() {
    u32 terrain = GetProbeTerrainAt(*this, GetPosition());
    switch (terrain) {
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            mFgmHandle[0].Play(SE_POKE_BUSH);
            break;
        case 4:
        case 8:
        case 0x10:
            mFgmHandle[0].Play(SE_POKE_DIVE);
            break;
    }
}

// Switches the animation and keeps the facing.
void Pokemon::SetAnimation(s32 animation) {
    int oldAnimation = mAnimation;
    int facing;
    if (animation != oldAnimation) {
        if (mAttack2Desc != 0) {
            facing = mFacing;
            // In these two animations mFacing holds one of two sides, turned back here.
            if (oldAnimation == POKEMON_ANIM_ATTACK1) {
                if (facing == 0) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                } else {
                    facing = POKEMON_FACING_DOWN_RIGHT;
                }
            } else if (oldAnimation == POKEMON_ANIM_ATTACK2) {
                if (facing == 0) {
                    facing = POKEMON_FACING_UP_LEFT;
                } else {
                    facing = POKEMON_FACING_UP_RIGHT;
                }
            }
            if (animation == POKEMON_ANIM_ATTACK1) {
                switch (facing) {
                    case POKEMON_FACING_DOWN_LEFT:
                        SetCharacterAnim(this, 0, TRUE);
                        SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK1);
                        break;
                    case POKEMON_FACING_UP_LEFT:
                        SetCharacterAnim(this, 0, TRUE);
                        SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK2);
                        break;
                    case POKEMON_FACING_UP_RIGHT:
                        SetCharacterAnim(this, 1, TRUE);
                        SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK2);
                        break;
                    case POKEMON_FACING_DOWN_RIGHT:
                        SetCharacterAnim(this, 1, TRUE);
                        SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK1);
                        break;
                }
            } else {
                SetCharacterObjDesc(this, animation);
                SetCharacterAnim(this, facing, TRUE);
            }
        } else {
            SetCharacterObjDesc(this, animation);
        }
    }
}

s32 Pokemon::GetAnimation() {
    s32 anim = mAnimation;
    if (anim == POKEMON_ANIM_ATTACK2) {
        anim = POKEMON_ANIM_ATTACK1;
    }
    return anim;
}

// Turns to a facing, changing the animation only when the picture for it differs.
void Pokemon::SetFacing(s32 facing) {
    int oldFacing = mFacing;
    // In two animations of some species, a facing is one of two sprite sets shown on one of two sides.
    if (mAttack2Desc != 0) {
        if (mAnimation == POKEMON_ANIM_ATTACK1) {
            switch (facing) {
                case POKEMON_FACING_DOWN_LEFT:
                    if (oldFacing != 0) {
                        SetCharacterAnim(this, 0, TRUE);
                    }
                    break;
                case POKEMON_FACING_UP_LEFT:
                    SetCharacterAnim(this, 0, TRUE);
                    SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK2);
                    break;
                case POKEMON_FACING_UP_RIGHT:
                    SetCharacterAnim(this, 1, TRUE);
                    SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK2);
                    break;
                case POKEMON_FACING_DOWN_RIGHT:
                    if (oldFacing != 1) {
                        SetCharacterAnim(this, 1, TRUE);
                    }
                    break;
            }
        } else if (mAnimation == POKEMON_ANIM_ATTACK2) {
            switch (facing) {
                case POKEMON_FACING_DOWN_LEFT:
                    SetCharacterAnim(this, 0, TRUE);
                    SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK1);
                    break;
                case POKEMON_FACING_UP_LEFT:
                    if (oldFacing != 0) {
                        SetCharacterAnim(this, 0, TRUE);
                    }
                    break;
                case POKEMON_FACING_UP_RIGHT:
                    if (oldFacing != 1) {
                        SetCharacterAnim(this, 1, TRUE);
                    }
                    break;
                case POKEMON_FACING_DOWN_RIGHT:
                    SetCharacterAnim(this, 1, TRUE);
                    SetCharacterObjDesc(this, POKEMON_ANIM_ATTACK1);
                    break;
            }
        } else if (facing != oldFacing) {
            SetCharacterAnim(this, facing, TRUE);
        }
    } else if (facing != oldFacing) {
        SetCharacterAnim(this, facing, TRUE);
    }
}

u32 Pokemon::GetFacing() {
    if (mAttack2Desc != 0) {
        if (mAnimation == POKEMON_ANIM_ATTACK1) {
            if (mFacing == 0) {
                return POKEMON_FACING_DOWN_LEFT;
            }
            return POKEMON_FACING_DOWN_RIGHT;
        }
        if (mAnimation == POKEMON_ANIM_ATTACK2) {
            if (mFacing == 0) {
                return POKEMON_FACING_UP_LEFT;
            }
            return POKEMON_FACING_UP_RIGHT;
        }
        return mFacing;
    }
    return mFacing;
}

void Pokemon::FaceHeading() {
    SetFacing(GetPokemonHeadingQuadrant(mHeading));
}

void Pokemon::SetMoveAnimation() {
    if (GetNoInKind() == SPECIES_NO_RAYQUAZA) {
        SetAnimation(POKEMON_ANIM_FLY);
    } else if (mFlying != 0) {
        SetAnimation(POKEMON_ANIM_FLY);
    } else {
        SetAnimation(POKEMON_ANIM_WALK);
    }
}

s32 Pokemon::GetPlayerHeading() {
    s32 deltaZ = GetPosition()->z - GetPlayerPosition()->z;
    return WrapRadians(FX_Atan2(GetPosition()->x - GetPlayerPosition()->x, deltaZ));
}

s32 Pokemon::GetTargetHeading() {
    s32 deltaZ = GetPosition()->z - mTarget.z;
    return WrapRadians(FX_Atan2(GetPosition()->x - mTarget.x, deltaZ));
}

s32 Pokemon::GetPointHeading(Vec3 *point) {
    s32 deltaZ = GetPosition()->z - point->z;
    return WrapRadians(FX_Atan2(GetPosition()->x - point->x, deltaZ));
}

void Pokemon::TurnTowardPlayer() {
    s32 heading = GetPlayerHeading();
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void Pokemon::TurnTowardTarget() {
    s32 heading = GetTargetHeading();
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void Pokemon::TurnTowardHeading(s32 heading) {
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

// TRUE when the heading is within the record's view angle.
BOOL Pokemon::IsHeadingInView(s32 heading) {
    s32 difference = ComputeTurnStep(mHeading, heading, 0x3243);
    s32 limit = GetSightAngle();
    if (difference < 0) {
        difference = -difference;
    }
    if (difference < limit) {
        return TRUE;
    }
    return FALSE;
}
