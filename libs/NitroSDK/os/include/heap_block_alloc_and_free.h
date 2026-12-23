#pragma once

#include "types.h"
#include "console_type_detection.h"

// Heap cell header.
typedef struct Cell {
    /* 00 */ struct Cell *prev;
    /* 04 */ struct Cell *next;
    /* 08 */ s32 size;
} Cell;

typedef s32 OSHeapHandle;

typedef struct HeapDesc {
    /* 00 */ s32 mSize;
    /* 04 */ Cell *mFree;
    /* 08 */ Cell *mAllocated;
} HeapDesc;

typedef struct OSHeapInfo {
    /* 00 */ volatile OSHeapHandle mCurrentHeap;
    /* 04 */ s32 mNumHeaps;
    /* 08 */ void *mArenaStart;
    /* 0c */ void *mArenaEnd;
    /* 10 */ HeapDesc *mHeapArray;
} OSHeapInfo;

#ifdef __cplusplus
extern "C" {
#endif

s32 GetAllocSize(s32 arenaId, u32 *ptr);
Cell *DLExtract(Cell *list, Cell *cell);
Cell *DLAddFront(Cell *list, Cell *cell);
s32 CheckHeap(s32 arenaId, s32 heap);
Cell *DLInsert(Cell *list, Cell *cell);
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);
OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap);
void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, s32 maxHeaps);
OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end);

#ifdef __cplusplus
}
#endif

extern OSHeapInfo *gHeapInfos[9];
