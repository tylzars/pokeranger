#include "Sound/current_sound_archive.h"
#include "sound_archive_open_and_lookup.h"

#pragma thumb on
#pragma optimization_level 0

void SetCurrentSoundArchive(NNSSndArc *sound, ...) {
    NNS_SndArcSetCurrent(sound);
}
