#include "main/code_0203a54c.h"
#include "main/code_02041714.h"

void Pokemon::SetMoveAttackAnim() {
    switch (GetAnimation()) {
        case POKEMON_ANIM_STAND_ATTACK1:
            SetAnimation(POKEMON_ANIM_ATTACK1);
            break;
        case POKEMON_ANIM_ATTACK1:
            if (mMoveKind == 36 && mStandAttack1Desc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
            }
            break;
        default:
            if (mStandAttack1Desc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
            } else {
                SetAnimation(POKEMON_ANIM_ATTACK1);
            }
            break;
    }
}
