#include "main/code_0206f9b8.h"

#pragma thumb on

EffectSequence::EffectSequence() {
    mScript = NULL;
    mOwner.mCharacter = NULL;
    ResetEffectSequence(this);
}
