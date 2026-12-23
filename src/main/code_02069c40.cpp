#include "main/code_02069c40.h"
#include "main/code_0206e838.h"

#pragma thumb off

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets,
                             EffectEmitter *emitter) {
    EffectSequence *sequence =
        StartEffectSequence(gEffectSequencePool, effectId - 0x18d, hitTargets, emitter->mStrength, owner);
    if (sequence != NULL) {
        emitter->mCullDisabled = 1;
        emitter->mSequence = sequence;
        return TRUE;
    }
    return FALSE;
}
