#include "main/code_02041584.h"
#include "main/code_02041624.h"
#include "main/code_0204307c.h"

void UnkStruct_020346f0::FaceHeading() {
    SetFacing(GetPokemonHeadingQuadrant(mHeading));
}

void UnkStruct_020346f0::SetMoveAnimation() {
    if (vfunc_7() == 212) {
        SetAnimation(13);
    } else if (mUnk_623 != 0) {
        SetAnimation(13);
    } else {
        SetAnimation(1);
    }
}
