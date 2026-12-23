#pragma once

#include "types.h"
#include "heap_frame_allocator.h"
#include "linked_list_ops.h"
#include "sound_main_init_and_channel_locks.h"
#include "code_020bca1c.h"
#include "code_020c929c.h"

// One section of a sound heap: the blocks allocated since the previous state was saved.
typedef struct NNSSndHeapSection {
    /* 00 */ NNSFndList mBlockList;
    /* 0c */ NNSFndLink mLink;
} NNSSndHeapSection;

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

void EraseSync(void);
BOOL NewSection(NNSSndHeap *heap);
BOOL InitHeap(NNSSndHeap *heap, void *handle);
void InitHeapSection(NNSFndList *list);
void NNS_SndHeapLoadState(NNSSndHeap *heap, s32 level);
s32 NNS_SndHeapSaveState(NNSSndHeap *heap);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
void NNS_SndHeapClear(NNSSndHeap *heap);
void NNS_SndHeapDestroy(NNSSndHeap *heap);
NNSSndHeap *NNS_SndHeapCreate(void *startAddress, u32 size);

#ifdef __cplusplus
}
#endif
