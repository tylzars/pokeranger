#include "main/code_0206e32c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void MarkEffectFinished(EffectControl *effect) {
    effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    effect->mState = EFFECT_STATE_ENDED;
}
