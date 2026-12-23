#include "main/code_0206f4cc.h"
#include "main/code_0206f614.h"
#include "main/code_02007818.h"

#pragma thumb on

EffectSequence *StartEffectSequence(EffectSequencePool *pool, u32 scriptId, u8 hitMask, u8 hitStrength,
                                    Unk02003260A *owner) {
    u32 i;
    u8 *script;
    EffectSequence *sequence;
    EffectSequence *sequences;
    sequences = pool->mSequences;
    i = 0;
    while (i < EFFECT_SEQUENCE_COUNT) {
        if (sequences[i].mScript == NULL) {
            script = GetDataFileEntry(pool->mScriptTable, scriptId);
            sequence = &sequences[i];
            sequence->mHitTargetMask = hitMask;
            sequence->mHitStrength = hitStrength;
            SetCharacterHandle(&sequence->mOwner, owner);
            SetEffectScript(&sequence->mScript, script);
            ResetEffectSequence(sequence);
            return sequence;
        }
        i++;
    }

    return NULL;
}
