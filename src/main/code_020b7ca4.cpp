#include "main/code_020b7ca4.h"

#pragma thumb on

void ReleaseSoundHandle(SoundMgr *sound, ...) {
    NNS_SndHandleReleaseSeq(*(NNSSndSeqPlayer ***) (&sound + 1));
}

#pragma thumb off
