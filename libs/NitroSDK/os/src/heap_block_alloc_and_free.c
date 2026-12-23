#include "heap_block_alloc_and_free.h"
#include "interrupt_and_copy_declarations.h"

Cell *DLAddFront(Cell *list, Cell *cell) {
    cell->next = list;
    cell->prev = NULL;
    if (list != NULL) {
        list->prev = cell;
    }
    return cell;
}

Cell *DLExtract(Cell *list, Cell *cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }
    return list;
}

Cell *DLInsert(Cell *list, Cell *cell) {
    Cell *prev = 0;
    Cell *next = list;

    while (next != 0) {
        if (cell <= next) {
            break;
        }
        prev = next;
        next = next->next;
    }
    cell->next = next;
    cell->prev = prev;
    if (next != 0) {
        next->prev = cell;
        if ((u8 *) cell + cell->size == (u8 *) next) {
            cell->size = cell->size + next->size;
            next = next->next;
            cell->next = next;
            if (next != 0) {
                next->prev = cell;
            }
        }
    }
    if (prev != 0) {
        prev->next = cell;
        if ((u8 *) prev + prev->size == (u8 *) cell) {
            prev->size = prev->size + cell->size;
            prev->next = next;
            if (next != 0) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

static inline u32 DisableHeapInterrupts(void) {
    return OS_DisableInterrupts();
}

void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size) {
    u32 enabled = DisableHeapInterrupts();
    OSHeapInfo *heapInfo = gHeapInfos[id];
    HeapDesc *hd;
    Cell *freeList;
    Cell *cell;
    Cell *newCell;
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
        newCell = (Cell *) ((u8 *) cell + size);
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
    Cell *cell;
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

OSHeapInfo *gHeapInfos[9];

static inline Cell *GetFreeBlocks(HeapDesc *heapDesc) {
    return heapDesc->mFree;
}

s32 CheckHeap(s32 arenaId, s32 heap) {
    s32 total = 0;
    s32 x = 0;
    s32 result = -1;
    u32 enabled;
    OSHeapInfo *heapInfo;
    Cell *k;
    HeapDesc *heapDesc;
    Cell *cell;
    Cell *next;
    s32 size;

    enabled = OS_DisableInterrupts();
    heapInfo = gHeapInfos[arenaId];
    if (heapInfo->mHeapArray == 0) {
        goto done;
    }
    if (heap < 0) {
        goto done;
    }
    if (heap >= heapInfo->mNumHeaps) {
        goto done;
    }
    heapDesc = &heapInfo->mHeapArray[heap];
    size = heapDesc->mSize;
    if (size < 0) {
        goto done;
    }
    cell = heapDesc->mAllocated;
    if (cell != 0 && cell->prev != 0) {
        goto done;
    }
    while (cell != 0) {
        if (heapInfo->mArenaStart > cell) {
            goto done;
        }
        if (cell >= heapInfo->mArenaEnd) {
            goto done;
        }
        if ((u32) cell & 31) {
            goto done;
        }
        next = cell->next;
        if (next != 0 && next->prev != cell) {
            goto done;
        }
        if ((u32) cell->size < 0x40) {
            goto done;
        }
        if (cell->size & 31) {
            goto done;
        }
        total += cell->size;
        if (total <= 0) {
            goto done;
        }
        if (total > size) {
            goto done;
        }
        cell = next;
    }
    cell = GetFreeBlocks(heapDesc);
    if (cell != 0 && cell->prev != 0) {
        goto done;
    }
    if (cell != 0) {
        k = heapInfo->mArenaStart;
        do {
            if (k > cell) {
                goto done;
            }
            if (cell >= heapInfo->mArenaEnd) {
                goto done;
            }
            if ((u32) cell & 31) {
                goto done;
            }
            if (cell->next != 0 && cell->next->prev != cell) {
                goto done;
            }
            if ((u32) cell->size < 0x40) {
                goto done;
            }
            if (cell->size & 31) {
                goto done;
            }
            if (cell->next != 0 && (u8 *) cell + cell->size >= (u8 *) cell->next) {
                goto done;
            }
            total += cell->size;
            x += cell->size - 32;
            if (total <= 0) {
                goto done;
            }
            if (total > size) {
                goto done;
            }
            cell = cell->next;
        } while (cell != 0);
    }
    if (total == size) {
        result = x;
    }
done:
    OS_RestoreInterrupts(enabled);
    return result;
}

s32 GetAllocSize(s32 arenaId, u32 *ptr) {
    OS_RestoreInterrupts(OS_DisableInterrupts());
    return ptr[-6] - 32;
}
