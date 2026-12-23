#include "Pokemon/facing_set.h"
#include "Character/character_obj_desc.h"
#include "Character/character_mgr.h"

#pragma thumb on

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
