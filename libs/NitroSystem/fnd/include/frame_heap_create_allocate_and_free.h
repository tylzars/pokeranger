#pragma once

#include "types.h"
#include "linked_list_add_remove_and_walk.h"

// Header at the start of every heap: mSignature tells the heap type, mLink puts the heap in the child list of the heap
// that contains it, and the heap's own children hang off mChildList (link offset 4). The memory the heap hands out lies
// between mHeapStart and mHeapEnd. The low byte of mAttribute holds the heap's option optFlag.
typedef struct NNSiFndHeapHead {
    /* 00 */ u32 mSignature;
    /* 04 */ NNSFndLink mLink;
    /* 0c */ NNSFndList mChildList;
    /* 18 */ u8 *mHeapStart;
    /* 1c */ u8 *mHeapEnd;
    /* 20 */ u32 mAttribute;
} NNSiFndHeapHead;

typedef NNSiFndHeapHead *NNSFndHeapHandle;

// A state recorded in a frame heap: the tag name and both allocation positions, chained through mPrevState.
typedef struct NNSiFndFrmHeapState {
    /* 00 */ u32 mTagName;
    /* 04 */ u8 *mHeadAllocator;
    /* 08 */ u8 *mTailAllocator;
    /* 0c */ struct NNSiFndFrmHeapState *mPrevState;
} NNSiFndFrmHeapState;

typedef struct NNSiFndFrmHeapHead {
    /* 00 */ u8 *mHeadAllocator;
    /* 04 */ u8 *mTailAllocator;
    /* 08 */ NNSiFndFrmHeapState *mState;
} NNSiFndFrmHeapHead;

// The frame heap head sits right after the common head.
#define FRM_HEAP_BODY(heap) ((NNSiFndFrmHeapHead *) (1 + (heap)))

#define EXP_HEAP_BODY(heap) ((NNSiFndExpHeapHead *) (1 + (heap)))

// The frame heap head sits right after the common head.
#define FRAME_HEAP_HEAD(heap) ((NNSiFndFrmHeapHead *) ((heap) + 1))

#define HEAP_SIGNATURE_FRAME_HEAP 0x46524d48

#ifdef __cplusplus
extern "C" {
#endif

BOOL NNS_FndFreeByStateToFrmHeap(NNSFndHeapHandle heap, u32 tagName);
BOOL NNS_FndRecordStateForFrmHeap(NNSFndHeapHandle heap, u32 tagName);
void NNS_FndFreeToFrmHeap(NNSFndHeapHandle heap, int mode);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);
void DestroyFrmHeap(NNSiFndHeapHead *heap);
NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void FreeTail(NNSiFndHeapHead *heap);
void FreeHead(NNSiFndHeapHead *heap);
void *AllocFromTail_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
void *AllocFromHead_(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
NNSiFndHeapHead *InitFrameHeap(void *startAddress, void *endAddress, u16 optFlag);

#ifdef __cplusplus
}
#endif
