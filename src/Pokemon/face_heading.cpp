#include "Pokemon/face_heading.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"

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
