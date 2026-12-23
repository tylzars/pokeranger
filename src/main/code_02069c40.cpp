#include "main/code_02069c40.h"
#include "main/code_0206e838.h"

#pragma thumb off

BOOL StartEffectSequenceById(void *manager, u32 effectId, Character *owner, u8 hitTargets,
                             SequenceEmitterView *emitter) {
    EffectSequence *sequence =
        StartEffectSequence(gEffectSequencePool, effectId - 0x18d, hitTargets, emitter->mStrength, owner);
    if (sequence != NULL) {
        emitter->mFlags |= 0x80;
        emitter->mSequence = sequence;
        return TRUE;
    }
    return FALSE;
}
