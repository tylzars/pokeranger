#include "Sound/sound_handle_release.h"

#pragma thumb on
#pragma optimization_level 0

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    NNS_SndHandleReleaseSeq(handle);
}

#pragma thumb off
