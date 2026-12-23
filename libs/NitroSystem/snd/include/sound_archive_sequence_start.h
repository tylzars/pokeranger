#pragma once

#include "types.h"
#include "sound_command_alarm_and_bank_data.h"
#include "sound_sequence_archive_entry_lookup.h"
#include "sound_fader.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"
#include "sound_archive_data_loading.h"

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
