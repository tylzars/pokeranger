#include "code_020c6ad0.h"
#include "code_020c6258.h"
#include "callees_020ca000.h"

void InitMessageQueue(OSMessageQueue *a, OSMessage *b, s32 c) {
    a->mFullWaiters = 0;
    a->mEmptyWaiters = 0;
    a->mBuffer = b;
    a->mCapacity = c;
    a->mHeadIndex = 0;
    a->mCount = 0;
}

s32 SendMessage(OSMessageQueue *a, OSMessage b, s32 c) {
    u32 enabled = OS_DisableInterrupts();

    while (a->mCapacity <= a->mCount) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&a->mFullWaiters);
    }
    a->mBuffer[(a->mHeadIndex + a->mCount) % a->mCapacity] = b;
    a->mCount = a->mCount + 1;
    WakeupThread(&a->mEmptyWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

s32 ReceiveMessage(OSMessageQueue *a, OSMessage *b, s32 c) {
    u32 enabled = OS_DisableInterrupts();

    while (a->mCount == 0) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&a->mEmptyWaiters);
    }
    if (b != 0) {
        *b = a->mBuffer[a->mHeadIndex];
    }
    a->mHeadIndex = (a->mHeadIndex + 1) % a->mCapacity;
    a->mCount = a->mCount - 1;
    WakeupThread(&a->mFullWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

s32 JamMessage(OSMessageQueue *a, OSMessage b, s32 c) {
    u32 enabled = OS_DisableInterrupts();

    while (a->mCapacity <= a->mCount) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        SleepThread(&a->mFullWaiters);
    }
    a->mHeadIndex = (a->mHeadIndex + a->mCapacity - 1) % a->mCapacity;
    a->mBuffer[a->mHeadIndex] = b;
    a->mCount = a->mCount + 1;
    WakeupThread(&a->mEmptyWaiters);
    OS_RestoreInterrupts(enabled);
    return 1;
}

u32 IsRunOnEmulator(void) {
    return 0;
}
