#pragma once

#include "types.h"
// Records the call queue ring holds
#define CALL_QUEUE_SIZE 512

typedef struct QueuedCall {
    /* 00 */ s32 mCode;
    /* 04 */ s32 mArg;
    /* 08 */ s32 mArgTwo;
    /* 0c */ s32 mArgThree;
    /* 10 */ s32 mArgFour;
    /* 14 */ s32 mArgFive;
} QueuedCall;

void RunQueuedCall(void *queue, QueuedCall *call);

struct CallQueue;
extern CallQueue *gCallQueue;

// Ring of calls made later, drained from the vblank handler
typedef struct CallQueue {
    CallQueue() {
        mHeld = 0;
        mRunSkipped = 0;
        mWriteIndex = 0;
        mReadIndex = 0;
        gCallQueue = this;
    }

    /* 00 */ u8 mHeld;
    /* 01 */ u8 mRunSkipped;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u32 mWriteIndex;
    /* 08 */ u32 mReadIndex;
    /* 0c */ QueuedCall mCalls[CALL_QUEUE_SIZE];
} CallQueue;

void QueueCall(CallQueue *queue, s32 code);
void QueueCallOneArg(CallQueue *queue, s32 code, s32 arg);
void QueueCallFourArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour);
void QueueCallThreeArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree);
void QueueCallTwoArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo);

void *AllocFromIndexedHeap(u32 size, s32 heapIndex);
void FlushCallQueue(CallQueue *queue);
void RunCallQueue(CallQueue *queue);
void QueueCallFiveArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour, s32 argFive);
