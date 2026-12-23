#include "main/code_020b7ccc.h"

#pragma thumb on

void SetCurrentSoundArchiveWrapper(NNSSndArc *sound, ...) {
    SetCurrentSoundArchive(*(NNSSndArc **) &sound);
}
