#pragma once

#include "types.h"
#include "sound_fader.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 NNSi_SndFaderGet(NNSSndFader *fade);
void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps);

#ifdef __cplusplus
}
#endif
