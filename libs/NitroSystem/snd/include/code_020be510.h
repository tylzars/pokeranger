#pragma once

#include "types.h"
#include "code_020c931c.h"
#include "heap_frame_allocator.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bc990.h"
#include "code_020bd298.h"
#include "code_020be44c.h"

// The header before each block NNS_SndHeapAlloc returns: its link, size, dispose callback and data.
typedef struct NNSSndHeapBlock {
    /* 00 */ NNSFndLink mLink;
    /* 08 */ u32 mSize;
    /* 0c */ NNSSndHeapDisposeCallback mCallback;
    /* 10 */ void *mData1;
    /* 14 */ u32 mData2;
    /* 18 */ u8 mPadding[8];
} NNSSndHeapBlock;

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndHeapLoadState(NNSSndHeap *heap, s32 level);
s32 NNS_SndHeapSaveState(NNSSndHeap *heap);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
void NNS_SndHeapClear(NNSSndHeap *heap);
void NNS_SndHeapDestroy(NNSSndHeap *heap);
NNSSndHeap *NNS_SndHeapCreate(void *startAddress, u32 size);
BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap);
BOOL LoadSingleWave(SNDWaveArc *waveArc, s32 waveNo, u32 fileId, NNSSndHeap *heap);
void SingleWaveDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
}
#endif
