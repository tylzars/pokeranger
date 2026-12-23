#pragma once

#include "types.h"
#include "sound_command_alarm_and_bank_data.h"
#include "frame_heap_create_allocate_and_free.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"
#include "sound_heap_allocation_and_levels.h"
#include "archive_register_load_and_command_queue.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_sequence_archive_entry_lookup.h"
#include "sound_fader.h"

// Sequence file: the headers of the file and of the block, the offset of the data and the data.
typedef struct NNSSndSeqData {
    /* 00 */ u8 mUnk_00[0x18];
    /* 18 */ u32 mBaseOffset;
    /* 1c */ u32 mData[1];
} NNSSndSeqData;

typedef enum NNSSndArcLoadResult {
    NNS_SND_ARC_LOAD_SUCESS,
    NNS_SND_ARC_LOAD_ERROR_INVALID_GROUP_NO,
    NNS_SND_ARC_LOAD_ERROR_INVALID_SEQ_NO,
    NNS_SND_ARC_LOAD_ERROR_INVALID_SEQARC_NO,
    NNS_SND_ARC_LOAD_ERROR_INVALID_BANK_NO,
    NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQ,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQARC,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_BANK,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE
} NNSSndArcLoadResult;

#define SOUND_OUTPUT_EFFECT_NONE 0
#define SOUND_OUTPUT_EFFECT_SURROUND 1
#define SOUND_OUTPUT_EFFECT_HEADPHONE 2
#define SOUND_OUTPUT_EFFECT_MONO 3

#ifdef __cplusplus
extern "C" {
#endif

void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void SingleWaveDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
BOOL LoadSingleWave(SNDWaveArc *waveArc, s32 waveNo, u32 fileId, NNSSndHeap *heap);
BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap);
void WaveArcDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void BankDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, void *data1, u32 data2, NNSSndHeap *heap);
NNSSndArcLoadResult NNSi_SndArcLoadWaveArc(s32 waveArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                           SNDWaveArc **pData);
NNSSndArcLoadResult NNSi_SndArcLoadBank(s32 bankNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr, SNDBankData **pData);
NNSSndArcLoadResult NNSi_SndArcLoadSeqArc(s32 seqArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                          NNSSndSeqArc **pData);
NNSSndArcLoadResult NNSi_SndArcLoadSeq(s32 seqNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr, NNSSndSeqData **pData);
NNSSndArcLoadResult NNSi_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap);
SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
BOOL ArcLoadBank(s32 bankNo, NNSSndHeap *heap);
BOOL ArcLoadSeqArc(s32 seqArcNo, NNSSndHeap *heap);
BOOL ArcLoadSeq(s32 seqNo, NNSSndHeap *heap);
BOOL NNS_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap);

#ifdef __cplusplus
}
#endif
