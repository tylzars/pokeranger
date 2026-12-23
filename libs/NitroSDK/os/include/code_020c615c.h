#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"

typedef void (*SwitchThreadCallback)(OSThread *a, OSThread *b);
#ifdef __cplusplus
extern "C" {
#endif

void OSi_IdleThreadProc(void *arg);
SwitchThreadCallback SetSwitchThreadCallback(SwitchThreadCallback callback);

#ifdef __cplusplus
}
#endif
typedef struct ThreadSystem {
    /* 00 */ u16 mIsNeedRescheduling;
    /* 02 */ u16 mUnk_02;
    union {
        /* 04 */ u16 mUnk_04;
        /* 04 */ OSThread *mUnk_04B;
    };
    /* 08 */ OSThread *mCurrent;
    /* 0c */ OSThread *mList;
    /* 10 */ SwitchThreadCallback mSwitchCallback;
    /* 14 */ OSThread *mThreadTable[16];
} ThreadSystem;
