#include "main/code_02041714.h"

s32 Pokemon::GetAnimation() {
    s32 anim = mAnimation;
    if (anim == POKEMON_ANIM_ATTACK2) {
        anim = POKEMON_ANIM_ATTACK1;
    }
    return anim;
}
