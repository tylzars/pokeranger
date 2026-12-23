#include "main/code_0206f9cc.h"
#include "main/code_020a5c54.h"

#pragma thumb on

void StopEffectSound(EffectSoundRequest *queue, s32 playingId, s32 unused) {
    StopWazaSound(gWazaSound, playingId);
}
