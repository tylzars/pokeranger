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

struct Unk020b6714;
extern Unk020b6714 *data_020f5008;

// Ring of calls made later, drained from the vblank handler
typedef struct Unk020b6714 {
    Unk020b6714() {
        mHeld = 0;
        mRunSkipped = 0;
        mWriteIndex = 0;
        mReadIndex = 0;
        data_020f5008 = this;
    }

    /* 00 */ u8 mHeld;
    /* 01 */ u8 mRunSkipped;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u32 mWriteIndex;
    /* 08 */ u32 mReadIndex;
    /* 0c */ QueuedCall mCalls[CALL_QUEUE_SIZE];
} Unk020b6714;

void func_020b6750(Unk020b6714 *queue, s32 code);
void func_020b6714(Unk020b6714 *queue, s32 code, s32 arg);
void func_020b6618(Unk020b6714 *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour);
void func_020b6674(Unk020b6714 *queue, s32 code, s32 arg, s32 argTwo, s32 argThree);
void func_020b66c8(Unk020b6714 *queue, s32 code, s32 arg, s32 argTwo);

void *AllocFromIndexedHeap(u32 size, s32 heapIndex);
void FlushCallQueue(Unk020b6714 *queue);
void RunCallQueue(Unk020b6714 *queue);
void func_020b65b4(Unk020b6714 *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour, s32 argFive);
