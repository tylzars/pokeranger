#include "main/code_020415d8.h"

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
