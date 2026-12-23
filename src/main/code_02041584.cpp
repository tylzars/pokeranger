#include "main/code_02041584.h"
#include "main/code_02041624.h"
#include "main/code_0204307c.h"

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
