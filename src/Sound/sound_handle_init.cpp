#include "Sound/sound_handle_init.h"
#include "sound_sequence_players.h"

#pragma thumb on
#pragma optimization_level 0

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    HandleInit(handle);
}
