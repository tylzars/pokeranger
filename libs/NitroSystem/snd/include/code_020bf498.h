#pragma once

#include "types.h"
#include "code_020c929c.h"
#include "sound_fader.h"
#include "code_020c1348.h"
#include "sound_main_init_and_channel_locks.h"
#include "code_020bca1c.h"
#include "code_020be83c.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL NNS_SndArcPlayerSetup(NNSSndHeap *heap);
BOOL NNS_SndArcPlayerStartSeq(NNSSndSeqPlayer **handle, s32 seqNo);
BOOL NNS_SndArcPlayerStartSeqArc(NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index);
BOOL NNS_SndArcPlayerStartSeqArcEx(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, s32 seqArcNo,
                                   s32 index);
BOOL StartSeq(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndArcSeqInfo *info, s32 seqNo);
BOOL StartSeqArc(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndSeqArcSeqInfo *sound,
                 NNSSndSeqArc *seqArc, u32 seqArcNo, u32 index);

#ifdef __cplusplus
}
#endif
