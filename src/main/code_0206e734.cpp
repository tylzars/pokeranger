#include "main/code_0206e734.h"

#pragma thumb off

void PlayEmitterSound(EffectEmitterView *emitter, EffectReqCsvRowView *requestRow) {
    if (emitter->mUnk_41_7 == 0) {
        emitter->mUnk_48 = PlayEffectSound((void *) gEffectSoundQueue, requestRow->mUnk_3c);
    } else {
        QueueEffectSound((EffectSoundRequest *) gEffectSoundQueue, requestRow->mUnk_3c);
    }
}
