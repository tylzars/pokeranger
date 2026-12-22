#include "code_020c76dc.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

Unk020c7530N *DLInsert(Unk020c7530N *a, Unk020c7530N *b) {
    Unk020c7530N *q = 0;
    Unk020c7530N *p = a;

    while (p != 0) {
        if (b <= p) {
            break;
        }
        q = p;
        p = p->next;
    }
    b->next = p;
    b->prev = q;
    if (p != 0) {
        p->prev = b;
        if ((u8 *) b + b->size == (u8 *) p) {
            b->size = b->size + p->size;
            p = p->next;
            b->next = p;
            if (p != 0) {
                p->prev = b;
            }
        }
    }
    if (q != 0) {
        q->next = b;
        if ((u8 *) q + q->size == (u8 *) b) {
            q->size = q->size + b->size;
            q->next = p;
            if (p != 0) {
                p->prev = q;
            }
        }
        return a;
    }
    return b;
}

static inline u32 func_020c78e8_inline(void) {
    return OS_DisableInterrupts();
}

void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size) {
    u32 enabled = func_020c78e8_inline();
    OSHeapInfo *heapInfo = gHeapInfos[id];
    HeapDesc *hd;
    Unk020c7530N *freeList;
    Unk020c7530N *cell;
    Unk020c7530N *newCell;
    u32 leftoverSize;
    if (heapInfo == 0) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (heap < 0) {
        heap = heapInfo->mCurrentHeap;
    }
    hd = &heapInfo->mHeapArray[heap];
    freeList = hd->mFree;
    size = size + 32;
    size = ((s32) size + 31) & ~31;
    for (cell = freeList; cell != 0; cell = cell->next) {
        if ((s32) size <= cell->size) {
            break;
        }
    }

    if (cell == 0) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    leftoverSize = cell->size - size;
    if (leftoverSize < 0x40) {
        hd->mFree = DLExtract(freeList, cell);
    } else {
        cell->size = size;
        newCell = (Unk020c7530N *) ((u8 *) cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != 0) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != 0) {
            newCell->prev->next = newCell;
        } else {
            hd->mFree = newCell;
        }
    }
    hd->mAllocated = DLAddFront(hd->mAllocated, cell);
    OS_RestoreInterrupts(enabled);
    return (u8 *) cell + 32;
}

void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr) {
    HeapDesc *hd;
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = gHeapInfos[id];
    if (heap < 0) {
        heap = heapInfo->mCurrentHeap;
    }
    hd = &heapInfo->mHeapArray[heap];
    ptr = (u8 *) ptr - 32;
    hd->mAllocated = DLExtract(hd->mAllocated, ptr);
    hd->mFree = DLInsert(hd->mFree, ptr);
    OS_RestoreInterrupts(enabled);
}

OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap) {
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = gHeapInfos[id];
    OSHeapHandle previousHeap = heapInfo->mCurrentHeap;

    heapInfo->mCurrentHeap = heap;
    OS_RestoreInterrupts(enabled);
    return previousHeap;
}

void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, s32 maxHeaps) {
    OSHeapInfo *heapInfo = arenaStart;
    s32 i;
    s32 arraySize;
    HeapDesc *hd;
    u32 enabled = OS_DisableInterrupts();
    HeapDesc *heapArray;
    HeapDesc *slot;
    gHeapInfos[id] = heapInfo;
    heapArray = (HeapDesc *) (heapInfo + 1);
    heapInfo->mHeapArray = heapArray;
    heapInfo->mNumHeaps = maxHeaps;
    arraySize = maxHeaps * 12;
    for (i = 0; i < heapInfo->mNumHeaps; i++) {
        hd = heapInfo->mHeapArray;
        slot = &hd[i];
        slot->mSize = -1;
        hd = slot;
        hd->mAllocated = 0;
        hd->mFree = hd->mAllocated;
    }

    heapInfo->mCurrentHeap = -1;
    heapInfo->mArenaStart = (void *) ((u32) heapInfo->mHeapArray + arraySize + 31 & ~31);
    heapInfo->mArenaEnd = (void *) ((u32) arenaEnd & ~31);
    OS_RestoreInterrupts(enabled);
    return heapInfo->mArenaStart;
}

OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end) {
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = gHeapInfos[id];
    HeapDesc *hd;
    Unk020c7530N *cell;
    s32 i;
    s32 numHeaps;

    start = (void *) (((u32) start + 31) & ~31);
    end = (void *) ((u32) end & ~31);
    cell = start;
    numHeaps = heapInfo->mNumHeaps;
    i = 0;
    if (i < numHeaps) {
        hd = heapInfo->mHeapArray;
        do {
            if (hd->mSize < 0) {
                hd->mSize = (u32) end - (u32) start;
                cell->prev = 0;
                cell->next = 0;
                cell->size = hd->mSize;
                hd->mFree = cell;
                hd->mAllocated = 0;
                OS_RestoreInterrupts(enabled);
                return i;
            }
            i++;
            hd++;
        } while (i < numHeaps);
    }
    OS_RestoreInterrupts(enabled);
    return -1;
}
