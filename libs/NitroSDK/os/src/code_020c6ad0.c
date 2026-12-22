#include "code_020c6ad0.h"
#include "code_020c6258.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void func_020c6ce0(OSMessageQueue *a, OSMessage *b, s32 c) {
    a->mFullWaiters = 0;
    a->mEmptyWaiters = 0;
    a->mBuffer = b;
    a->mCapacity = c;
    a->mHeadIndex = 0;
    a->mCount = 0;
}

s32 func_020c6c38(OSMessageQueue *a, OSMessage b, s32 c) {
    u32 s = OS_DisableInterrupts();

    while (a->mCapacity <= a->mCount) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        func_020c6418(&a->mFullWaiters);
    }
    a->mBuffer[(a->mHeadIndex + a->mCount) % a->mCapacity] = b;
    a->mCount = a->mCount + 1;
    func_020c63a4(&a->mEmptyWaiters);
    OS_RestoreInterrupts(s);
    return 1;
}

s32 func_020c6b8c(OSMessageQueue *a, OSMessage *b, s32 c) {
    u32 s = OS_DisableInterrupts();

    while (a->mCount == 0) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        func_020c6418(&a->mEmptyWaiters);
    }
    if (b != 0) {
        *b = a->mBuffer[a->mHeadIndex];
    }
    a->mHeadIndex = (a->mHeadIndex + 1) % a->mCapacity;
    a->mCount = a->mCount - 1;
    func_020c63a4(&a->mFullWaiters);
    OS_RestoreInterrupts(s);
    return 1;
}

s32 func_020c6ad8(OSMessageQueue *a, OSMessage b, s32 c) {
    u32 s = OS_DisableInterrupts();

    while (a->mCapacity <= a->mCount) {
        if ((c & 1) == 0) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        func_020c6418(&a->mFullWaiters);
    }
    a->mHeadIndex = (a->mHeadIndex + a->mCapacity - 1) % a->mCapacity;
    a->mBuffer[a->mHeadIndex] = b;
    a->mCount = a->mCount + 1;
    func_020c63a4(&a->mEmptyWaiters);
    OS_RestoreInterrupts(s);
    return 1;
}

u32 func_020c6ad0(void) {
    return 0;
}
