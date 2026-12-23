#include "main/code_020b7ca4.h"

#pragma thumb on
#pragma optimization_level 0

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    NNS_SndHandleReleaseSeq(handle);
}

#pragma thumb off
