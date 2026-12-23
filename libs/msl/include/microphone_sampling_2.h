#pragma once

#include "types.h"

typedef struct MICWork {
    /* 00 */ vu32 mLock;
    /* 04 */ void (*mCallback)(u32, u32);
    /* 08 */ u32 mCallbackArg;
    /* 0c */ u32 mCommonResult;
    /* 10 */ void (*mFull)(u32, u32);
    /* 14 */ u32 mFullArg;
    /* 18 */ u16 *mDstBuf;
} MICWork;

#define RAISE_HANDLER_IGNORE ((RaiseHandlerFunc) 1)

#ifdef __cplusplus
extern "C" {
#endif

void MicGetResultCallback(u32 result, u32 arg);

#ifdef __cplusplus
}
#endif
