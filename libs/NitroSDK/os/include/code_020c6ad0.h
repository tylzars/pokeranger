#pragma once

#include "types.h"

typedef void *OSMessage;

typedef struct OSMessageQueue {
    /* 00 */ u16 mFullWaiters;
    /* 02 */ u16 mEmptyWaiters;
    /* 04 */ OSMessage *mBuffer;
    /* 08 */ s32 mCapacity;
    /* 0c */ s32 mHeadIndex;
    /* 10 */ s32 mCount;
} OSMessageQueue;

#ifdef __cplusplus
extern "C" {
#endif

void InitMessageQueue(OSMessageQueue *queue, OSMessage *buffer, s32 capacity);
s32 SendMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
s32 ReceiveMessage(OSMessageQueue *queue, OSMessage *message, s32 flags);
s32 JamMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
u32 IsRunOnEmulator(void);

#ifdef __cplusplus
}
#endif
