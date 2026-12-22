#include "main/code_0206e32c.h"

#pragma thumb off

void MarkEffectFinished(Unk020655e0B *effect) {
    effect->mUnk_84 |= 1;
    effect->mUnk_339_0 = 2;
}
