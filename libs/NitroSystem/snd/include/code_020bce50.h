#pragma once

#include "types.h"
#include "linked_list_ops.h"
#include "sound_fader.h"
#include "sound_player_control.h"
#include "code_020bc990.h"

#define SOUND_SEQ_TYPE_ARCHIVE 2

#ifdef __cplusplus
extern "C" {
#endif

NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndSeqPlayer **handle, int index, int priority);
void NNSi_SndPlayerMain(void);
void NNSi_SndPlayerInit(void);
void NNS_SndPlayerSetSeqArcNo(NNSSndSeqPlayer **handle, int archive, int index);
void NNS_SndPlayerSetSeqNo(NNSSndSeqPlayer **handle, int number);

#ifdef __cplusplus
}
#endif
