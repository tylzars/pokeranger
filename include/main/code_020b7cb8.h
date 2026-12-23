#pragma once

#include "types.h"
#include "code_020bc990.h"

struct SoundMgr;

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
