#include "Sound/sound_handle_init.h"
#include "code_020bca1c.h"

#pragma thumb on
#pragma optimization_level 0

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    HandleInit(handle);
}
