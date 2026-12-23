#include "main/code_020b7cb8.h"
#include "code_020bd28c.h"

#pragma thumb on

void InitSoundHandle(SoundMgr *sound, ...) {
    HandleInit(*(NNSSndSeqPlayer ***) (&sound + 1));
}
