#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"
#include "code_020c615c.h"

extern ThreadSystem gThreadSystem;
extern OSThread gIdleThread;

#ifdef __cplusplus
extern "C" {
#endif

void RescheduleThread(void);

#ifdef __cplusplus
}
#endif

typedef struct CurrentThreadRef {
    /* 00 */ OSThread *mThread;
} CurrentThreadRef;

#ifdef __cplusplus
extern "C" {
#endif

OSThread *SelectThread(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void OS_WakeupThreadDirect(OSThread *thread);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void WakeupThread(u16 *queue);
void SleepThread(u16 *queue);
void ExitCurrentThread(void);
void ExitThread(void);
void InitThread(void);

#ifdef __cplusplus
}
#endif
