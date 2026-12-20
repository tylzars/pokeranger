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

void func_020c6ce0(OSMessageQueue *a, OSMessage *b, s32 c);
s32 func_020c6c38(OSMessageQueue *a, OSMessage b, s32 c);
s32 func_020c6b8c(OSMessageQueue *a, OSMessage *b, s32 c);
s32 func_020c6ad8(OSMessageQueue *a, OSMessage b, s32 c);
u32 func_020c6ad0(void);

#ifdef __cplusplus
}
#endif
