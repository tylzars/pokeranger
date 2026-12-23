#include "main/code_0206e32c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void MarkEffectFinished(EffectControl *effect) {
    effect->mUnk_84 |= 1;
    effect->mUnk_339_0 = EFFECT_STATE_ENDED;
}
