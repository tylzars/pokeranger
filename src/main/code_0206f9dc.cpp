#include "main/code_0206f9dc.h"
#include "main/code_020346f0.h"
#include "main/code_020a5c54.h"

#pragma thumb on

s32 PlayEffectSound(EffectSoundRequest *queue, s32 soundId) {
    if (HasFreeWazaPlayer(gWazaSound) != FALSE) {
        return PlayWazaSound(gWazaSound, soundId);
    }
    return 0;
}
