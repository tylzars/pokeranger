#pragma once

#include "types.h"
#include "linked_list_ops.h"
#include "thread_and_mutex_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void StrmWorkerLoop(void *arg);

#ifdef __cplusplus
}
#endif
struct StrmThread {
    /* 000 */ OSThread mThread;
    /* 094 */ u8 pad_94[0x494 - 0x94];
    /* 494 */ u16 mThreadQueue;
    /* 496 */ u8 pad_496[2];
    /* 498 */ OSMutex mMutex;
    /* 4ac */ NNSFndList mCommandList;
};
typedef struct StrmThread StrmThread;
