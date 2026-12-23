#include "Input/input_mgr.h"
#include "Menu/menu_screens.h"
#include "Player/player_data.h"

// gMoveDirectionByKeys values
#define MOVE_DIRECTION_POS_Z 0
#define MOVE_DIRECTION_NEG_X_POS_Z 1
#define MOVE_DIRECTION_NEG_X 2
#define MOVE_DIRECTION_NEG_X_NEG_Z 3
#define MOVE_DIRECTION_NEG_Z 4
#define MOVE_DIRECTION_POS_X_NEG_Z 5
#define MOVE_DIRECTION_POS_X 6
#define MOVE_DIRECTION_POS_X_POS_Z 7
static const s32 gMoveDirectionByKeys[16] = {-1,
                                             MOVE_DIRECTION_POS_X,
                                             MOVE_DIRECTION_NEG_X,
                                             -1,
                                             MOVE_DIRECTION_NEG_Z,
                                             MOVE_DIRECTION_POS_X_NEG_Z,
                                             MOVE_DIRECTION_NEG_X_NEG_Z,
                                             -1,
                                             MOVE_DIRECTION_POS_Z,
                                             MOVE_DIRECTION_POS_X_POS_Z,
                                             MOVE_DIRECTION_NEG_X_POS_Z,
                                             -1,
                                             -1,
                                             -1,
                                             -1,
                                             -1};

// Moves a steered Pokemon from the keys, its controller or a script, and picks its animation.
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity) {
    s32 directionBits = 0;
    s32 inputX;
    s32 facing;
    s32 strength;
    s32 pressed = 0;
    s32 inputY;
    s32 direction;
    // With nothing steering it, it goes back to deciding.
    if (gGameData->mTuningValues.mSteerPokemonByKeys == 0 && pokemon->mControl == NULL &&
        pokemon->mScriptThread == NULL && pokemon->mScriptControl == NULL) {
        pokemon->SetState(POKEMON_STATE_DECIDE);
        return;
    }
    // Turn the movement input into direction bits and a strength.
    if (pokemon->mControl != NULL || pokemon->mScriptThread != NULL || pokemon->mScriptControl != NULL) {
        pokemon->Character::UpdateVelocity();
        inputX = GetCharacterMoveX(pokemon);
        inputY = GetCharacterMoveY(pokemon);
        if (inputX >= 227) {
            directionBits |= KEY_RIGHT >> 4;
        } else if (inputX <= -227) {
            directionBits |= KEY_LEFT >> 4;
        }
        if (inputY <= -227) {
            directionBits |= KEY_DOWN >> 4;
        } else if (inputY >= 227) {
            directionBits |= KEY_UP >> 4;
        }
        strength = FX_Sqrt(MUL_FIXED12_ROUNDED(inputX, inputX) + MUL_FIXED12_ROUNDED(inputY, inputY));
        if (strength < 0x2aa) {
            strength = 0;
        }
    } else {
        directionBits = (GetHeldKeys(&gInputMgr->mInput) >> 4) & 15;
        pressed = GetPressedKeys(&gInputMgr->mInput);
        strength = 0x955;
    }
    pressed &= KEY_B;
    // One button uses the attack instead of moving.
    if (pressed != 0) {
        if (pokemon->mAttack1Desc != 0) {
            pokemon->SetState(POKEMON_STATE_RECORD_EFFECT);
        }
    } else {
        // The table gives no direction when nothing is held or opposite directions cancel.
        facing = pokemon->mFacing;
        direction = gMoveDirectionByKeys[directionBits];
        if (direction >= 0) {
            s32 speed;
            s32 diagonalSpeed;
            if (strength <= 0) {
                if (pokemon->mFlying != 0 && pokemon->GetPosition()->y > 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_HOVER) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_STAND) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                }
            } else if (strength < 0x1000) {
                if (pokemon->mFlying != 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                    }
                }
            } else {
                if (pokemon->GetAnimation() != POKEMON_ANIM_RUN) {
                    if (SetCharacterObjDesc(pokemon, POKEMON_ANIM_RUN) == FALSE) {
                        if (pokemon->mFlying != 0) {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                            }
                        } else {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                            }
                        }
                    }
                }
            }
            speed = pokemon->GetWalkSpeed();
            // Diagonals are slower on each axis so the pace stays even.
            diagonalSpeed = speed * 7 / 10;
            switch (direction) {
                case MOVE_DIRECTION_POS_Z:
                    velocity->z = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_DOWN_RIGHT);
                    break;
                case MOVE_DIRECTION_NEG_X_POS_Z:
                    velocity->x = -diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_LEFT);
                    break;
                case MOVE_DIRECTION_NEG_X:
                    velocity->x = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_UP_LEFT);
                    break;
                case MOVE_DIRECTION_NEG_X_NEG_Z:
                    velocity->x = -diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_LEFT);
                    break;
                case MOVE_DIRECTION_NEG_Z:
                    velocity->z = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_UP_LEFT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case MOVE_DIRECTION_POS_X_NEG_Z:
                    velocity->x = diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_RIGHT);
                    break;
                case MOVE_DIRECTION_POS_X:
                    velocity->x = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_RIGHT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case MOVE_DIRECTION_POS_X_POS_Z:
                    velocity->x = diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_RIGHT);
                    break;
            }
            velocity->x = MUL_FIXED12_ROUNDED(velocity->x, strength);
            velocity->z = MUL_FIXED12_ROUNDED(velocity->z, strength);
        } else {
            // No direction: drop from a moving animation to standing or hovering.
            switch (pokemon->GetAnimation()) {
                case POKEMON_ANIM_STAND:
                case POKEMON_ANIM_HOVER:
                    break;
                case POKEMON_ANIM_FLY:
                case POKEMON_ANIM_FLY_STAND:
                case POKEMON_ANIM_STAND_FLY:
                    if (pokemon->mHoverDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                    break;
                default:
                    if (pokemon->mStandDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                    break;
            }
        }
    }
    pokemon->mHeading = GetFacingHeading(pokemon->GetFacing());
}
