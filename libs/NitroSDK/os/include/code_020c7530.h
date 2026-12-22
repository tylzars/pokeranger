#pragma once

#include "types.h"
#include "os_alloc.h"
#include "code_020c6950.h"

typedef s32 OSHeapHandle;

typedef Cell Unk020c7530N;

typedef struct HeapDesc {
    /* 00 */ s32 mSize;
    /* 04 */ Unk020c7530N *mFree;
    /* 08 */ Unk020c7530N *mAllocated;
} HeapDesc;

typedef struct OSHeapInfo {
    /* 00 */ volatile OSHeapHandle mCurrentHeap;
    /* 04 */ s32 mNumHeaps;
    /* 08 */ void *mArenaStart;
    /* 0c */ void *mArenaEnd;
    /* 10 */ HeapDesc *mHeapArray;
} OSHeapInfo;

extern OSHeapInfo *gHeapInfos[9];

#ifdef __cplusplus
extern "C" {
#endif

s32 CheckHeap(s32 a, s32 b);

#ifdef __cplusplus
}
#endif
