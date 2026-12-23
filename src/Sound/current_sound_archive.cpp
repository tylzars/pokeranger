#include "Sound/current_sound_archive.h"
#include "code_020be190.h"

#pragma thumb on
#pragma optimization_level 0

void SetCurrentSoundArchive(NNSSndArc *sound, ...) {
    NNS_SndArcSetCurrent(sound);
}
