#include "code_020be44c.h"
#include "code_020be500.h"
#include "code_020c931c.h"
#include "linked_list_init.h"

void NNS_FndAppendListObject(NNSFndList *list, void *object);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);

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
