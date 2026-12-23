#include "code_020c7530.h"
#include "callees_020ca000.h"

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
