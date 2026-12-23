#include "main/code_0206e32c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void MarkEffectFinished(EffectControl *effect) {
    effect->mDrawFlags |= 1;
    effect->mState = EFFECT_STATE_ENDED;
}
