#include "Effect/emitter_sound.h"

#pragma thumb off

void PlayEmitterSound(EffectEmitter *emitter, EffectReqCsvRow *requestRow) {
    if (emitter->mUseSoundQueue == 0) {
        emitter->mPlayingSoundId = PlayEffectSound(gEffectSoundQueue, requestRow->mStartSoundId);
    } else {
        QueueEffectSound(gEffectSoundQueue, requestRow->mStartSoundId);
    }
}
