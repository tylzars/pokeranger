#include "main/code_02041584.h"
#include "main/code_02041624.h"
#include "main/code_0204307c.h"

void Pokemon::FaceHeading() {
    SetFacing(GetPokemonHeadingQuadrant(mHeading));
}

void Pokemon::SetMoveAnimation() {
    if (func_020022cc() == 212) {
        SetAnimation(13);
    } else if (mUnk_623 != 0) {
        SetAnimation(13);
    } else {
        SetAnimation(1);
    }
}
