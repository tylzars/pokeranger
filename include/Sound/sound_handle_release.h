#pragma once

#include "types.h"
#include "sound_sequence_players.h"

struct SoundMgr;

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
