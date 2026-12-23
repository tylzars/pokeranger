#pragma once

#include "types.h"
#include "sound_main_init_and_channel_locks.h"
#include "code_020bca1c.h"

struct SoundMgr;

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
