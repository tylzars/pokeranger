#include "Sound/current_sound_archive_wrapper.h"

#pragma thumb on
#pragma optimization_level 0

void SetCurrentSoundArchiveWrapper(NNSSndArc *sound, ...) {
    SetCurrentSoundArchive(sound);
}
