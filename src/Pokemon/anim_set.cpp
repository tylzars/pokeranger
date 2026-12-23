#include "Pokemon/anim_set.h"
#include "Character/character_obj_desc.h"
#include "Character/character_mgr.h"

#pragma thumb on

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
