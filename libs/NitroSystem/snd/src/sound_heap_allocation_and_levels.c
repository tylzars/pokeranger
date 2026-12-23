#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "frame_heap_create_allocate_and_free.h"
#include "sound_command_alarm_and_bank_data.h"
#include "linked_list_add_remove_and_walk.h"
#include "sound_command_requests.h"
#include "sound_archive_open_and_lookup.h"

void DC_StoreRange(const void *startAddr, u32 nBytes);

NNSSndHeap *NNS_SndHeapCreate(void *startAddress, u32 size) {
    NNSSndHeap *heap;
    void *handle;
    u32 end;
    u32 remaining;

    end = (u32) startAddress + size;
    heap = (NNSSndHeap *) (((u32) startAddress + 3) & ~3);
    if ((u32) heap > end) {
        return 0;
    }
    remaining = end - (u32) heap;
    if (remaining < 16) {
        return 0;
    }
    handle = NNS_FndCreateFrmHeapEx(heap + 1, remaining - 16, 0);
    if (handle == 0) {
        return 0;
    }
    if (InitHeap(heap, handle) != 0) {
        return heap;
    }
    DestroyFrmHeap(handle);
    return 0;
}

void NNS_SndHeapDestroy(NNSSndHeap *heap) {
    NNS_SndHeapClear(heap);
    DestroyFrmHeap(heap->mHandle);
}

void NNS_SndHeapClear(NNSSndHeap *heap) {
    NNSSndHeapSection *heapSection;
    void *listItem;
    u32 calledBack = 0;

    for (heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0); heapSection != 0;
         heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0)) {
        for (listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, 0); listItem != 0;
             listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem)) {
            NNSSndHeapBlock *heapBlock = listItem;

            if (heapBlock->mCallback != 0) {
                heapBlock->mCallback(heapBlock + 1, heapBlock->mSize, heapBlock->mData1, heapBlock->mData2);
                calledBack = 1;
            }
        }
        NNS_FndRemoveListObject(&heap->mSectionList, heapSection);
    }
    NNS_FndFreeToFrmHeap(heap->mHandle, 3);
    if (calledBack != 0) {
        EraseSync();
    }
    NewSection(heap);
}

// Allocates behind a 32-byte header holding the dispose callback.
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2) {
    NNSSndHeapBlock *heapBlock;
    NNSSndHeapSection *heapSection;

    heapBlock = NNS_FndAllocFromFrmHeapEx(heap->mHandle, ((size + 31) & ~31) + 32, 32);
    if (heapBlock == 0) {
        return 0;
    }
    heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0);
    heapBlock->mSize = size;
    heapBlock->mCallback = callback;
    heapBlock->mData1 = data1;
    heapBlock->mData2 = data2;
    NNS_FndAppendListObject(&heapSection->mBlockList, heapBlock);
    return heapBlock + 1;
}

// Returns the level for NNS_SndHeapLoadState, or -1.
s32 NNS_SndHeapSaveState(NNSSndHeap *heap) {
    if (NNS_FndRecordStateForFrmHeap(heap->mHandle, heap->mSectionList.mCount) == 0) {
        return -1;
    }
    if (NewSection(heap) != 0) {
        return heap->mSectionList.mCount - 1;
    }
    NNS_FndFreeByStateToFrmHeap(heap->mHandle, 0);
    return -1;
}

// Frees the sections above level; level 0 clears the heap.
void NNS_SndHeapLoadState(NNSSndHeap *heap, s32 level) {
    NNSSndHeapSection *heapSection;
    void *listItem = 0;
    u32 calledBack = 0;

    if (level == 0) {
        NNS_SndHeapClear(heap);
        return;
    }
    if (level < heap->mSectionList.mCount) {
        do {
            heapSection = NNS_FndGetPrevListObject(&heap->mSectionList, 0);
            for (listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem); listItem != 0;
                 listItem = NNS_FndGetPrevListObject(&heapSection->mBlockList, listItem)) {
                NNSSndHeapBlock *heapBlock = listItem;

                if (heapBlock->mCallback != 0) {
                    heapBlock->mCallback(heapBlock + 1, heapBlock->mSize, heapBlock->mData1, heapBlock->mData2);
                    calledBack = 1;
                }
            }
            NNS_FndRemoveListObject(&heap->mSectionList, heapSection);
        } while (level < heap->mSectionList.mCount);
    }
    NNS_FndFreeByStateToFrmHeap(heap->mHandle, level);
    if (calledBack != 0) {
        EraseSync();
    }
    NNS_FndRecordStateForFrmHeap(heap->mHandle, heap->mSectionList.mCount);
    NewSection(heap);
}

void InitHeapSection(NNSFndList *list) {
    NNS_FndInitList(list, 0);
}

BOOL InitHeap(NNSSndHeap *heap, void *handle) {
    NNS_FndInitList(&heap->mSectionList, 12);
    heap->mHandle = handle;
    return NewSection(heap) != 0;
}

BOOL NewSection(NNSSndHeap *heap) {
    NNSSndHeapSection *newSection;

    newSection = NNS_FndAllocFromFrmHeapEx(heap->mHandle, 0x14, 4);
    if (newSection == 0) {
        return FALSE;
    }
    InitHeapSection(&newSection->mBlockList);
    NNS_FndAppendListObject(&heap->mSectionList, newSection);
    return TRUE;
}

void EraseSync(void) {
    u32 pendingTag;

    pendingTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(pendingTag);
}
