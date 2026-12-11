#pragma once

#include "types.h"
#include "sound_fader.h"
#include "code_020bc990.h"

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndPlayerMoveVolume(NNSSndSeqPlayer **handle, int target, int steps);
void NNS_SndPlayerSetInitialVolume(NNSSndSeqPlayer **handle, int volume);
NNSSndSeqPlayer *NNS_SndPlayerSetVolume(NNSSndSeqPlayer **handle, int volume);
void NNS_SndHandleReleaseSeq(NNSSndSeqPlayer **handle);

#ifdef __cplusplus
}
#endif
