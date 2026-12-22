#include "main/code_02069c40.h"

#pragma thumb off

int StartEffectSequenceById(void *manager, u32 effectId, Unk02003260A *owner, u8 hitTargets,
                            SequenceEmitterView *emitter) {
    Unk0206f9a0 *sequence = func_0206f4cc(data_020f471c, effectId - 0x18d, hitTargets, emitter->mStrength, owner);
    if (sequence != NULL) {
        emitter->mUnk_3e |= 0x80;
        emitter->mSequence = sequence;
        return TRUE;
    }
    return FALSE;
}
