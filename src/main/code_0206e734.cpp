#include "main/code_0206e734.h"

#pragma thumb off

void PlayEmitterSound(EffectEmitter *emitter, EffectReqCsvRow *requestRow) {
    if (emitter->mUseSoundQueue == 0) {
        emitter->mPlayingSoundId = PlayEffectSound((void *) gEffectSoundQueue, requestRow->mUnk_3c);
    } else {
        QueueEffectSound((EffectSoundRequest *) gEffectSoundQueue, requestRow->mUnk_3c);
    }
}
