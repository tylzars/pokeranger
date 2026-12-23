#pragma once

#include "types.h"
#include "code_020bca1c.h"

struct SoundMgr;

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
