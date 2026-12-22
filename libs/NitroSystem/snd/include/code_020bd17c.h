#pragma once

#include "types.h"
#include "code_020bc990.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerSetTrackPan(NNSSndSeqPlayer **handle, u32 trackBitMask, int pan);
void PlayerSetTrackPitch(NNSSndSeqPlayer **handle, u32 trackBitMask, int pitch);
void PlayerSetChannelPriority(NNSSndSeqPlayer **handle, int priority);

#ifdef __cplusplus
}
#endif
