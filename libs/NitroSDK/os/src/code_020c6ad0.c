#include "code_020c6ad0.h"
#include "code_020c615c.h"
#include "callees_020ca000.h"

void InitMessageQueue(OSMessageQueue *queue, OSMessage *buffer, s32 capacity) {
    queue->mFullWaiters = 0;
    queue->mEmptyWaiters = 0;
    queue->mBuffer = buffer;
    queue->mCapacity = capacity;
    queue->mHeadIndex = 0;
    queue->mCount = 0;
}

s32 SendMessage(OSMessageQueue *queue, OSMessage message, s32 flags) {
    u32 enabled = OS_DisableInterrupts();

    while (queue->mCapacity <= queue->mCount) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&queue->mFullWaiters);
    }
    queue->mBuffer[(queue->mHeadIndex + queue->mCount) % queue->mCapacity] = message;
    queue->mCount = queue->mCount + 1;
    WakeupThread(&queue->mEmptyWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

s32 ReceiveMessage(OSMessageQueue *queue, OSMessage *message, s32 flags) {
    u32 enabled = OS_DisableInterrupts();

    while (queue->mCount == 0) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&queue->mEmptyWaiters);
    }
    if (message != 0) {
        *message = queue->mBuffer[queue->mHeadIndex];
    }
    queue->mHeadIndex = (queue->mHeadIndex + 1) % queue->mCapacity;
    queue->mCount = queue->mCount - 1;
    WakeupThread(&queue->mFullWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

s32 JamMessage(OSMessageQueue *queue, OSMessage message, s32 flags) {
    u32 enabled = OS_DisableInterrupts();

    while (queue->mCapacity <= queue->mCount) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&queue->mFullWaiters);
    }
    queue->mHeadIndex = (queue->mHeadIndex + queue->mCapacity - 1) % queue->mCapacity;
    queue->mBuffer[queue->mHeadIndex] = message;
    queue->mCount = queue->mCount + 1;
    WakeupThread(&queue->mEmptyWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

u32 IsRunOnEmulator(void) {
    return 0;
}
