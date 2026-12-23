#pragma once

#include "types.h"
#include "code_020bd20c.h"

struct SoundMgr;

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);
