#include "code_020be510.h"
#include "code_020c931c.h"
#include "heap_frame_allocator.h"
#include "linked_list_ops.h"
#include "sound_command_requests.h"

void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
void DC_StoreRange(const void *startAddr, u32 nBytes);
s32 func_020bdd8c(u32 fileId, void *buffer, u32 size, u32 offset);
NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
BOOL InitHeap(NNSSndHeap *heap, void *handle);
void func_020bc5d4(NNSFndHeapHandle heap);
void EraseSync(void);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
BOOL NewSection(NNSSndHeap *heap);
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);
BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName);

void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    DisposeCallback(mem, data1, data2);
    SND_DestroyWaveArc(mem);
}

void SingleWaveDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    u8 *wave = mem;

    if (wave == SND_GetWaveDataAddress(data1, data2)) {
        SND_SetWaveDataAddress(data1, data2, 0);
    }
    SND_InvalidateWaveData(wave, wave + size);
}

BOOL LoadSingleWave(SNDWaveArc *waveArc, s32 waveNo, u32 fileId, NNSSndHeap *heap) {
    u32 *entry;
    u32 waveTotal;
    u32 end;
    u32 len;
    u32 startOffset;
    void *buffer;

    if (SND_GetWaveDataAddress(waveArc, waveNo) != 0) {
        return 1;
    }
    waveTotal = SND_GetWaveDataCount(waveArc);
    entry = (u32 *) waveArc + (waveArc->mWaveCount + waveNo);
    startOffset = entry[15];
    end = waveNo < waveTotal - 1 ? entry[16] : waveArc->mFileSize;
    len = end - startOffset;
    if (heap == 0) {
        return 0;
    }
    buffer = NNS_SndHeapAlloc(heap, len + 32, SingleWaveDisposeCallback, waveArc, waveNo);
    if (buffer == 0) {
        return 0;
    }
    if (func_020bdd8c(fileId, buffer, len, startOffset) != len) {
        return 0;
    }
    DC_StoreRange(buffer, len);
    SND_SetWaveDataAddress(waveArc, waveNo, buffer);
    return 1;
}

BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap) {
    SNDInstPos pos;
    SNDInstPos firstPos;
    SNDInstData inst;

    SND_GetFirstInstDataPos(&firstPos);
    pos = firstPos;
    if (bank == 0) {
        return 0;
    }
    if (SND_GetNextInstData(bank, &inst, &pos) != 0) {
        do {
            if (inst.mType == 1 && waveArcNo == inst.mWave.mSecond) {
                if (LoadSingleWave(waveArc, inst.mWave.mFirst, fileId, heap) == 0) {
                    return 0;
                }
            }
        } while (SND_GetNextInstData(bank, &inst, &pos) != 0);
    }
    return 1;
}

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
    func_020bc5d4(handle);
    return 0;
}

void NNS_SndHeapDestroy(NNSSndHeap *heap) {
    NNS_SndHeapClear(heap);
    func_020bc5d4(heap->mHandle);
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
