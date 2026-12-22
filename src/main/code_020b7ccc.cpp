#include "main/code_020b7ccc.h"

#pragma thumb on

void SetCurrentSoundArchiveWrapper(s32 sound, ...) {
    SetCurrentSoundArchive(*(s32 *) &sound);
}
