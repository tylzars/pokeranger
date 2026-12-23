#pragma once

#include "types.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"

struct SoundMgr;

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
