#include "main/code_020b7b88.h"
#include "code_020be190.h"

#pragma thumb on

void SetCurrentSoundArchive(NNSSndArc *sound, ...) {
    NNS_SndArcSetCurrent(*(NNSSndArc **) &sound);
}
